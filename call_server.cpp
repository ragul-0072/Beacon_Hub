// Keeper calls. The hub sets up each call; audio goes directly between phones.
#include "call_server.h"
#include <LittleFS.h>
#include <esp_random.h>
#include "call_page.h"

static const char* KEEPER_CODE = "2001"; // Demo Keeper pin

enum { SEARCHING, ACCEPTED, CONNECTED, ENDED, NOBODY, CANCELLED, FAILED };

struct Rec {
  uint32_t id, when, duration;
  uint8_t state, reported, more, helpMade, status, declined;
  char caller[17], keeper[17], cat[16], desc[201], asked[121], actions[121], outcome[121];
};

struct Tok {
  char tok[33], name[17], dev[33];
  bool admin, keeper, on;
  uint32_t seen;
};

static const int MAXREC = 12, MAXTOK = 6, SDP = 5000;

// Allocated at startup because it is too large for global memory.
struct Mem {
  Rec recs[MAXREC];
  Tok toks[MAXTOK];
  char offerSdp[SDP], answerSdp[SDP], body[SDP + 16], reply[1024];
};

static Mem* mem = nullptr;
#define recs (mem->recs)
#define toks (mem->toks)
#define offerSdp (mem->offerSdp)
#define answerSdp (mem->answerSdp)
#define body (mem->body)
#define reply (mem->reply)
static size_t outLen = 0;
static int nrec = 0;
static uint32_t gen = 0, stateAt = 0, connAt = 0, nextId = 1;
static SemaphoreHandle_t lock;
static WebServer* web = nullptr;

static void copy(char* d, const char* s, size_t n) {
  snprintf(d, n, "%s", s);
}

static void save() {
  File f = LittleFS.open("/calls.bin", "w");
  if (f) {
    f.write((uint8_t*)recs, sizeof(Rec) * nrec);
    f.close();
  }
}

static Rec* live() {
  return nrec && recs[nrec - 1].state <= CONNECTED ? &recs[nrec - 1] : nullptr;
}

static void finish(uint8_t state) {
  Rec* r = live();
  if (!r)
    return;
  r->duration = r->state == CONNECTED ? (millis() - connAt) / 1000 : 0;
  r->state = state;
  offerSdp[0] = answerSdp[0] = 0;
  save();
}

static bool mine(const Rec& r, const Tok& t) {
  return !strcmp(r.caller, t.name) || !strcmp(r.keeper, t.name);
}

static Rec* owed(const Tok& t) {
  for (int i = 0; i < nrec; i++)
    if (recs[i].state == ENDED && recs[i].duration && !recs[i].reported && !strcmp(recs[i].keeper, t.name))
      return &recs[i];
  return nullptr;
}

static bool seenRecently(const char* name, uint32_t ms) {
  for (Tok& t : toks)
    if (t.tok[0] && !strcmp(t.name, name) && millis() - t.seen < ms)
      return true;
  return false;
}

static void tick() {
  Rec* r = live();
  if (!r)
    return;
  if (r->state == SEARCHING && millis() - stateAt > 30000)
    finish(NOBODY);
  else if (r->state == ACCEPTED && millis() - stateAt > 60000)
    finish(FAILED);
  else if (!seenRecently(r->caller, 45000) || (r->keeper[0] && !seenRecently(r->keeper, 45000)))
    finish(r->state == CONNECTED ? ENDED : CANCELLED);
}

void callTick() {
  if (xSemaphoreTake(lock, 0)) {
    tick();
    xSemaphoreGive(lock);
  }
}

void callTicket(const char* name, bool admin, const char* device, char out[33]) {
  out[0] = 0;
  if (!mem)
    return;
  xSemaphoreTake(lock, portMAX_DELAY);
  Tok* t = &toks[0];
  for (Tok& x : toks) {
    if (!strcmp(x.name, name)) {
      t = &x;
      break;
    }
    if (!x.tok[0] || x.seen < t->seen)
      t = &x;
  }
  memset(t, 0, sizeof(Tok));
  for (int i = 0; i < 4; i++)
    snprintf(t->tok + i * 8, 9, "%08lx", (unsigned long)esp_random());
  copy(t->name, name, sizeof(t->name));
  copy(t->dev, device, sizeof(t->dev));
  t->admin = admin;
  t->seen = millis();
  copy(out, t->tok, 33);
  xSemaphoreGive(lock);
}

void callForget(bool history) {
  if (!mem)
    return;
  xSemaphoreTake(lock, portMAX_DELAY);
  finish(CANCELLED);
  memset(toks, 0, sizeof(toks));
  if (history) {
    nrec = 0;
    save();
  }
  xSemaphoreGive(lock);
}

// Delete past calls and reports. An active call is kept.
void callClearHistory() {
  if (!mem)
    return;
  xSemaphoreTake(lock, portMAX_DELAY);
  Rec* r = live();
  if (r) {
    recs[0] = *r;
    nrec = 1;
  } else
    nrec = 0;
  save();
  xSemaphoreGive(lock);
}

// Send replies in blocks. An empty block would end the reply early.
static void flush() {
  if (outLen)
    web->sendContent(reply, outLen);
  outLen = 0;
}

static void put(const char* s) {
  while (*s) {
    reply[outLen++] = *s++;
    if (outLen == sizeof(reply))
      flush();
  }
}

static void str(const char* key, const char* v) {
  put("\"");
  put(key);
  put("\":\"");
  char b[80];
  int n = 0;
  for (; *v; v++) {
    unsigned char c = *v;
    if (c == '"' || c == '\\') {
      b[n++] = '\\';
      b[n++] = c;
    } else if (c < 32)
      n += snprintf(b + n, 8, "\\u%04x", c);
    else
      b[n++] = c;
    if (n > 70) {
      b[n] = 0;
      put(b);
      n = 0;
    }
  }
  b[n] = 0;
  put(b);
  put("\",");
}

static void num(const char* key, uint32_t v) {
  char b[48];
  snprintf(b, sizeof(b), "\"%s\":%lu,", key, (unsigned long)v);
  put(b);
}

static void rec(const Rec& r) {
  num("id", r.id);
  num("when", r.when);
  num("duration", r.duration);
  num("state", r.state);
  num("reported", r.reported);
  num("more", r.more);
  num("helpMade", r.helpMade);
  num("status", r.status);
  str("caller", r.caller);
  str("keeper", r.keeper);
  str("cat", r.cat);
  str("desc", r.desc);
  str("asked", r.asked);
  str("actions", r.actions);
  str("outcome", r.outcome);
}

static char* line(char** p) {
  char* s = *p;
  char* e = strchr(s, '\n');
  if (e) {
    *e = 0;
    *p = e + 1;
  } else
    *p = s + strlen(s);
  return s;
}

static void api() {
  String tk = web->arg("t"), op_ = web->arg("op");
  const char* op = op_.c_str();
  auto arg = [](const char* k) -> uint32_t {
    return strtoul(web->arg(k).c_str(), nullptr, 10);
  };
  const String& in = web->arg("plain");
  if (in.length() >= sizeof(body)) {
    web->send(413, "text/plain", "too large");
    return;
  }
  copy(body, in.c_str(), sizeof(body));
  char* p = body;

  xSemaphoreTake(lock, portMAX_DELAY);
  Tok* t = nullptr;
  int ti = 0;
  for (int i = 0; i < MAXTOK; i++)
    if (toks[i].tok[0] && !strcmp(toks[i].tok, tk.c_str())) {
      t = &toks[i];
      ti = i;
    }
  web->sendHeader("Cache-Control", "no-store");
  if (!t) {
    xSemaphoreGive(lock);
    web->send(200, "application/json", "{\"denied\":1}");
    return;
  }
  t->seen = millis();
  tick();
  Rec* r = live();
  const char* note = "";
  uint32_t made = 0;
  bool helped = false;
  bool isCaller = r && !strcmp(r->caller, t->name), isKeeper = r && !strcmp(r->keeper, t->name);

  if (!strcmp(op, "keeper")) {
    t->keeper = !strcmp(body, KEEPER_CODE);
    if (!t->keeper)
      note = "Wrong Keeper code";
  } else if (!strcmp(op, "avail"))
    t->on = t->keeper && body[0] == '1';
  else if (!strcmp(op, "find")) {
    const char* cat = line(&p);
    if (r)
      note = "Another call is in progress. Try again shortly.";
    else if (*p) {
      if (nrec == MAXREC) {
        memmove(recs, recs + 1, sizeof(Rec) * (MAXREC - 1));
        nrec--;
      }
      Rec& n = recs[nrec++];
      memset(&n, 0, sizeof(n));
      n.id = made = nextId++;
      n.when = arg("e");
      n.state = SEARCHING;
      copy(n.caller, t->name, sizeof(n.caller));
      copy(n.cat, cat, sizeof(n.cat));
      copy(n.desc, p, sizeof(n.desc));
      stateAt = millis();
      save();
    }
  } else if (!strcmp(op, "accept")) { // first Keeper to accept gets the call
    if (r && r->state == SEARCHING && t->on && !isCaller && !owed(*t)) {
      r->state = ACCEPTED;
      copy(r->keeper, t->name, sizeof(r->keeper));
      stateAt = millis();
      offerSdp[0] = answerSdp[0] = 0;
    } else
      note = "That request was already taken";
  } else if (!strcmp(op, "decline") && r && r->state == SEARCHING) {
    r->declined |= 1 << ti;
  } else if (!strcmp(op, "offer") && isCaller && r->state) {
    copy(offerSdp, body, SDP);
    answerSdp[0] = 0;
    gen = esp_random() | 1;
  } else if (!strcmp(op, "answer") && isKeeper) {
    if (strtoul(line(&p), nullptr, 10) == gen)
      copy(answerSdp, p, SDP);
  } else if (!strcmp(op, "connected") && (isCaller || isKeeper) && r->state == ACCEPTED) {
    r->state = CONNECTED;
    connAt = millis();
  } else if (!strcmp(op, "end") && (isCaller || isKeeper))
    finish(r->state == CONNECTED ? ENDED : CANCELLED);
  else if (!strcmp(op, "help") && t->keeper) {
    note = hubHelpRequest(t->name, t->dev, web->client().remoteIP().toString().c_str(), body, web->arg("e").c_str());
    helped = !*note;
  } else if (!strcmp(op, "report")) {
    Rec* o = owed(*t);
    if (o) {
      o->status = atoi(line(&p));
      o->more = atoi(line(&p));
      o->helpMade = atoi(line(&p));
      copy(o->asked, line(&p), sizeof(o->asked));
      copy(o->actions, line(&p), sizeof(o->actions));
      copy(o->outcome, p, sizeof(o->outcome));
      o->reported = 1;
      save();
    }
  }

  r = live();
  uint32_t want = made ? made : arg("c");
  Rec* show = nullptr;
  for (int i = 0; i < nrec; i++)
    if (recs[i].id == want && mine(recs[i], *t))
      show = &recs[i];
  if (r && mine(*r, *t))
    show = r;
  web->setContentLength(CONTENT_LENGTH_UNKNOWN);
  web->send(200, "application/json", "");
  put("{");
  str("me", t->name);
  str("note", note);
  num("helped", helped);
  num("admin", t->admin);
  num("keeper", t->keeper);
  num("on", t->on);
  if (show) {
    put("\"call\":{");
    rec(*show);
    num("gen", gen);
    if (show == r && !strcmp(r->keeper, t->name) && arg("g") != gen)
      str("offer", offerSdp);
    if (show == r && !strcmp(r->caller, t->name))
      str("answer", answerSdp);
    put("\"x\":0},");
  }
  if (r && r->state == SEARCHING && t->on && !owed(*t) && strcmp(r->caller, t->name) && !(r->declined & (1 << ti))) {
    put("\"ring\":{");
    rec(*r);
    put("\"x\":0},");
  }
  if (Rec* o = owed(*t)) {
    put("\"owed\":{");
    rec(*o);
    put("\"x\":0},");
  }
  if (t->admin) {
    put("\"keepers\":[");
    for (Tok& x : toks)
      if (x.keeper && millis() - x.seen < 8000) {
        put("{");
        str("name", x.name);
        num("on", x.on);
        put("\"x\":0},");
      }
    put("0],");
  }
  if (arg("h")) {
    put("\"hist\":[");
    for (int i = nrec - 1; i >= 0; i--)
      if (t->admin || mine(recs[i], *t)) {
        put("{");
        rec(recs[i]);
        put("\"x\":0},");
      }
    put("0],");
  }
  put("\"x\":0}");
  flush();
  xSemaphoreGive(lock);
  web->sendContent("");
}

static void page() {
  web->sendHeader("Cache-Control", "no-cache");
  web->send_P(200, "text/html; charset=utf-8", CALL_PAGE);
}

void callBegin(WebServer& server) {
  web = &server;
  lock = xSemaphoreCreateMutex();
  mem = (Mem*)calloc(1, sizeof(Mem));
  if (!mem) {
    Serial.println(F("[call] not enough memory; calling disabled"));
    return;
  }
  File f = LittleFS.open("/calls.bin", "r");
  if (f) {
    nrec = f.read((uint8_t*)recs, sizeof(recs)) / sizeof(Rec);
    f.close();
  }
  for (int i = 0; i < nrec; i++) {
    if (recs[i].state <= CONNECTED)
      recs[i].state = FAILED;
    if (recs[i].id >= nextId)
      nextId = recs[i].id + 1;
  }
  server.on("/call", HTTP_GET, page);
  server.on("/api", HTTP_POST, api);
  Serial.printf("[call] ready at /call, free heap %lu\n", (unsigned long)ESP.getFreeHeap());
}

/*
  Beacon - offline emergency communication hub for ESP32

  The ESP32 creates its own "Beacon" Wi-Fi network. Phones join it and open
  http://192.168.4.1/ to chat, ask for or offer help, report issues and call
  a Keeper. No internet or mobile signal is needed.

  Files:
    Beacon.ino                       Wi-Fi, web server, messaging and storage
    webpage.h                        main web app
    call_page.h                      calling page
    call_server.h, call_server.cpp   call setup
    beacon-icon.png                  app icon (stored in LittleFS)

  Libraries: ESP32 Arduino core and "WebSockets" by Markus Sattler.

  Messages are WebSocket text frames with fields separated by byte 0x1F.
  Phone to hub:
    J join          M chat          H edit          X delete        Q reaction
    S need help     R offer help    W claim         K update status
    I report issue  T report user   L name change   G call sign-in  P ping
  Admin only:
    A log in        B log out       N announcement  F moderation    V erase data
  Hub to phone: see "incoming frames" in webpage.h.

  Prototype only. This is not a certified emergency system.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <WebSocketsServer.h>
#include <Preferences.h>
#include <LittleFS.h>
#include "call_server.h"
#include <strings.h>
#include "webpage.h"

#ifndef WEBSOCKETS_SERVER_CLIENT_MAX
#define WEBSOCKETS_SERVER_CLIENT_MAX 5
#endif

// ---- Settings ----
static const char* AP_SSID = "Beacon";
static const char* AP_PASS = "Beacon8032"; 
static const uint8_t AP_CHANNEL = 6;
static const uint8_t AP_MAX_STATIONS = 6; 
static const char* ADMIN_PIN = "2000";    
static const bool CAPTIVE_DNS = true;     
static const uint16_t HTTP_PORT = 80;
static const uint16_t WS_PORT = 81; 
static const uint8_t RN_MAX_USERS = WEBSOCKETS_SERVER_CLIENT_MAX;

// Set to true to allow only chat and calls, which saves memory. Saved data is kept.
static const bool CHAT_AND_CALL_ONLY = false;
static const uint8_t RN_MAX_CHAT = 12; // kept small to fit in RAM
static const uint8_t RN_MAX_REQ = CHAT_AND_CALL_ONLY ? 1 : 20; // per list: SOS and relief
static const uint8_t RN_MAX_NOTES = CHAT_AND_CALL_ONLY ? 1 : 10;
static const uint8_t RN_MAX_REPORTS = CHAT_AND_CALL_ONLY ? 1 : 10;
static const uint8_t RN_MAX_NAME_REQS = CHAT_AND_CALL_ONLY ? 1 : 10;
static const uint8_t RN_MAX_ISSUES = CHAT_AND_CALL_ONLY ? 1 : 10;
static const uint8_t RN_MAX_BANS = 20;
static const uint8_t RN_MAX_SUSPENSIONS = 20;

// Input limits. A chat message can be 500 characters (up to 2000 bytes).
static const size_t RN_NAME_LEN = 16;
static const size_t RN_MSG_LEN = 2000;
static const size_t RN_MSG_CHARS = 500;
static const size_t RN_DESC_LEN = 240;
static const size_t RN_NOTE_LEN = 200;
static const size_t RN_RX_MAX = 2100; 
static const size_t RN_TX_MAX = 2400; 

// Spam protection and timeouts
static const uint32_t RN_MSG_GAP_MS = 600;
static const uint32_t RN_REQ_GAP_MS = 5000;
static const uint32_t RN_NOTE_GAP_MS = 1000;
static const uint32_t RN_ISSUE_GAP_MS = 3000;
static const uint32_t RN_DUP_SECS = 300;       // same person + same request within 5 minutes
static const uint32_t RN_JOIN_TIMEOUT = 15000; // drop connections that never join
static const uint32_t RN_STATS_MS = 5000;
static const uint32_t RN_LOG_MS = 15000;
static const uint8_t RN_PIN_MAX_FAILS = 5;
static const uint32_t RN_PIN_LOCK_MS = 60000;

// ---- Data structures ----
#define US "\037" // field separator
static const char USC = 0x1F;

struct ChatMsg {
  uint32_t id, t, senderSession, replyId;
  uint8_t deleted; // 0 no, 1 by sender, 2 by admin
  bool edited;
  char react[RN_MAX_USERS][33];
  char name[RN_NAME_LEN + 1];
  char text[RN_MSG_LEN + 1];
  char replyName[RN_NAME_LEN + 1];
  char replyText[61];
};

struct Req {
  uint32_t id, t;
  uint8_t cat, status;
  char name[RN_NAME_LEN + 1];
  char ownerId[33];
  char ownerIp[16];
  char desc[RN_DESC_LEN + 1];
};

struct Note {
  uint32_t id, t;
  char text[RN_NOTE_LEN + 1];
};

struct Report {
  uint32_t id, t, chatId;
  char reporter[RN_NAME_LEN + 1];
  char target[RN_NAME_LEN + 1];
  char reason[101];
};

struct NameReq {
  uint32_t id, session;
  bool pending;
  uint8_t status;
  char ip[16];
  char oldName[RN_NAME_LEN + 1];
  char newName[RN_NAME_LEN + 1];
  char reason[101];
};

struct Issue {
  uint32_t id, t, session;
  uint8_t category, urgency, status;
  char name[RN_NAME_LEN + 1];
  char ownerId[33];
  char ownerIp[16];
  char details[161];
  char area[23];
  char street[29];
  char landmark[29];
  char contact[17];
  char resolutionNote[121];
};

struct QueueSnapshot {
  uint32_t magic;
  uint16_t version;
  uint8_t sosCount, relCount, issueCount;
  uint32_t generation, savedAtEpoch;
  uint32_t nextSosId, nextRelId, nextIssueId;
  Req sos[RN_MAX_REQ];
  Req relief[RN_MAX_REQ];
  Issue issues[RN_MAX_ISSUES];
  uint32_t crc;
};

struct RnClient {
  bool connected, joined, admin, chatSuspended;
  uint32_t connectedAt, session, lastMsg, lastReq, lastNote, lastReport, lastIssue, winStart;
  uint8_t frames;
  char name[RN_NAME_LEN + 1];
  char deviceId[33];
};

static ChatMsg chatLog[RN_MAX_CHAT];
static uint8_t chatCount = 0;
static Req sosList[RN_MAX_REQ];
static uint8_t sosCount = 0;
static Req relList[RN_MAX_REQ];
static uint8_t relCount = 0;
static Note noteList[RN_MAX_NOTES];
static uint8_t noteCount = 0;
static Report reportList[RN_MAX_REPORTS];
static uint8_t reportCount = 0;
static NameReq nameReqs[RN_MAX_NAME_REQS];
static uint8_t nameReqCount = 0;
static Issue issueLog[RN_MAX_ISSUES];
static uint8_t issueCount = 0;
static uint32_t nextChatId = 1, nextSosId = 1, nextRelId = 1, nextNoteId = 1, nextReportId = 1, nextSessionId = 1,
                nextNameReqId = 1, nextIssueId = 1;
static QueueSnapshot queueSnapshot;
static bool queueStorageReady = false;
static uint8_t queueRecoveryState = 0;
static int8_t queueStorageSlot = -1;
static uint32_t queueStorageGeneration = 0, queueSavedAtEpoch = 0;

static RnClient clients[WEBSOCKETS_SERVER_CLIENT_MAX];
static char rxBuf[RN_RX_MAX + 1];
static char txBuf[RN_TX_MAX];
static uint32_t lastStats = 0, lastLog = 0, pinLockUntil = 0;
static uint8_t pinFails = 0;
static uint32_t nameEpoch = 0;

WebServer server(HTTP_PORT);
WebSocketsServer webSocket(WS_PORT);
DNSServer dnsServer;
Preferences settings;

// ---- Text cleanup, formatting and sending ----
static uint32_t upOffset = 0; // keeps times in order after a restart

static inline uint32_t upSec() {
  return millis() / 1000UL + upOffset;
}

static size_t clampLen(int n) {
  if (n < 0)
    return 0;
  if ((size_t)n >= RN_TX_MAX)
    return RN_TX_MAX - 1;
  return (size_t)n;
}

static size_t cleanText(char* dst, size_t cap, const char* src) {
  size_t n = 0;
  while (*src == ' ')
    src++;
  while (*src) {
    uint8_t c = (uint8_t)*src;
    size_t len = 1;
    if (c < 0x80)
      len = 1;
    else if (c >= 0xC2 && c <= 0xDF)
      len = 2;
    else if ((c & 0xF0) == 0xE0)
      len = 3;
    else if (c >= 0xF0 && c <= 0xF4)
      len = 4;
    else
      len = 0;
    if (len > 1) {
      for (size_t k = 1; k < len; k++) {
        if ((((uint8_t)src[k]) & 0xC0) != 0x80) {
          len = 0;
          break;
        }
      }
      if (len) {
        uint8_t b1 = (uint8_t)src[1];
        if (c == 0xE0 && b1 < 0xA0)
          len = 0; // overlong
        else if (c == 0xED && b1 >= 0xA0)
          len = 0; // surrogates
        else if (c == 0xF0 && b1 < 0x90)
          len = 0; // overlong
        else if (c == 0xF4 && b1 >= 0x90)
          len = 0; // > U+10FFFF
      }
    }
    if (len == 0) { // invalid byte -> '?'
      if (n + 1 >= cap)
        break;
      dst[n++] = '?';
      src++;
      continue;
    }
    if (n + len >= cap)
      break; // would not fit
    if (len == 1) {
      if (c < 0x20 || c == 0x7F)
        c = ' ';
      dst[n++] = (char)c;
      src++;
    } else {
      memcpy(dst + n, src, len);
      n += len;
      src += len;
    }
  }
  while (n > 0 && dst[n - 1] == ' ')
    n--;
  dst[n] = 0;
  return n;
}

static bool validDeviceId(char* dst, const char* raw) {
  if (strlen(raw) != 32) {
    dst[0] = 0;
    return false;
  }
  for (uint8_t i = 0; i < 32; i++) {
    char c = raw[i];
    if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) {
      dst[0] = 0;
      return false;
    }
    dst[i] = c;
  }
  dst[32] = 0;
  return true;
}

// Names: 1 to 16 letters, numbers, spaces, _ . or -
static bool cleanName(char* dst, const char* src) {
  while (*src == ' ')
    src++;
  size_t n = 0;
  for (; *src; ++src) {
    char ch = *src;
    bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == ' ' ||
              ch == '_' || ch == '.' || ch == '-';
    if (!ok || n >= RN_NAME_LEN)
      return false;
    dst[n++] = ch;
  }
  while (n > 0 && dst[n - 1] == ' ')
    n--;
  dst[n] = 0;
  return n > 0;
}

static bool pinMatches(const char* in) {
  size_t a = strlen(in), b = strlen(ADMIN_PIN);
  uint8_t diff = (a != b);
  for (size_t i = 0; i < b; i++) {
    char x = (i < a) ? in[i] : 0;
    diff |= (uint8_t)(x ^ ADMIN_PIN[i]);
  }
  return diff == 0;
}

static uint8_t onlineCount() {
  uint8_t n = 0;
  for (uint8_t i = 0; i < RN_MAX_USERS; i++)
    if (clients[i].joined)
      n++;
  return n;
}

static void sendTo(uint8_t num, size_t len) {
  webSocket.sendTXT(num, txBuf, len);
}

static void sendAll(size_t len, bool adminOnly) {
  for (uint8_t i = 0; i < RN_MAX_USERS; i++) {
    if (clients[i].joined && (!adminOnly || clients[i].admin))
      webSocket.sendTXT(i, txBuf, len);
  }
}

static void sendErr(uint8_t num, const char* code, const char* msg) {
  size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "E" US "%s" US "%s", code, msg));
  sendTo(num, n);
}

static size_t fmtNameReset() {
  return clampLen(snprintf(txBuf, RN_TX_MAX, "!" US "P" US "%lu", (unsigned long)nameEpoch));
}

static bool isBanned(const char* name) {
  for (uint8_t i = 0; i < RN_MAX_BANS; i++) {
    String key = String("ban") + String(i), saved = settings.getString(key.c_str(), "");
    if (saved.length() && strcasecmp(saved.c_str(), name) == 0)
      return true;
  }
  return false;
}

static bool saveBan(const char* name) {
  if (isBanned(name))
    return true;
  for (uint8_t i = 0; i < RN_MAX_BANS; i++) {
    String key = String("ban") + String(i);
    if (!settings.getString(key.c_str(), "").length())
      return settings.putString(key.c_str(), name) > 0;
  }
  return false;
}

static void removeBan(const char* name) {
  for (uint8_t i = 0; i < RN_MAX_BANS; i++) {
    String key = String("ban") + String(i), saved = settings.getString(key.c_str(), "");
    if (saved.length() && strcasecmp(saved.c_str(), name) == 0)
      settings.remove(key.c_str());
  }
}

static bool isSuspended(const char* name) {
  for (uint8_t i = 0; i < RN_MAX_SUSPENSIONS; i++) {
    String key = String("sus") + String(i), saved = settings.getString(key.c_str(), "");
    if (saved.length() && strcasecmp(saved.c_str(), name) == 0)
      return true;
  }
  return false;
}

static bool setSuspended(const char* name, bool suspend) {
  for (uint8_t i = 0; i < RN_MAX_SUSPENSIONS; i++) {
    String key = String("sus") + String(i), saved = settings.getString(key.c_str(), "");
    if (saved.length() && strcasecmp(saved.c_str(), name) == 0) {
      if (!suspend)
        settings.remove(key.c_str());
      return true;
    }
    if (suspend && !saved.length())
      return settings.putString(key.c_str(), name) > 0;
  }
  return !suspend;
}

static bool boundNameForIp(const char* ip, char* name, size_t cap) {
  String key = "dev";
  for (const char* p = ip; *p; p++)
    key += *p == '.' ? '_' : *p;
  String saved = settings.getString(key.c_str(), "");
  if (!saved.length())
    return false;
  snprintf(name, cap, "%s", saved.c_str());
  return true;
}

static bool storeDeviceName(const char* ip, const char* name) {
  String key = "dev";
  for (const char* p = ip; *p; p++)
    key += *p == '.' ? '_' : *p;
  return settings.putString(key.c_str(), name) > 0;
}

static size_t fmtChat(const ChatMsg& m) {
  size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "C" US "%lu" US "%lu" US "%s" US "%s" US "%u" US "%lu" US "%s" US "%s",
                               (unsigned long)m.id, (unsigned long)m.t, m.name, m.deleted ? "" : m.text,
                               (unsigned)m.deleted, (unsigned long)m.replyId, m.replyName, m.replyText));
  for (uint8_t i = 0; i < RN_MAX_USERS; i++) {
    if (!m.react[i][0])
      continue;
    bool seen = false;
    for (uint8_t j = 0; j < i; j++)
      if (!strcmp(m.react[i], m.react[j])) {
        seen = true;
        break;
      }
    if (seen)
      continue;
    uint8_t count = 0;
    for (uint8_t j = 0; j < RN_MAX_USERS; j++)
      if (!strcmp(m.react[i], m.react[j]))
        count++;
    size_t need = strlen(m.react[i]) + 6;
    if (n + need >= RN_TX_MAX)
      break;
    n += clampLen(snprintf(txBuf + n, RN_TX_MAX - n, US "%s" US "%u", m.react[i], count));
  }
  return n;
}

// A phone number is shown only to the request owner, admins and helpers who claimed it.
struct Claim {
  char kind;
  uint32_t reqId;
  char key[33];
  char name[RN_NAME_LEN + 1];
};

static const uint8_t RN_MAX_CLAIMS = CHAT_AND_CALL_ONLY ? 1 : 40;
static Claim claims[RN_MAX_CLAIMS];
static uint8_t claimCount = 0;

static String claimKey(uint8_t num) {
  return clients[num].deviceId[0] ? String(clients[num].deviceId) : webSocket.remoteIP(num).toString();
}

static bool ownsReq(uint8_t num, const Req& r) {
  return r.ownerId[0] ? !strcmp(clients[num].deviceId, r.ownerId)
                      : (r.ownerIp[0] && webSocket.remoteIP(num).toString() == r.ownerIp);
}

static int findClaim(char kind, uint32_t id, const char* key) {
  for (uint8_t i = 0; i < claimCount; i++)
    if (claims[i].kind == kind && claims[i].reqId == id && !strcmp(claims[i].key, key))
      return i;
  return -1;
}

static size_t fmtEdit(const ChatMsg& m);

static void sendReqTo(uint8_t num, char kind, const Req& r) {
  bool mine = findClaim(kind, r.id, claimKey(num).c_str()) >= 0;
  bool allowed = mine || clients[num].admin || ownsReq(num, r);
  char desc[RN_DESC_LEN + 1];
  snprintf(desc, sizeof(desc), "%s", r.desc);
  bool locked = false;
  char* c = strstr(desc, "|C:"); // phone number inside the description
  if (!allowed && c) {
    char* end = strchr(c + 1, '|');
    if (end)
      memmove(c, end, strlen(end) + 1);
    else
      *c = 0;
    locked = true;
  }
  String helpers;
  for (uint8_t i = 0; i < claimCount; i++)
    if (claims[i].kind == kind && claims[i].reqId == r.id) {
      if (helpers.length())
        helpers += ", ";
      helpers += claims[i].name;
    }
  sendTo(num, clampLen(snprintf(txBuf, RN_TX_MAX,
                                "%c" US "%lu" US "%lu" US "%s" US "%u" US "%u" US "%s" US "%s" US "%d" US "%d", kind,
                                (unsigned long)r.id, (unsigned long)r.t, r.name, (unsigned)r.cat, (unsigned)r.status,
                                desc, helpers.c_str(), mine ? 1 : 0, locked ? 1 : 0)));
}

static void broadcastReq(char kind, const Req& r) {
  for (uint8_t j = 0; j < RN_MAX_USERS; j++)
    if (clients[j].joined)
      sendReqTo(j, kind, r);
}

static void sendAllReqsTo(uint8_t num) {
  for (uint8_t i = 0; i < sosCount; i++)
    sendReqTo(num, 'S', sosList[i]);
  for (uint8_t i = 0; i < relCount; i++)
    sendReqTo(num, 'R', relList[i]);
}

static void postSystem(const char* text);

static void handleClaim(uint8_t num, const char* kindRaw, const char* idRaw) {
  RnClient& c = clients[num];
  static uint32_t lastClaim[RN_MAX_USERS];
  char kind = kindRaw[0];
  uint32_t id = strtoul(idRaw, nullptr, 10);
  if (!c.joined || (kind != 'S' && kind != 'R'))
    return;
  Req* list = kind == 'S' ? sosList : relList;
  uint8_t count = kind == 'S' ? sosCount : relCount;
  Req* r = nullptr;
  for (uint8_t i = 0; i < count; i++)
    if (list[i].id == id)
      r = &list[i];
  if (!r || r->status == 2) {
    sendErr(num, "bad", "This request is no longer open");
    return;
  }
  if (ownsReq(num, *r)) {
    sendErr(num, "bad", "This is your own request");
    return;
  }
  if (lastClaim[num] && millis() - lastClaim[num] < 3000) {
    sendErr(num, "rate", "Please wait a moment");
    return;
  }
  lastClaim[num] = millis();
  String key = claimKey(num);
  int at = findClaim(kind, id, key.c_str());
  bool adding = at < 0;
  if (adding) {
    if (claimCount >= RN_MAX_CLAIMS) {
      sendErr(num, "queuefull", "Too many helpers recorded. Ask an admin to clear old requests.");
      return;
    }
    Claim& k = claims[claimCount++];
    memset(&k, 0, sizeof(k));
    k.kind = kind;
    k.reqId = id;
    snprintf(k.key, sizeof(k.key), "%s", key.c_str());
    snprintf(k.name, sizeof(k.name), "%s", c.name);
  } else {
    memmove(&claims[at], &claims[at + 1], sizeof(Claim) * (claimCount - at - 1));
    claimCount--;
  }
  broadcastReq(kind, *r);
  char line[120];
  if (!adding)
    snprintf(line, sizeof(line), "%s can no longer help %s", c.name, r->name);
  else if (kind == 'S')
    snprintf(line, sizeof(line), "%s is on the way to help %s", c.name, r->name);
  else
    snprintf(line, sizeof(line), "%s wants %s's offer of help", c.name, r->name);
  postSystem(line);
}

static size_t fmtNote(const Note& n) {
  return clampLen(
      snprintf(txBuf, RN_TX_MAX, "N" US "%lu" US "%lu" US "%s", (unsigned long)n.id, (unsigned long)n.t, n.text));
}

static size_t fmtReport(const Report& r) {
  return clampLen(snprintf(txBuf, RN_TX_MAX, "G" US "%lu" US "%lu" US "%s" US "%s" US "%lu" US "%s",
                           (unsigned long)r.id, (unsigned long)r.t, r.reporter, r.target, (unsigned long)r.chatId,
                           r.reason));
}

static size_t fmtNameReq(const NameReq& r) {
  return clampLen(snprintf(txBuf, RN_TX_MAX, "L" US "%lu" US "%s" US "%s" US "%s" US "%u", (unsigned long)r.id,
                           r.oldName, r.newName, r.reason, (unsigned)r.status));
}

static size_t fmtModeration(char kind, const char* name) {
  return clampLen(snprintf(txBuf, RN_TX_MAX, "F" US "%c" US "%s", kind, name));
}

static size_t fmtIssue(const Issue& r) {
  return clampLen(snprintf(txBuf, RN_TX_MAX,
                           "I" US "%lu" US "%lu" US "%s" US "%u" US "%u" US "%s" US "%s" US "%s" US "%s" US "%s" US
                           "%u" US "%s",
                           (unsigned long)r.id, (unsigned long)r.t, r.name, (unsigned)r.category, (unsigned)r.urgency,
                           r.details, r.area, r.street, r.landmark, r.contact, (unsigned)r.status, r.resolutionNote));
}

static void sendModeration(uint8_t num, char kind, const char* name) {
  sendTo(num, fmtModeration(kind, name));
}

static void notifyAdminsModeration(char kind, const char* name) {
  size_t n = fmtModeration(kind, name);
  for (uint8_t i = 0; i < RN_MAX_USERS; i++)
    if (clients[i].joined && clients[i].admin)
      sendTo(i, n);
}

static void sendModerationHistory(uint8_t num) {
  if (!clients[num].admin)
    return;
  for (uint8_t i = 0; i < RN_MAX_SUSPENSIONS; i++) {
    String key = String("sus") + String(i), name = settings.getString(key.c_str(), "");
    if (name.length())
      sendModeration(num, 'S', name.c_str());
  }
  for (uint8_t i = 0; i < RN_MAX_BANS; i++) {
    String key = String("ban") + String(i), name = settings.getString(key.c_str(), "");
    if (name.length())
      sendModeration(num, 'T', name.c_str());
  }
  for (uint8_t i = 0; i < reportCount; i++)
    sendModeration(num, 'R', reportList[i].target);
}

static void sendIssueHistory(uint8_t num) {
  String ip = webSocket.remoteIP(num).toString();
  for (uint8_t i = 0; i < issueCount; i++) {
    bool owns = issueLog[i].ownerId[0] ? !strcmp(clients[num].deviceId, issueLog[i].ownerId)
                                       : (issueLog[i].ownerIp[0] && ip == issueLog[i].ownerIp);
    if (clients[num].admin || owns)
      sendTo(num, fmtIssue(issueLog[i]));
  }
}

static void sendQueueStatusNotice(uint8_t num, char kind, uint32_t id, uint8_t status) {
  size_t n =
      clampLen(snprintf(txBuf, RN_TX_MAX, "B" US "%c" US "%lu" US "%u", kind, (unsigned long)id, (unsigned)status));
  sendTo(num, n);
}

static void sendOwnedStatusHistory(uint8_t num) {
  if (clients[num].admin)
    return;
  String ip = webSocket.remoteIP(num).toString();
  for (uint8_t i = 0; i < sosCount; i++)
    if ((sosList[i].ownerId[0] ? !strcmp(sosList[i].ownerId, clients[num].deviceId)
                               : (sosList[i].ownerIp[0] && ip == sosList[i].ownerIp)) &&
        sosList[i].status)
      sendQueueStatusNotice(num, 'S', sosList[i].id, sosList[i].status);
  for (uint8_t i = 0; i < relCount; i++)
    if ((relList[i].ownerId[0] ? !strcmp(relList[i].ownerId, clients[num].deviceId)
                               : (relList[i].ownerIp[0] && ip == relList[i].ownerIp)) &&
        relList[i].status)
      sendQueueStatusNotice(num, 'R', relList[i].id, relList[i].status);
  for (uint8_t i = 0; i < issueCount; i++)
    if ((issueLog[i].ownerId[0] ? !strcmp(issueLog[i].ownerId, clients[num].deviceId)
                                : (issueLog[i].ownerIp[0] && ip == issueLog[i].ownerIp)) &&
        issueLog[i].status)
      sendQueueStatusNotice(num, 'I', issueLog[i].id, issueLog[i].status);
}

static uint32_t queueCrc(const QueueSnapshot& q) {
  const uint8_t* p = (const uint8_t*)&q;
  uint32_t crc = 0xFFFFFFFFUL;
  for (size_t i = 0; i < sizeof(QueueSnapshot) - sizeof(q.crc); i++) {
    crc ^= p[i];
    for (uint8_t b = 0; b < 8; b++)
      crc = (crc >> 1) ^ (0xEDB88320UL & (0UL - (crc & 1UL)));
  }
  return ~crc;
}

static uint32_t parseClientEpoch(const char* raw) {
  if (!raw || !*raw)
    return 0;
  char* end = nullptr;
  unsigned long t = strtoul(raw, &end, 10);
  return *end == 0 && t >= 1577836800UL && t <= 4102444800UL ? (uint32_t)t : 0;
}

static bool readQueueSnapshot(const char* path) {
  File file = LittleFS.open(path, "r");
  if (!file || file.size() != sizeof(QueueSnapshot)) {
    if (file)
      file.close();
    return false;
  }
  size_t n = file.read((uint8_t*)&queueSnapshot, sizeof(QueueSnapshot));
  file.close();
  return n == sizeof(QueueSnapshot) && queueSnapshot.magic == 0x524E5155UL && queueSnapshot.version == 2 &&
         queueSnapshot.sosCount <= RN_MAX_REQ && queueSnapshot.relCount <= RN_MAX_REQ &&
         queueSnapshot.issueCount <= RN_MAX_ISSUES && queueSnapshot.crc == queueCrc(queueSnapshot);
}

static void applyQueueSnapshot() {
  sosCount = queueSnapshot.sosCount;
  relCount = queueSnapshot.relCount;
  issueCount = queueSnapshot.issueCount;
  memcpy(sosList, queueSnapshot.sos, sizeof(sosList));
  memcpy(relList, queueSnapshot.relief, sizeof(relList));
  memcpy(issueLog, queueSnapshot.issues, sizeof(issueLog));
  for (uint8_t i = 0; i < issueCount; i++)
    issueLog[i].session = 0;
  nextSosId = queueSnapshot.nextSosId ? queueSnapshot.nextSosId : 1;
  nextRelId = queueSnapshot.nextRelId ? queueSnapshot.nextRelId : 1;
  nextIssueId = queueSnapshot.nextIssueId ? queueSnapshot.nextIssueId : 1;
  queueSavedAtEpoch = queueSnapshot.savedAtEpoch;
}

static void loadPersistentQueues() {
  if (!LittleFS.begin(true)) {
    queueRecoveryState = 0;
    Serial.println(F("[storage] LittleFS unavailable; queue recovery disabled"));
    return;
  }
  queueStorageReady = true;
  bool have = false;
  bool foundFiles = LittleFS.exists("/queues0.bin") || LittleFS.exists("/queues1.bin");
  uint32_t chosenGeneration = 0;
  if (readQueueSnapshot("/queues0.bin")) {
    applyQueueSnapshot();
    chosenGeneration = queueSnapshot.generation;
    queueStorageSlot = 0;
    have = true;
  }
  if (readQueueSnapshot("/queues1.bin") && (!have || (int32_t)(queueSnapshot.generation - chosenGeneration) > 0)) {
    applyQueueSnapshot();
    chosenGeneration = queueSnapshot.generation;
    queueStorageSlot = 1;
    have = true;
  }
  queueStorageGeneration = have ? chosenGeneration : 0;
  queueRecoveryState = have ? 2 : (foundFiles ? 3 : 1);
  Serial.printf("[storage] queue recovery %s; SOS=%u relief=%u issues=%u\n",
                have ? "loaded" : (foundFiles ? "failed; invalid snapshot" : "ready; no snapshot"), (unsigned)sosCount,
                (unsigned)relCount, (unsigned)issueCount);
}

static bool savePersistentQueues(uint32_t savedAtEpoch) {
  if (!queueStorageReady)
    return false;
  memset(&queueSnapshot, 0, sizeof(queueSnapshot));
  queueSnapshot.magic = 0x524E5155UL;
  queueSnapshot.version = 2;
  queueSnapshot.sosCount = sosCount;
  queueSnapshot.relCount = relCount;
  queueSnapshot.issueCount = issueCount;
  queueSnapshot.generation = queueStorageGeneration + 1;
  queueSnapshot.nextSosId = nextSosId;
  queueSnapshot.nextRelId = nextRelId;
  queueSnapshot.nextIssueId = nextIssueId;
  queueSnapshot.savedAtEpoch = savedAtEpoch;
  memcpy(queueSnapshot.sos, sosList, sizeof(sosList));
  memcpy(queueSnapshot.relief, relList, sizeof(relList));
  memcpy(queueSnapshot.issues, issueLog, sizeof(issueLog));
  queueSnapshot.crc = queueCrc(queueSnapshot);
  int8_t target = queueStorageSlot == 0 ? 1 : 0;
  const char* path = target ? "/queues1.bin" : "/queues0.bin";
  File file = LittleFS.open(path, "w");
  if (!file)
    return false;
  size_t written = file.write((const uint8_t*)&queueSnapshot, sizeof(QueueSnapshot));
  file.flush();
  file.close();
  if (written != sizeof(QueueSnapshot) || !readQueueSnapshot(path))
    return false;
  queueStorageSlot = target;
  queueStorageGeneration = queueSnapshot.generation;
  queueSavedAtEpoch = queueSnapshot.savedAtEpoch;
  return true;
}

static void sendQueueFullNotice(uint8_t num, char kind) {
  const char* message = kind == 'I' ? "Issue queue full. Export and archive a resolved issue to accept more."
                                    : "Help queue full. Export and archive a resolved request to accept more.";
  sendErr(num, "queuefull", message);
}

static void removeIssueAt(uint8_t index) {
  if (index + 1 < issueCount)
    memmove(&issueLog[index], &issueLog[index + 1], sizeof(Issue) * (issueCount - index - 1));
  if (issueCount) {
    issueCount--;
    memset(&issueLog[issueCount], 0, sizeof(Issue));
  }
}

static void removeRequestAt(Req* arr, uint8_t& count, uint8_t index) {
  if (index + 1 < count)
    memmove(&arr[index], &arr[index + 1], sizeof(Req) * (count - index - 1));
  if (count) {
    count--;
    memset(&arr[count], 0, sizeof(Req));
  }
}

static size_t fmtCount() {
  return clampLen(snprintf(txBuf, RN_TX_MAX, "U" US "%u", (unsigned)onlineCount()));
}

static size_t fmtStats() {
  return clampLen(snprintf(
      txBuf, RN_TX_MAX, "D" US "%lu" US "%u" US "%lu" US "%lu" US "%u" US "%u" US "%lu" US "%lu" US "%u",
      (unsigned long)(millis() / 1000UL), (unsigned)WiFi.softAPgetStationNum(), (unsigned long)ESP.getFreeHeap(),
      (unsigned long)ESP.getMinFreeHeap(), (unsigned)onlineCount(), queueStorageReady ? 1U : 0U,
      (unsigned long)queueSavedAtEpoch, (unsigned long)queueStorageGeneration, (unsigned)queueRecoveryState));
}

static size_t fmtUsers() {
  size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "O" US "%u", (unsigned)onlineCount()));
  for (uint8_t i = 0; i < RN_MAX_USERS; i++) {
    if (!clients[i].joined)
      continue;
    if (n + RN_NAME_LEN + 2 >= RN_TX_MAX)
      break;
    n += clampLen(snprintf(txBuf + n, RN_TX_MAX - n, US "%s", clients[i].name));
  }
  return n;
}

static void pushAdminInfo() { // send stats and user list to admins
  size_t n = fmtStats();
  sendAll(n, true);
  n = fmtUsers();
  sendAll(n, true);
}

static void postSystem(const char* text); // shows admin actions in chat

// When a list is full, the oldest entry is removed.
static ChatMsg* chatPush() {
  if (chatCount >= RN_MAX_CHAT) {
    memmove(&chatLog[0], &chatLog[1], sizeof(ChatMsg) * (RN_MAX_CHAT - 1));
    chatCount = RN_MAX_CHAT - 1;
  }
  ChatMsg* m = &chatLog[chatCount++];
  memset(m, 0, sizeof(ChatMsg));
  return m;
}

static Req* reqPush(Req* arr, uint8_t& count) {
  if (count >= RN_MAX_REQ)
    return nullptr;
  Req* r = &arr[count++];
  memset(r, 0, sizeof(Req));
  return r;
}

static Note* notePush() {
  if (noteCount >= RN_MAX_NOTES) {
    memmove(&noteList[0], &noteList[1], sizeof(Note) * (RN_MAX_NOTES - 1));
    noteCount = RN_MAX_NOTES - 1;
  }
  Note* n = &noteList[noteCount++];
  memset(n, 0, sizeof(Note));
  return n;
}

// ---- Wi-Fi ----
static void setupWifi() {
  IPAddress ip(192, 168, 4, 1), mask(255, 255, 255, 0);
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(ip, ip, mask);
  if (!WiFi.softAP(AP_SSID, AP_PASS, AP_CHANNEL, 0, AP_MAX_STATIONS)) {
    Serial.println(F("[wifi] secured softAP failed to start - restarting"));
    delay(3000);
    ESP.restart();
  }
  if (CAPTIVE_DNS)
    dnsServer.start(53, "*", ip);
  Serial.printf("[wifi] AP '%s' up, IP %s\n", AP_SSID, WiFi.softAPIP().toString().c_str());
}

// ---- Web server ----
static void redirectHome() {
  server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
  server.send(302, "text/plain", "");
}

static void serveBeaconIcon() {
  File icon = LittleFS.open("/beacon-icon.png", "r");
  if (!icon) {
    server.send(404, "text/plain", "Beacon icon is not installed in LittleFS");
    return;
  }
  server.sendHeader("Cache-Control", "no-cache");
  server.streamFile(icon, "image/png");
  icon.close();
}

static void setupWeb() {
  server.on("/", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-cache");
    server.sendHeader("X-Content-Type-Options", "nosniff");
    server.sendHeader("X-Frame-Options", "DENY");
    server.sendHeader("Referrer-Policy", "no-referrer");
    server.send_P(200, "text/html", PAGE_HTML);
  });
  server.on("/health", HTTP_GET, []() {
    server.send(200, "text/plain", "ok");
  });
  server.on("/beacon-icon.png", HTTP_GET, serveBeaconIcon);
  server.on("/favicon.ico", HTTP_GET, serveBeaconIcon);
  server.onNotFound([]() {
    if (CAPTIVE_DNS)
      redirectHome(); // opens the app from the phone's Wi-Fi sign-in prompt
    else
      server.send(404, "text/plain", "Not found");
  });
  server.begin();
  Serial.printf("[http] listening on port %u\n", (unsigned)HTTP_PORT);
}

// ---- Chat, help, issue and admin handlers ----
static void resetClient(uint8_t num) {
  memset(&clients[num], 0, sizeof(RnClient));
}

static void sendHistory(uint8_t num) {
  for (uint8_t i = 0; i < chatCount; i++) {
    sendTo(num, fmtChat(chatLog[i]));
    if (chatLog[i].edited && !chatLog[i].deleted)
      sendTo(num, fmtEdit(chatLog[i]));
  }
  sendAllReqsTo(num);
  for (uint8_t i = 0; i < noteCount; i++) {
    sendTo(num, fmtNote(noteList[i]));
  }
  sendIssueHistory(num);
  sendOwnedStatusHistory(num);
  if (clients[num].admin)
    for (uint8_t i = 0; i < reportCount; i++)
      sendTo(num, fmtReport(reportList[i]));
  if (clients[num].admin)
    for (uint8_t i = 0; i < nameReqCount; i++)
      if (nameReqs[i].pending)
        sendTo(num, fmtNameReq(nameReqs[i]));
  size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "H"));
  sendTo(num, n);
}

static void announceSystem(const char* name, const char* what) {
  size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "I" US "%s %s", name, what));
  sendAll(n, false);
}

static void broadcastReactions(ChatMsg& m);

static void handleJoin(uint8_t num, const char* raw, const char* deviceRaw, const char* epochRaw) {
  RnClient& c = clients[num];
  if (c.joined) {
    sendErr(num, "bad", "Already joined");
    return;
  }
  if ((uint32_t)strtoul(epochRaw, nullptr, 10) != nameEpoch) {
    sendTo(num, fmtNameReset());
    return;
  } // stale saved name
  char name[RN_NAME_LEN + 1];
  if (!cleanName(name, raw)) {
    sendErr(num, "name", "Name must be 1-16 characters: letters, numbers, space, _ . -");
    return;
  }
  String ip = webSocket.remoteIP(num).toString();
  char boundName[RN_NAME_LEN + 1] = "";
  if (boundNameForIp(ip.c_str(), boundName, sizeof(boundName)) && strcasecmp(boundName, name) != 0) {
    char msg[80];
    snprintf(msg, sizeof(msg), "This phone is locked to %s", boundName);
    sendErr(num, "locked", msg);
    return;
  }
  if (isBanned(name)) {
    sendErr(num, "banned", "This name has been banned by an administrator");
    return;
  }
  for (uint8_t i = 0; i < RN_MAX_USERS; i++) {
    if (i != num && clients[i].joined && strcasecmp(clients[i].name, name) == 0) {
      if (webSocket.remoteIP(i).toString() != ip) {
        sendErr(num, "dup", "That name is already in use");
        return;
      }
      // Same phone: the new page takes over from the old one, which is told not to rejoin.
      sendErr(i, "moved", "Beacon was opened again on this phone");
      resetClient(i);
      webSocket.disconnect(i);
    }
  }
  if (!boundName[0] && !storeDeviceName(ip.c_str(), name)) {
    sendErr(num, "locked", "Could not save this phone's name lock");
    return;
  }
  snprintf(c.name, sizeof(c.name), "%s", name);
  validDeviceId(c.deviceId, deviceRaw);
  c.session = nextSessionId++;
  c.joined = true;
  c.admin = false;
  c.chatSuspended = isSuspended(name);
  for (uint8_t i = 0; i < chatCount; i++) {
    if (chatLog[i].react[num][0]) {
      chatLog[i].react[num][0] = 0;
      broadcastReactions(chatLog[i]);
    }
  }

  size_t n =
      clampLen(snprintf(txBuf, RN_TX_MAX, "W" US "%u" US "%s" US "%lu" US "%u" US "%u" US "%u" US "%u" US "%u",
                        (unsigned)num, c.name, (unsigned long)upSec(), (unsigned)onlineCount(), (unsigned)RN_MAX_CHAT,
                        (unsigned)RN_MAX_REQ, (unsigned)RN_MAX_NOTES, c.chatSuspended ? 1U : 0U));
  sendTo(num, n);
  sendHistory(num);
  announceSystem(c.name, "joined");
  n = fmtCount();
  sendAll(n, false);
  pushAdminInfo();
  Serial.printf("[ws] #%u joined as '%s'\n", (unsigned)num, c.name);
}

static void handleLeave(uint8_t num) {
  RnClient& c = clients[num];
  bool wasJoined = c.joined;
  char name[RN_NAME_LEN + 1];
  snprintf(name, sizeof(name), "%s", c.name);
  resetClient(num);
  if (wasJoined) {
    announceSystem(name, "left");
    size_t n = fmtCount();
    sendAll(n, false);
    pushAdminInfo();
    Serial.printf("[ws] #%u '%s' left\n", (unsigned)num, name);
  }
}

static ChatMsg* findChat(uint32_t id);

static size_t utf8CharCount(const char* text) {
  size_t count = 0;
  for (const uint8_t* p = (const uint8_t*)text; *p; ++p)
    if ((*p & 0xC0) != 0x80)
      count++;
  return count;
}

// A chat entry with an empty name is a hub notice. Users cannot join with an empty name.
static void postSystem(const char* text) {
  ChatMsg* m = chatPush();
  m->id = nextChatId++;
  m->t = upSec();
  cleanText(m->text, sizeof(m->text), text);
  sendAll(fmtChat(*m), false);
}

static void handleChat(uint8_t num, const char* raw, const char* replyIdRaw) {
  RnClient& c = clients[num];
  if (c.chatSuspended) {
    sendErr(num, "suspended", "Chat sending is suspended by an administrator");
    return;
  }
  if (utf8CharCount(raw) > RN_MSG_CHARS) {
    sendErr(num, "bad", "Chat messages can be up to 500 characters");
    return;
  }
  char text[RN_MSG_LEN + 1];
  if (cleanText(text, sizeof(text), raw) == 0)
    return;
  char* replyEnd = nullptr;
  unsigned long replyId = strtoul(replyIdRaw, &replyEnd, 10);
  if (*replyIdRaw && *replyEnd) {
    sendErr(num, "bad", "Invalid reply reference");
    return;
  }
  ChatMsg* reply = replyId ? findChat((uint32_t)replyId) : nullptr;
  if (replyId && !reply) {
    sendErr(num, "bad", "That message is no longer available");
    return;
  }
  uint32_t now = millis();
  if (now - c.lastMsg < RN_MSG_GAP_MS) {
    sendErr(num, "rate", "Slow down a little");
    return;
  }
  c.lastMsg = now;
  ChatMsg* m = chatPush();
  m->id = nextChatId++;
  m->t = upSec();
  snprintf(m->name, sizeof(m->name), "%s", c.name);
  m->senderSession = c.session;
  snprintf(m->text, sizeof(m->text), "%s", text);
  m->replyId = reply ? reply->id : 0;
  if (reply) {
    snprintf(m->replyName, sizeof(m->replyName), "%s", reply->name);
    cleanText(m->replyText, sizeof(m->replyText),
              reply->deleted == 2 ? "This message was deleted by an admin"
              : reply->deleted    ? "This message was deleted"
                                  : reply->text);
  }
  size_t n = fmtChat(*m);
  sendAll(n, false); // the sender's copy confirms delivery
}

static ChatMsg* findChat(uint32_t id) {
  for (uint8_t i = 0; i < chatCount; i++)
    if (chatLog[i].id == id)
      return &chatLog[i];
  return nullptr;
}

static void broadcastReactions(ChatMsg& m) {
  size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "V" US "%lu", (unsigned long)m.id));
  for (uint8_t i = 0; i < RN_MAX_USERS; i++) {
    if (!m.react[i][0])
      continue;
    bool seen = false;
    for (uint8_t j = 0; j < i; j++)
      if (!strcmp(m.react[i], m.react[j])) {
        seen = true;
        break;
      }
    if (seen)
      continue;
    uint8_t count = 0;
    for (uint8_t j = 0; j < RN_MAX_USERS; j++)
      if (!strcmp(m.react[i], m.react[j]))
        count++;
    if (n + 20 >= RN_TX_MAX)
      break;
    n += clampLen(snprintf(txBuf + n, RN_TX_MAX - n, US "%s" US "%u", m.react[i], count));
  }
  sendAll(n, false);
}

static void handleReaction(uint8_t num, const char* idStr, const char* reactionStr) {
  if (clients[num].chatSuspended) {
    sendErr(num, "suspended", "Chat reactions are suspended by an administrator");
    return;
  }
  char* end = nullptr;
  unsigned long id = strtoul(idStr, &end, 10);
  char reaction[33];
  if (!*idStr || *end || !cleanText(reaction, sizeof(reaction), reactionStr) || strlen(reaction) > 32) {
    sendErr(num, "bad", "Choose one emoji");
    return;
  }
  ChatMsg* m = findChat((uint32_t)id);
  if (!m || m->deleted) {
    sendErr(num, "bad", "Message no longer exists");
    return;
  }
  if (!strcmp(m->react[num], reaction))
    m->react[num][0] = 0;
  else
    snprintf(m->react[num], sizeof(m->react[num]), "%s", reaction);
  broadcastReactions(*m);
}

static const uint32_t RN_EDIT_SECS = 300; // a message can be edited for 5 minutes

static size_t fmtEdit(const ChatMsg& m) {
  return clampLen(snprintf(txBuf, RN_TX_MAX, "e" US "%lu" US "%s", (unsigned long)m.id, m.text));
}

static void handleEdit(uint8_t num, const char* idStr, const char* raw) {
  RnClient& c = clients[num];
  if (c.chatSuspended) {
    sendErr(num, "suspended", "Chat sending is suspended by an administrator");
    return;
  }
  ChatMsg* m = findChat((uint32_t)strtoul(idStr, nullptr, 10));
  if (!m || m->deleted) {
    sendErr(num, "bad", "That message is no longer available");
    return;
  }
  if (!c.joined || m->senderSession != c.session) {
    sendErr(num, "auth", "Only the sender can edit this message");
    return;
  }
  if (upSec() - m->t > RN_EDIT_SECS) {
    sendErr(num, "bad", "Messages can only be edited for 5 minutes");
    return;
  }
  if (utf8CharCount(raw) > RN_MSG_CHARS) {
    sendErr(num, "bad", "Chat messages can be up to 500 characters");
    return;
  }
  static char text[RN_MSG_LEN + 1];
  if (cleanText(text, sizeof(text), raw) == 0)
    return;
  if (!strcmp(text, m->text))
    return;
  uint32_t now = millis();
  if (now - c.lastMsg < RN_MSG_GAP_MS) {
    sendErr(num, "rate", "Slow down a little");
    return;
  }
  c.lastMsg = now;
  snprintf(m->text, sizeof(m->text), "%s", text);
  m->edited = true;
  sendAll(fmtEdit(*m), false);
}

static void handleDeleteChat(uint8_t num, const char* idStr) {
  char* end = nullptr;
  unsigned long id = strtoul(idStr, &end, 10);
  if (!*idStr || *end) {
    sendErr(num, "bad", "Invalid message");
    return;
  }
  ChatMsg* m = findChat((uint32_t)id);
  if (!m) {
    sendErr(num, "bad", "Message no longer exists");
    return;
  }
  if (m->senderSession != clients[num].session) {
    sendErr(num, "auth", "Only the sender can delete this message for everyone");
    return;
  }
  m->deleted = true;
  m->text[0] = 0;
  for (uint8_t i = 0; i < RN_MAX_USERS; i++)
    m->react[i][0] = 0;
  size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "Z" US "%lu", (unsigned long)m->id));
  sendAll(n, false);
}

static bool deleteChatMessage(ChatMsg& m) {
  if (m.deleted)
    return false;
  m.deleted = 2;
  m.text[0] = 0;
  for (uint8_t i = 0; i < RN_MAX_USERS; i++)
    m.react[i][0] = 0;
  size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "Z" US "%lu" US "2", (unsigned long)m.id));
  sendAll(n, false);
  return true;
}

static void notifyAdminsNameReq(const NameReq& r) {
  size_t n = fmtNameReq(r);
  for (uint8_t i = 0; i < RN_MAX_USERS; i++)
    if (clients[i].joined && clients[i].admin)
      sendTo(i, n);
}

static NameReq* findNameReq(uint32_t id) {
  for (uint8_t i = 0; i < nameReqCount; i++)
    if (nameReqs[i].id == id)
      return &nameReqs[i];
  return nullptr;
}

static void handleNameRequest(uint8_t num, const char* rawName, const char* rawReason) {
  char newName[RN_NAME_LEN + 1];
  if (!cleanName(newName, rawName)) {
    sendErr(num, "name", "Use 1-16 letters, numbers, spaces, _ . -");
    return;
  }
  RnClient& c = clients[num];
  if (strcasecmp(c.name, newName) == 0) {
    sendErr(num, "bad", "Choose a different name");
    return;
  }
  for (uint8_t i = 0; i < nameReqCount; i++)
    if (nameReqs[i].pending && nameReqs[i].session == c.session) {
      sendErr(num, "pending", "You already have a pending request");
      return;
    }
  for (uint8_t i = 0; i < RN_MAX_USERS; i++)
    if (i != num && clients[i].joined && strcasecmp(clients[i].name, newName) == 0) {
      sendErr(num, "dup", "That name is already in use");
      return;
    }
  NameReq* r = nullptr;
  for (uint8_t i = 0; i < nameReqCount; i++)
    if (!nameReqs[i].pending) {
      r = &nameReqs[i];
      break;
    }
  if (!r && nameReqCount < RN_MAX_NAME_REQS)
    r = &nameReqs[nameReqCount++];
  if (!r) {
    sendErr(num, "full", "Admin request list is full");
    return;
  }
  memset(r, 0, sizeof(*r));
  r->id = nextNameReqId++;
  r->session = c.session;
  r->pending = true;
  String ip = webSocket.remoteIP(num).toString();
  snprintf(r->ip, sizeof(r->ip), "%s", ip.c_str());
  snprintf(r->oldName, sizeof(r->oldName), "%s", c.name);
  snprintf(r->newName, sizeof(r->newName), "%s", newName);
  cleanText(r->reason, sizeof(r->reason), rawReason);
  notifyAdminsNameReq(*r);
  sendErr(num, "request", "Username change request sent");
}

// Name change requested from the join screen, before the phone has joined.
static void handleJoinScreenNameRequest(uint8_t num, const char* rawName, const char* rawReason) {
  char newName[RN_NAME_LEN + 1], oldName[RN_NAME_LEN + 1] = "";
  if (!cleanName(newName, rawName)) {
    sendErr(num, "name", "Use 1-16 letters, numbers, spaces, _ . -");
    return;
  }
  String ip = webSocket.remoteIP(num).toString();
  if (!boundNameForIp(ip.c_str(), oldName, sizeof(oldName))) {
    sendErr(num, "bad", "This phone has no locked name yet. Just join.");
    return;
  }
  if (strcasecmp(oldName, newName) == 0) {
    sendErr(num, "bad", "Choose a different name");
    return;
  }
  if (isBanned(newName)) {
    sendErr(num, "name", "That name is not allowed");
    return;
  }
  for (uint8_t i = 0; i < RN_MAX_USERS; i++)
    if (clients[i].joined && strcasecmp(clients[i].name, newName) == 0) {
      sendErr(num, "name", "That name is already in use");
      return;
    }
  NameReq* r = nullptr; // a new request replaces the pending one
  for (uint8_t i = 0; i < nameReqCount; i++)
    if (nameReqs[i].pending && ip == nameReqs[i].ip) {
      r = &nameReqs[i];
      break;
    }
  if (!r)
    for (uint8_t i = 0; i < nameReqCount; i++)
      if (!nameReqs[i].pending) {
        r = &nameReqs[i];
        break;
      }
  if (!r && nameReqCount < RN_MAX_NAME_REQS)
    r = &nameReqs[nameReqCount++];
  if (!r) {
    sendErr(num, "full", "Admin request list is full");
    return;
  }
  uint32_t id = r->pending ? r->id : nextNameReqId++;
  memset(r, 0, sizeof(*r));
  r->id = id;
  r->pending = true;
  snprintf(r->ip, sizeof(r->ip), "%s", ip.c_str());
  snprintf(r->oldName, sizeof(r->oldName), "%s", oldName);
  snprintf(r->newName, sizeof(r->newName), "%s", newName);
  cleanText(r->reason, sizeof(r->reason), rawReason);
  notifyAdminsNameReq(*r);
  sendErr(num, "request", "Username change request sent");
}

static void handleNameDecision(uint8_t num, bool approve, const char* idStr) {
  char* end = nullptr;
  unsigned long id = strtoul(idStr, &end, 10);
  NameReq* r = (!*idStr || *end) ? nullptr : findNameReq((uint32_t)id);
  if (!r || !r->pending) {
    sendErr(num, "bad", "Request is no longer pending");
    return;
  }
  int owner = -1;
  for (uint8_t i = 0; i < RN_MAX_USERS; i++)
    if (clients[i].joined &&
        (r->session ? clients[i].session == r->session : webSocket.remoteIP(i).toString() == r->ip)) {
      owner = i;
      break;
    }
  if (approve) {
    if (owner < 0 && r->session) {
      sendErr(num, "bad", "Requester is no longer connected");
      return;
    }
    if (owner == num) {
      sendErr(num, "auth", "Another admin must approve this request");
      return;
    }
    for (uint8_t i = 0; i < RN_MAX_USERS; i++)
      if (i != owner && clients[i].joined && strcasecmp(clients[i].name, r->newName) == 0) {
        sendErr(num, "dup", "That name is already in use");
        return;
      }
    String ip = owner >= 0 ? webSocket.remoteIP((uint8_t)owner).toString() : String(r->ip);
    if (ip != r->ip || !storeDeviceName(ip.c_str(), r->newName)) {
      sendErr(num, "locked", "Could not update the phone name lock");
      return;
    }
    char oldName[RN_NAME_LEN + 1];
    snprintf(oldName, sizeof(oldName), "%s", owner >= 0 ? clients[owner].name : r->oldName);
    bool wasSuspended = isSuspended(oldName);
    if (wasSuspended) {
      setSuspended(oldName, false);
      setSuspended(r->newName, true);
    }
    if (owner >= 0)
      snprintf(clients[owner].name, sizeof(clients[owner].name), "%s", r->newName);
    for (uint8_t i = 0; i < reportCount; i++)
      if (strcasecmp(reportList[i].target, oldName) == 0)
        snprintf(reportList[i].target, sizeof(reportList[i].target), "%s", r->newName);
    for (uint8_t i = 0; i < chatCount; i++)
      if (owner >= 0 ? chatLog[i].senderSession == clients[owner].session : !strcasecmp(chatLog[i].name, oldName))
        snprintf(chatLog[i].name, sizeof(chatLog[i].name), "%s", r->newName);
    size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "J" US "%s" US "%s", oldName, r->newName));
    sendAll(n, false);
    if (wasSuspended)
      notifyAdminsModeration('S', r->newName);
    for (uint8_t i = 0; i < reportCount; i++)
      if (strcasecmp(reportList[i].target, r->newName) == 0) {
        notifyAdminsModeration('R', r->newName);
        break;
      }
    r->pending = false;
    r->status = 1;
    pushAdminInfo();
    char line[96];
    snprintf(line, sizeof(line), "%s is now known as %s", oldName, r->newName);
    postSystem(line);
  } else {
    r->pending = false;
    r->status = 2;
    if (owner >= 0)
      sendErr((uint8_t)owner, "namerejected", "Username change request declined");
  }
  notifyAdminsNameReq(*r);
}

// Clear reports an admin has handled. chatId 0 clears all reports about the person.
static void clearReports(const char* target, uint32_t chatId) {
  uint8_t kept = 0;
  for (uint8_t i = 0; i < reportCount; i++) {
    bool hit = chatId ? reportList[i].chatId == chatId : !strcasecmp(reportList[i].target, target);
    if (!hit)
      reportList[kept++] = reportList[i];
  }
  reportCount = kept;
  notifyAdminsModeration('H', target);
  for (uint8_t i = 0; i < reportCount; i++) { // keep reports about their other messages
    if (strcasecmp(reportList[i].target, target))
      continue;
    for (uint8_t j = 0; j < RN_MAX_USERS; j++)
      if (clients[j].joined && clients[j].admin)
        sendTo(j, fmtReport(reportList[i]));
    notifyAdminsModeration('R', target);
  }
}

static void handleAdminChatAction(uint8_t num, const char* action, const char* value) {
  if (!clients[num].admin) {
    sendErr(num, "auth", "Admin only");
    return;
  }
  if (action[1]) {
    sendErr(num, "bad", "Invalid admin action");
    return;
  }
  if (action[0] == 'D') {
    char* end = nullptr;
    unsigned long id = strtoul(value, &end, 10);
    ChatMsg* m = (!*value || *end) ? nullptr : findChat((uint32_t)id);
    char who[RN_NAME_LEN + 1] = "";
    for (uint8_t i = 0; i < reportCount; i++)
      if (id && reportList[i].chatId == id)
        snprintf(who, sizeof(who), "%s", reportList[i].target);
    if (!m || !deleteChatMessage(*m))
      sendErr(num, "bad", "Message no longer exists");
    else
      postSystem("An admin deleted a message");
    if (who[0])
      clearReports(who, (uint32_t)id);
    return;
  }
  if (action[0] == 'A' || action[0] == 'R') {
    handleNameDecision(num, action[0] == 'A', value);
    return;
  }
  char target[RN_NAME_LEN + 1];
  if (!cleanName(target, value)) {
    sendErr(num, "bad", "Invalid person name");
    return;
  }
  if (action[0] == 'S' || action[0] == 'U' || action[0] == 'C') { // U restores, C also clears the reports
    bool suspend = action[0] == 'S';
    bool wasBlocked = isSuspended(target) || isBanned(target);
    if (!setSuspended(target, suspend)) {
      sendErr(num, "bad", "Suspension list is full");
      return;
    }
    if (!suspend)
      removeBan(target);
    if (action[0] == 'C') {
      uint8_t kept = 0;
      for (uint8_t i = 0; i < reportCount; i++)
        if (strcasecmp(reportList[i].target, target) != 0)
          reportList[kept++] = reportList[i];
      reportCount = kept;
    }
    notifyAdminsModeration(action[0], target);
    if (action[0] != 'C')
      clearReports(target, 0);
    if (!suspend && !wasBlocked)
      return; // nothing was blocked, so nothing to announce
    char line[96];
    snprintf(line, sizeof(line), "An admin %s chat for %s", suspend ? "suspended" : "restored", target);
    postSystem(line);
    for (uint8_t i = 0; i < RN_MAX_USERS; i++)
      if (clients[i].joined && strcasecmp(clients[i].name, target) == 0) {
        clients[i].chatSuspended = suspend;
        sendErr(i, suspend ? "suspended" : "restored",
                suspend ? "Chat sending was suspended by an administrator"
                        : "Chat sending was restored by an administrator");
      }
    return;
  }
  if (action[0] == 'T') {
    if (!saveBan(target)) {
      sendErr(num, "bad", "Ban list is full");
      return;
    }
    notifyAdminsModeration('T', target);
    clearReports(target, 0);
    setSuspended(target, false);
    char line[96];
    snprintf(line, sizeof(line), "An admin removed %s from chat", target);
    postSystem(line);
    for (uint8_t i = 0; i < RN_MAX_USERS; i++)
      if (clients[i].joined && strcasecmp(clients[i].name, target) == 0) {
        sendErr(i, "terminated", "This name has been banned by an administrator");
        webSocket.disconnect(i);
      }
    return;
  }
  sendErr(num, "bad", "Unknown admin action");
}

static void handleReport(uint8_t num, const char* kind, const char* value, const char* rawReason) {
  RnClient& c = clients[num];
  if (kind[1]) {
    sendErr(num, "bad", "Invalid report type");
    return;
  }
  uint32_t now = millis();
  if (c.lastReport && now - c.lastReport < 3000) {
    sendErr(num, "rate", "Please wait before sending another report");
    return;
  }
  char target[RN_NAME_LEN + 1] = "";
  uint32_t chatId = 0;
  if (kind[0] == 'M') {
    char* end = nullptr;
    unsigned long id = strtoul(value, &end, 10);
    if (!*value || *end) {
      sendErr(num, "bad", "Invalid message report");
      return;
    }
    ChatMsg* m = findChat((uint32_t)id);
    if (!m) {
      sendErr(num, "bad", "Message no longer exists");
      return;
    }
    snprintf(target, sizeof(target), "%s", m->name);
    chatId = m->id;
  } else if (kind[0] == 'P') {
    if (!cleanName(target, value)) {
      sendErr(num, "bad", "Invalid person name");
      return;
    }
  } else {
    sendErr(num, "bad", "Invalid report type");
    return;
  }
  char reason[101];
  if (!cleanText(reason, sizeof(reason), rawReason)) {
    sendErr(num, "bad", "Add a short reason for the report");
    return;
  }
  c.lastReport = now;
  if (reportCount >= RN_MAX_REPORTS) {
    memmove(&reportList[0], &reportList[1], sizeof(Report) * (RN_MAX_REPORTS - 1));
    reportCount = RN_MAX_REPORTS - 1;
  }
  Report& r = reportList[reportCount++];
  memset(&r, 0, sizeof(r));
  r.id = nextReportId++;
  r.t = upSec();
  r.chatId = chatId;
  snprintf(r.reporter, sizeof(r.reporter), "%s", c.name);
  snprintf(r.target, sizeof(r.target), "%s", target);
  snprintf(r.reason, sizeof(r.reason), "%s", reason);
  size_t n = fmtReport(r);
  for (uint8_t i = 0; i < RN_MAX_USERS; i++)
    if (clients[i].joined && clients[i].admin)
      sendTo(i, n);
  notifyAdminsModeration('R', target);
  sendErr(num, "ok", "Report sent to an administrator");
}

static bool sameOwner(uint8_t num, const char* ownerId, const char* ownerIp) {
  return ownerId[0] ? !strcmp(clients[num].deviceId, ownerId)
                    : (ownerIp[0] && webSocket.remoteIP(num).toString() == ownerIp);
}

static bool isRecent(uint32_t t) {
  return upSec() >= t && upSec() - t < RN_DUP_SECS;
}

static void handleIssue(uint8_t num, const char* catStr, const char* urgencyStr, const char* detailRaw,
                        const char* areaRaw, const char* streetRaw, const char* landmarkRaw, const char* contactRaw,
                        const char* epochRaw, const char* updateRaw) {
  RnClient& client = clients[num];
  uint32_t now = millis();
  if (client.lastIssue && now - client.lastIssue < RN_ISSUE_GAP_MS) {
    sendErr(num, "rate", "Wait a moment before sending another issue");
    return;
  }
  char* e1 = nullptr;
  char* e2 = nullptr;
  long cat = strtol(catStr, &e1, 10), urgency = strtol(urgencyStr, &e2, 10);
  if (!*catStr || *e1 || cat < 0 || cat >= 6 || !*urgencyStr || *e2 || urgency < 0 || urgency > 2) {
    sendErr(num, "bad", "Invalid issue details");
    return;
  }
  char details[161], area[23], street[29], landmark[29], contact[17];
  if (!cleanText(details, sizeof(details), detailRaw) || !cleanText(landmark, sizeof(landmark), landmarkRaw)) {
    sendErr(num, "bad", "Add issue details and a nearby landmark");
    return;
  }
  cleanText(area, sizeof(area), areaRaw);
  cleanText(street, sizeof(street), streetRaw);
  cleanText(contact, sizeof(contact), contactRaw);
  if (contact[0]) {
    uint8_t digits = 0;
    for (const char* p = contact; *p; p++) {
      if (*p >= '0' && *p <= '9')
        digits++;
      else {
        sendErr(num, "bad", "Use 10 digits for the contact phone number");
        return;
      }
    }
    if (digits != 10) {
      sendErr(num, "bad", "Use 10 digits for the contact phone number");
      return;
    }
  }
  int dup = -1;
  for (uint8_t i = 0; i < issueCount; i++)
    if (issueLog[i].status != 2 && issueLog[i].category == cat && isRecent(issueLog[i].t) &&
        !strcasecmp(issueLog[i].landmark, landmark) && sameOwner(num, issueLog[i].ownerId, issueLog[i].ownerIp))
      dup = i;
  if (dup >= 0 && strcmp(updateRaw, "U")) {
    sendErr(num, "duplicate", "You already sent this. Update it?");
    return;
  }
  if (dup < 0 && issueCount >= RN_MAX_ISSUES) {
    sendErr(num, "queuefull", "Issue queue is full. Admin must export and archive a resolved issue first.");
    return;
  }
  Issue& r = issueLog[dup >= 0 ? dup : issueCount++];
  uint32_t keepId = dup >= 0 ? r.id : nextIssueId++;
  uint8_t keepStatus = dup >= 0 ? r.status : 0;
  memset(&r, 0, sizeof(r));
  r.id = keepId;
  r.status = keepStatus;
  r.t = upSec();
  r.session = client.session;
  client.lastIssue = now;
  r.category = (uint8_t)cat;
  r.urgency = (uint8_t)urgency;
  snprintf(r.name, sizeof(r.name), "%s", client.name);
  snprintf(r.details, sizeof(r.details), "%s", details);
  snprintf(r.area, sizeof(r.area), "%s", area);
  snprintf(r.street, sizeof(r.street), "%s", street);
  snprintf(r.landmark, sizeof(r.landmark), "%s", landmark);
  snprintf(r.contact, sizeof(r.contact), "%s", contact);
  snprintf(r.ownerId, sizeof(r.ownerId), "%s", client.deviceId);
  snprintf(r.ownerIp, sizeof(r.ownerIp), "%s", webSocket.remoteIP(num).toString().c_str());
  bool stored = savePersistentQueues(parseClientEpoch(epochRaw));
  size_t n = fmtIssue(r);
  for (uint8_t i = 0; i < RN_MAX_USERS; i++)
    if (clients[i].joined && (clients[i].admin || clients[i].session == r.session))
      sendTo(i, n);
  sendQueueStatusNotice(num, 'I', r.id, r.status);
  if (!stored)
    sendErr(num, "storage", "Issue is live, but hub could not save it for restart recovery");
  if (issueCount == RN_MAX_ISSUES)
    for (uint8_t i = 0; i < RN_MAX_USERS; i++)
      if (clients[i].joined && clients[i].admin)
        sendQueueFullNotice(i, 'I');
}

static void saveLogsIfChanged();

// Admin: remove all names. opts can also clear B bans, S suspensions, C chat,
// H help, I issues, R reports and N announcements.
static void handleRemoveNames(const char* opts) {
  auto wants = [opts](char k) {
    return strchr(opts, k) != nullptr;
  };
  memset(nameReqs, 0, sizeof(nameReqs));
  nameReqCount = 0;
  if (wants('C')) {
    memset(chatLog, 0, sizeof(chatLog));
    chatCount = 0;
  }
  if (wants('H')) {
    memset(sosList, 0, sizeof(sosList));
    memset(relList, 0, sizeof(relList));
    memset(claims, 0, sizeof(claims));
    sosCount = relCount = claimCount = 0;
  }
  if (wants('I')) {
    memset(issueLog, 0, sizeof(issueLog));
    issueCount = 0;
  }
  if (wants('R')) {
    memset(reportList, 0, sizeof(reportList));
    reportCount = 0;
  }
  if (wants('N')) {
    memset(noteList, 0, sizeof(noteList));
    noteCount = 0;
  }

  // Name locks cannot be listed, so clear everything and restore what we keep.
  String bans[RN_MAX_BANS], suspended[RN_MAX_SUSPENSIONS];
  if (!wants('B'))
    for (uint8_t i = 0; i < RN_MAX_BANS; i++)
      bans[i] = settings.getString((String("ban") + String(i)).c_str(), "");
  if (!wants('S'))
    for (uint8_t i = 0; i < RN_MAX_SUSPENSIONS; i++)
      suspended[i] = settings.getString((String("sus") + String(i)).c_str(), "");
  bool stored = settings.clear();
  for (uint8_t i = 0; i < RN_MAX_BANS; i++)
    if (bans[i].length())
      stored = settings.putString((String("ban") + String(i)).c_str(), bans[i]) > 0 && stored;
  for (uint8_t i = 0; i < RN_MAX_SUSPENSIONS; i++)
    if (suspended[i].length())
      stored = settings.putString((String("sus") + String(i)).c_str(), suspended[i]) > 0 && stored;
  nameEpoch = esp_random() | 1UL;
  stored = settings.putUInt("epoch", nameEpoch) > 0 && stored;
  if (wants('H') || wants('I')) { // overwrite both slots
    uint32_t savedAt = queueSavedAtEpoch;
    bool first = savePersistentQueues(savedAt), second = savePersistentQueues(savedAt);
    stored = first && second && stored;
  }
  saveLogsIfChanged();
  callForget(wants('K'));

  for (uint8_t i = 0; i < RN_MAX_USERS; i++) { // send every phone back to the join screen
    if (!clients[i].connected)
      continue;
    sendTo(i, fmtNameReset());
    if (!stored)
      sendErr(i, "storage", "Names cleared now, but flash could not be updated");
    resetClient(i);
    clients[i].connected = true;
    clients[i].connectedAt = millis();
  }
  Serial.printf("[admin] names removed, options: %s\n", opts);
}

// Admin: erase saved data. Q requests and reports, C chat, N announcements, K calls.
static void handleErase(uint8_t num, const char* what, const char* opts) {
  if (!clients[num].admin) {
    sendErr(num, "auth", "Admin only");
    return;
  }
  char kind = what[0];
  bool stored = true;
  if (kind == 'P') {
    handleRemoveNames(opts);
    return;
  }
  if (kind == 'K') {
    callClearHistory();
    postSystem("An admin cleared call history");
    saveLogsIfChanged();
    sendErr(num, "erased", "Data permanently deleted");
    return;
  }
  if (kind == 'Q') {
    memset(sosList, 0, sizeof(sosList));
    memset(relList, 0, sizeof(relList));
    memset(issueLog, 0, sizeof(issueLog));
    sosCount = relCount = issueCount = 0;
    memset(claims, 0, sizeof(claims));
    claimCount = 0;
    bool first = savePersistentQueues(0), second = savePersistentQueues(0); // overwrite both slots
    stored = first && second;
  } else if (kind == 'C') {
    memset(chatLog, 0, sizeof(chatLog));
    chatCount = 0;
  } else if (kind == 'N') {
    memset(noteList, 0, sizeof(noteList));
    noteCount = 0;
  } else {
    sendErr(num, "bad", "Unknown data type");
    return;
  }
  sendAll(clampLen(snprintf(txBuf, RN_TX_MAX, "!" US "%c", kind)), false);
  postSystem(kind == 'Q'   ? "An admin cleared all saved requests"
             : kind == 'C' ? "An admin cleared the chat"
                           : "An admin cleared all announcements");
  saveLogsIfChanged();
  if (stored)
    sendErr(num, "erased", "Data permanently deleted");
  else
    sendErr(num, "storage", "Cleared now, but flash could not be updated");
}

static void handleRequest(uint8_t num, bool isSos, const char* catStr, const char* descRaw, const char* epochRaw,
                          const char* updateRaw) {
  RnClient& c = clients[num];
  uint8_t count = isSos ? sosCount : relCount;
  char* end = nullptr;
  long cat = strtol(catStr, &end, 10);
  long maxCat = isSos ? 5 : 6;
  if (*catStr == 0 || *end != 0 || cat < 0 || cat >= maxCat) {
    sendErr(num, "bad", "Invalid category");
    return;
  }
  Req* list = isSos ? sosList : relList;
  Req* dup = nullptr;
  for (uint8_t i = 0; i < count; i++)
    if (list[i].status != 2 && list[i].cat == cat && isRecent(list[i].t) &&
        sameOwner(num, list[i].ownerId, list[i].ownerIp))
      dup = &list[i];
  if (dup && strcmp(updateRaw, "U")) {
    sendErr(num, "duplicate", "You already sent this. Update it?");
    return;
  }
  if (!dup && count >= RN_MAX_REQ) {
    sendErr(num, "queuefull", "Help queue is full. Admin must export and archive a resolved request first.");
    return;
  }
  uint32_t now = millis();
  if (now - c.lastReq < RN_REQ_GAP_MS) {
    sendErr(num, "rate", "Please wait a few seconds between requests");
    return;
  }
  c.lastReq = now;
  char desc[RN_DESC_LEN + 1];
  cleanText(desc, sizeof(desc), descRaw);
  Req* r = dup ? dup : isSos ? reqPush(sosList, sosCount) : reqPush(relList, relCount);
  if (!r) {
    sendErr(num, "queuefull", "Help queue is full. Admin must export and archive a resolved request first.");
    return;
  }
  if (!dup)
    r->id = isSos ? nextSosId++ : nextRelId++;
  r->t = upSec();
  r->cat = (uint8_t)cat;
  if (!dup)
    r->status = 0;
  snprintf(r->name, sizeof(r->name), "%s", c.name);
  snprintf(r->ownerId, sizeof(r->ownerId), "%s", c.deviceId);
  snprintf(r->ownerIp, sizeof(r->ownerIp), "%s", webSocket.remoteIP(num).toString().c_str());
  snprintf(r->desc, sizeof(r->desc), "%s", desc);
  bool stored = savePersistentQueues(parseClientEpoch(epochRaw));
  broadcastReq(isSos ? 'S' : 'R', *r);
  sendQueueStatusNotice(num, isSos ? 'S' : 'R', r->id, r->status);
  if (isSos && sosCount == RN_MAX_REQ)
    for (uint8_t i = 0; i < RN_MAX_USERS; i++)
      if (clients[i].joined && clients[i].admin)
        sendQueueFullNotice(i, 'S');
  if (!isSos && relCount == RN_MAX_REQ)
    for (uint8_t i = 0; i < RN_MAX_USERS; i++)
      if (clients[i].joined && clients[i].admin)
        sendQueueFullNotice(i, 'R');
  if (!stored)
    sendErr(num, "storage", "Request is live, but hub could not save it for restart recovery");
  Serial.printf("[%s] #%lu from '%s' cat=%ld\n", isSos ? "sos" : "relief", (unsigned long)r->id, c.name, cat);
}

// Help request raised by a Keeper from the call page.
const char* hubHelpRequest(const char* name, const char* device, const char* ip, const char* text,
                           const char* epochRaw) {
  if (CHAT_AND_CALL_ONLY)
    return "Help Requests are turned off";
  char desc[RN_DESC_LEN + 1];
  cleanText(desc, sizeof(desc), text);
  if (!desc[0])
    return "Nothing to send";
  Req* r = reqPush(sosList, sosCount);
  if (!r)
    return "Help queue is full. Ask an admin to archive resolved requests.";
  r->id = nextSosId++;
  r->t = upSec();
  r->cat = 4;
  r->status = 0;
  snprintf(r->name, sizeof(r->name), "%s", name);
  snprintf(r->ownerId, sizeof(r->ownerId), "%s", device);
  snprintf(r->ownerIp, sizeof(r->ownerIp), "%s", ip);
  snprintf(r->desc, sizeof(r->desc), "%s", desc);
  savePersistentQueues(parseClientEpoch(epochRaw));
  broadcastReq('S', *r);
  if (sosCount == RN_MAX_REQ)
    for (uint8_t i = 0; i < RN_MAX_USERS; i++)
      if (clients[i].joined && clients[i].admin)
        sendQueueFullNotice(i, 'S');
  return "";
}

// Give a joined phone a sign-in token for the call page.
static void handleCallTicket(uint8_t num) {
  char token[33];
  callTicket(clients[num].name, clients[num].admin, clients[num].deviceId, token);
  sendTo(num, clampLen(snprintf(txBuf, RN_TX_MAX, "k" US "%s", token)));
}

static void handleAdminLogin(uint8_t num, const char* pin) {
  uint32_t now = millis();
  if ((int32_t)(pinLockUntil - now) > 0) {
    sendErr(num, "lock", "Too many wrong PINs. Try again later.");
    return;
  }
  if (pinMatches(pin)) {
    pinFails = 0;
    clients[num].admin = true;
    size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "Y" US "1"));
    sendTo(num, n);
    sendAllReqsTo(num); // admins now receive the phone numbers
    n = fmtStats();
    sendTo(num, n);
    n = fmtUsers();
    sendTo(num, n);
    for (uint8_t i = 0; i < reportCount; i++)
      sendTo(num, fmtReport(reportList[i]));
    for (uint8_t i = 0; i < nameReqCount; i++)
      if (nameReqs[i].pending)
        sendTo(num, fmtNameReq(nameReqs[i]));
    sendModerationHistory(num);
    sendIssueHistory(num);
    if (sosCount >= RN_MAX_REQ)
      sendQueueFullNotice(num, 'S');
    if (relCount >= RN_MAX_REQ)
      sendQueueFullNotice(num, 'R');
    if (issueCount >= RN_MAX_ISSUES)
      sendQueueFullNotice(num, 'I');
    Serial.printf("[admin] #%u unlocked\n", (unsigned)num);
  } else {
    static uint8_t lockRounds = 0; // lockout time doubles, up to 16 minutes
    if (++pinFails >= RN_PIN_MAX_FAILS) {
      pinFails = 0;
      pinLockUntil = now + (RN_PIN_LOCK_MS << lockRounds);
      if (lockRounds < 4)
        lockRounds++;
    }
    sendErr(num, "auth", "Wrong PIN");
  }
}

static void handleAdminLogout(uint8_t num) {
  clients[num].admin = false;
  size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "Y" US "0"));
  sendTo(num, n);
}

static void handleNote(uint8_t num, const char* raw) {
  RnClient& c = clients[num];
  if (!c.admin) {
    sendErr(num, "auth", "Admin only");
    return;
  }
  char text[RN_NOTE_LEN + 1];
  if (cleanText(text, sizeof(text), raw) == 0)
    return;
  uint32_t now = millis();
  if (now - c.lastNote < RN_NOTE_GAP_MS) {
    sendErr(num, "rate", "Slow down");
    return;
  }
  c.lastNote = now;
  Note* nt = notePush();
  nt->id = nextNoteId++;
  nt->t = upSec();
  snprintf(nt->text, sizeof(nt->text), "%s", text);
  size_t n = fmtNote(*nt);
  sendAll(n, false);
  bool general = !strncmp(text, "[G] ", 4);
  char line[RN_NOTE_LEN + 32];
  snprintf(line, sizeof(line), "%s: %s", general ? "Announcement" : "EMERGENCY", general ? text + 4 : text);
  postSystem(line);
  sendErr(num, "sent", "Announcement sent");
}

static void handleStatus(uint8_t num, const char* type, const char* idStr, const char* stStr, const char* epochRaw,
                         const char* noteRaw) {
  if (!clients[num].admin) {
    sendErr(num, "auth", "Admin only");
    return;
  }
  if ((type[0] != 'S' && type[0] != 'R' && type[0] != 'I') || type[1] != 0) {
    sendErr(num, "bad", "Bad request type");
    return;
  }
  char* e1 = nullptr;
  char* e2 = nullptr;
  unsigned long id = strtoul(idStr, &e1, 10);
  long st = strtol(stStr, &e2, 10);
  if (*idStr == 0 || *e1 != 0 || *stStr == 0 || *e2 != 0 || st < 0 || st > 3) {
    sendErr(num, "bad", "Bad status change");
    return;
  }
  if (type[0] == 'I') {
    for (uint8_t i = 0; i < issueCount; i++)
      if (issueLog[i].id == (uint32_t)id) {
        if (st == 3) {
          Issue archived = issueLog[i];
          if (archived.status != 2) {
            sendErr(num, "bad", "Only resolved issues can be archived");
            return;
          }
          removeIssueAt(i);
          bool stored = savePersistentQueues(parseClientEpoch(epochRaw));
          postSystem("An admin archived a resolved issue report");
          size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "X" US "I" US "%lu", (unsigned long)id));
          for (uint8_t j = 0; j < RN_MAX_USERS; j++) {
            bool owns = archived.ownerId[0]
                            ? !strcmp(clients[j].deviceId, archived.ownerId)
                            : (archived.ownerIp[0] && webSocket.remoteIP(j).toString() == archived.ownerIp);
            if (clients[j].joined && (clients[j].admin || owns))
              sendTo(j, n);
          }
          for (uint8_t j = 0; j < RN_MAX_USERS; j++) {
            bool owns = archived.ownerId[0]
                            ? !strcmp(clients[j].deviceId, archived.ownerId)
                            : (archived.ownerIp[0] && webSocket.remoteIP(j).toString() == archived.ownerIp);
            if (clients[j].joined && owns)
              sendErr(j, "status", "Your resolved issue was archived by an admin");
          }
          if (!stored)
            sendErr(num, "storage", "Issue archived live, but hub could not save it for restart recovery");
          return;
        }
        Issue& r = issueLog[i];
        uint8_t oldStatus = r.status;
        r.status = (uint8_t)st;
        if (st == 2)
          cleanText(r.resolutionNote, sizeof(r.resolutionNote), noteRaw);
        else
          r.resolutionNote[0] = 0;
        bool stored = savePersistentQueues(parseClientEpoch(epochRaw));
        size_t n = fmtIssue(r);
        for (uint8_t j = 0; j < RN_MAX_USERS; j++) {
          bool owns = r.ownerId[0] ? !strcmp(clients[j].deviceId, r.ownerId)
                                   : (r.ownerIp[0] && webSocket.remoteIP(j).toString() == r.ownerIp);
          if (clients[j].joined && (clients[j].admin || owns)) {
            sendTo(j, n);
            if (owns && oldStatus != r.status)
              sendQueueStatusNotice(j, 'I', r.id, r.status);
          }
        }
        if (oldStatus != r.status)
          postSystem(st == 2   ? "An admin resolved an issue report"
                     : st == 1 ? "An admin is working on an issue report"
                               : "An admin reopened an issue report");
        if (!stored)
          sendErr(num, "storage", "Status changed live, but hub could not save it for restart recovery");
        return;
      }
    sendErr(num, "bad", "Issue no longer exists");
    return;
  }
  bool isSos = (type[0] == 'S');
  Req* arr = isSos ? sosList : relList;
  uint8_t cnt = isSos ? sosCount : relCount;
  for (uint8_t i = 0; i < cnt; i++) {
    if (arr[i].id == (uint32_t)id) {
      if (st == 3) {
        Req archived = arr[i];
        if (archived.status != 2) {
          sendErr(num, "bad", "Only resolved requests can be archived");
          return;
        }
        if (isSos)
          removeRequestAt(sosList, sosCount, i);
        else
          removeRequestAt(relList, relCount, i);
        bool stored = savePersistentQueues(parseClientEpoch(epochRaw));
        {
          char line[96];
          snprintf(line, sizeof(line), "An admin archived %s's resolved %s", archived.name,
                   isSos ? "help request" : "help offer");
          postSystem(line);
        }
        size_t n = clampLen(snprintf(txBuf, RN_TX_MAX, "X" US "%c" US "%lu", type[0], (unsigned long)id));
        sendAll(n, false);
        for (uint8_t j = 0; j < RN_MAX_USERS; j++)
          if (clients[j].joined &&
              ((archived.ownerId[0] && !strcmp(clients[j].deviceId, archived.ownerId)) ||
               (!archived.ownerId[0] && archived.ownerIp[0] && webSocket.remoteIP(j).toString() == archived.ownerIp)))
            sendErr(j, "status", "Your resolved Help request was archived by an admin");
        if (!stored)
          sendErr(num, "storage", "Request archived live, but hub could not save it for restart recovery");
        return;
      }
      uint8_t oldStatus = arr[i].status;
      arr[i].status = (uint8_t)st;
      bool stored = savePersistentQueues(parseClientEpoch(epochRaw));
      broadcastReq(type[0], arr[i]);
      if (oldStatus != arr[i].status) {
        char line[96];
        snprintf(line, sizeof(line), "An admin marked %s's %s as %s", arr[i].name,
                 isSos ? "help request" : "help offer",
                 st == 2   ? "Resolved"
                 : st == 1 ? "In progress"
                           : "Open");
        postSystem(line);
      }
      if (oldStatus != arr[i].status)
        for (uint8_t j = 0; j < RN_MAX_USERS; j++)
          if (clients[j].joined &&
              ((arr[i].ownerId[0] && !strcmp(clients[j].deviceId, arr[i].ownerId)) ||
               (!arr[i].ownerId[0] && arr[i].ownerIp[0] && webSocket.remoteIP(j).toString() == arr[i].ownerIp)))
            sendQueueStatusNotice(j, type[0], arr[i].id, arr[i].status);
      if (!stored)
        sendErr(num, "storage", "Status changed live, but hub could not save it for restart recovery");
      return;
    }
  }
  sendErr(num, "bad", "Request no longer exists");
}

// ---- WebSocket messages ----
static void handleFrame(uint8_t num, uint8_t* payload, size_t length) {
  RnClient& c = clients[num];
  uint32_t now = millis();
  if (now - c.winStart > 5000) {
    c.winStart = now;
    c.frames = 0;
  }
  if (++c.frames > 40) {
    Serial.printf("[ws] #%u flooding - disconnect\n", (unsigned)num);
    webSocket.disconnect(num);
    return;
  }
  if (length == 0 || length > RN_RX_MAX) {
    sendErr(num, "bad", "Frame too large");
    return;
  }
  memcpy(rxBuf, payload, length);
  rxBuf[length] = 0;

  const char* f[10] = {"", "", "", "", "", "", "", "", "", ""};
  uint8_t nf = 0;
  f[nf++] = rxBuf;
  for (char* p = rxBuf; *p && nf < 10; ++p) {
    if (*p == USC) {
      *p = 0;
      f[nf++] = p + 1;
    }
  }
  if (f[0][0] == 0 || f[0][1] != 0) {
    sendErr(num, "bad", "Malformed message");
    return;
  }
  char cmd = f[0][0];
  if (!c.joined && cmd != 'J' && cmd != 'P' && cmd != 'L') {
    sendErr(num, "bad", "Join first");
    return;
  }

  if (CHAT_AND_CALL_ONLY &&
      (strchr("ISRWNKTL", cmd) || (cmd == 'V' && f[1][0] != 'C' && f[1][0] != 'P' && f[1][0] != 'K'))) {
    sendErr(num, "off", "This feature is turned off. Only chat and calling work right now.");
    return;
  }

  switch (cmd) {
    case 'J':
      handleJoin(num, f[1], f[2], f[3]);
      break;
    case 'M':
      handleChat(num, f[1], f[2]);
      break;
    case 'I':
      handleIssue(num, f[1], f[2], f[3], f[4], f[5], f[6], f[7], f[8], f[9]);
      break;
    case 'L':
      if (c.joined)
        handleNameRequest(num, f[1], f[2]);
      else
        handleJoinScreenNameRequest(num, f[1], f[2]);
      break;
    case 'Q':
      handleReaction(num, f[1], f[2]);
      break;
    case 'X':
      handleDeleteChat(num, f[1]);
      break;
    case 'H':
      handleEdit(num, f[1], f[2]);
      break;
    case 'T':
      handleReport(num, f[1], f[2], f[3]);
      break;
    case 'F':
      handleAdminChatAction(num, f[1], f[2]);
      break;
    case 'S':
      handleRequest(num, true, f[1], f[2], f[3], f[4]);
      break;
    case 'R':
      handleRequest(num, false, f[1], f[2], f[3], f[4]);
      break;
    case 'A':
      handleAdminLogin(num, f[1]);
      break;
    case 'B':
      handleAdminLogout(num);
      break;
    case 'G':
      handleCallTicket(num);
      break;
    case 'V':
      handleErase(num, f[1], f[2]);
      break;
    case 'W':
      handleClaim(num, f[1], f[2]);
      break;
    case 'N':
      handleNote(num, f[1]);
      break;
    case 'K':
      handleStatus(num, f[1], f[2], f[3], f[4], f[5]);
      break;
    case 'P':
      webSocket.sendTXT(num, "p", 1);
      break;
    default:
      sendErr(num, "bad", "Unknown command");
      break;
  }
}

static void onWsEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  if (num >= RN_MAX_USERS)
    return;
  switch (type) {
    case WStype_CONNECTED:
      resetClient(num);
      clients[num].connected = true;
      clients[num].connectedAt = millis();
      sendTo(num, fmtNameReset());
      Serial.printf("[ws] #%u connected\n", (unsigned)num);
      break;
    case WStype_DISCONNECTED:
      handleLeave(num);
      break;
    case WStype_TEXT:
      handleFrame(num, payload, length);
      break;
    default: 
      break;
  }
}

static void setupWs() {
  for (uint8_t i = 0; i < RN_MAX_USERS; i++)
    resetClient(i);
  webSocket.begin();
  webSocket.onEvent(onWsEvent);
  webSocket.enableHeartbeat(15000, 3000, 2); // notice phones that left the Wi-Fi
  Serial.printf("[ws] listening on port %u (max %u clients)\n", (unsigned)WS_PORT, (unsigned)RN_MAX_USERS);
}

// ---- Housekeeping and status ----
static void housekeeping() {
  uint32_t now = millis();
  for (uint8_t i = 0; i < RN_MAX_USERS; i++) {
    if (clients[i].connected && !clients[i].joined && now - clients[i].connectedAt > RN_JOIN_TIMEOUT) {
      clients[i].connected = false;
      webSocket.disconnect(i); // free unused slots
    }
  }
  if (now - lastStats >= RN_STATS_MS) {
    lastStats = now;
    if (onlineCount() > 0) {
      size_t n = fmtStats();
      sendAll(n, true);
    }
  }
  if (now - lastLog >= RN_LOG_MS) {
    lastLog = now;
    Serial.printf("[sys] up=%lus stations=%u users=%u heap=%lu min=%lu chat=%u sos=%u relief=%u\n",
                  (unsigned long)(millis() / 1000UL), (unsigned)WiFi.softAPgetStationNum(), (unsigned)onlineCount(),
                  (unsigned long)ESP.getFreeHeap(), (unsigned long)ESP.getMinFreeHeap(), (unsigned)chatCount,
                  (unsigned)sosCount, (unsigned)relCount);
  }
}

// ---- Setup and loop ----
// Chat, announcements, claims and reports are saved in flash.
struct LogHeader {
  uint32_t magic, itemSize, count;
};

static const uint32_t RN_LOG_MAGIC = 0x524E4C47UL;
static uint32_t savedLogHash = 0;

static void writeLog(const char* path, const void* data, size_t itemSize, uint8_t count) {
  File f = LittleFS.open("/log.tmp", "w");
  if (!f)
    return;
  LogHeader h = {RN_LOG_MAGIC, (uint32_t)itemSize, count};
  bool ok = f.write((const uint8_t*)&h, sizeof(h)) == sizeof(h) &&
            f.write((const uint8_t*)data, itemSize * count) == itemSize * count;
  f.close();
  if (ok)
    LittleFS.rename("/log.tmp", path);
}

static uint8_t readLog(const char* path, void* data, size_t itemSize, uint8_t maxCount) {
  File f = LittleFS.open(path, "r");
  if (!f)
    return 0;
  LogHeader h;
  uint8_t n = 0;
  if (f.read((uint8_t*)&h, sizeof(h)) == sizeof(h) && h.magic == RN_LOG_MAGIC && h.itemSize == itemSize &&
      h.count <= maxCount && (size_t)f.read((uint8_t*)data, itemSize * h.count) == itemSize * h.count)
    n = h.count;
  f.close();
  return n;
}

static uint32_t hashBytes(uint32_t h, const void* p, size_t n) {
  const uint8_t* b = (const uint8_t*)p;
  while (n--)
    h = (h ^ *b++) * 16777619UL;
  return h;
}

static uint32_t logHash() {
  uint32_t h = hashBytes(2166136261UL, chatLog, sizeof(ChatMsg) * chatCount);
  h = hashBytes(h ^ noteCount, noteList, sizeof(Note) * noteCount);
  h = hashBytes(h ^ reportCount, reportList, sizeof(Report) * reportCount);
  return hashBytes(h ^ claimCount, claims, sizeof(Claim) * claimCount);
}

// Write only when something has changed.
static void saveLogsIfChanged() {
  for (int i = claimCount - 1; i >= 0; i--) {
    Req* list = claims[i].kind == 'S' ? sosList : relList;
    uint8_t n = claims[i].kind == 'S' ? sosCount : relCount;
    bool found = false;
    for (uint8_t j = 0; j < n; j++)
      if (list[j].id == claims[i].reqId)
        found = true;
    if (!found) {
      memmove(&claims[i], &claims[i + 1], sizeof(Claim) * (claimCount - i - 1));
      claimCount--;
    }
  }
  if (!queueStorageReady)
    return;
  uint32_t h = logHash();
  if (h == savedLogHash)
    return;
  writeLog("/chat.bin", chatLog, sizeof(ChatMsg), chatCount);
  if (!CHAT_AND_CALL_ONLY) { // keep files of disabled features
    writeLog("/notes.bin", noteList, sizeof(Note), noteCount);
    writeLog("/claims.bin", claims, sizeof(Claim), claimCount);
    writeLog("/reports.bin", reportList, sizeof(Report), reportCount);
  }
  savedLogHash = h;
}

static void loadLogs() {
  if (!queueStorageReady)
    return;
  chatCount = readLog("/chat.bin", chatLog, sizeof(ChatMsg), RN_MAX_CHAT);
  noteCount = readLog("/notes.bin", noteList, sizeof(Note), RN_MAX_NOTES);
  claimCount = readLog("/claims.bin", claims, sizeof(Claim), RN_MAX_CLAIMS);
  reportCount = readLog("/reports.bin", reportList, sizeof(Report), RN_MAX_REPORTS);
  uint32_t last = 0;
  for (uint8_t i = 0; i < chatCount; i++) {
    chatLog[i].senderSession = 0;
    if (chatLog[i].id >= nextChatId)
      nextChatId = chatLog[i].id + 1;
    last = max(last, chatLog[i].t);
  }
  for (uint8_t i = 0; i < reportCount; i++) {
    if (reportList[i].id >= nextReportId)
      nextReportId = reportList[i].id + 1;
    if (reportList[i].chatId >= nextChatId)
      nextChatId = reportList[i].chatId + 1;
    last = max(last, reportList[i].t);
  }
  for (uint8_t i = 0; i < noteCount; i++) {
    if (noteList[i].id >= nextNoteId)
      nextNoteId = noteList[i].id + 1;
    last = max(last, noteList[i].t);
  }
  for (uint8_t i = 0; i < sosCount; i++)
    last = max(last, sosList[i].t);
  for (uint8_t i = 0; i < relCount; i++)
    last = max(last, relList[i].t);
  for (uint8_t i = 0; i < issueCount; i++)
    last = max(last, issueLog[i].t);
  upOffset = last;
  savedLogHash = logHash();
}

void setup() {
  Serial.begin(115200);
  settings.begin("rescuenet", false);
  nameEpoch = settings.getUInt("epoch", 0);
  loadPersistentQueues();
  loadLogs();
  delay(300);
  Serial.println();
  Serial.println(F("=== Beacon - offline local communication prototype ==="));
  setupWifi();
  setupWeb();
  setupWs();
  callBegin(server);
  Serial.println(F("Ready. Join Wi-Fi 'Beacon' with password 'Beacon8032' and open http://192.168.4.1/"));
}

void loop() {
  if (CAPTIVE_DNS)
    dnsServer.processNextRequest();
  server.handleClient();
  webSocket.loop();
  housekeeping();
  callTick();
  static uint32_t lastLogSave = 0;
  if (millis() - lastLogSave > 3000) {
    lastLogSave = millis();
    saveLogsIfChanged();
  }
  delay(1); 
}

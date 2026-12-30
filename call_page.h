#pragma once
static const char CALL_PAGE[] = R"CALL(<!doctype html>
<html lang="en">
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
  <title>Beacon Keeper call</title>
  <style>
* {
  box-sizing: border-box;
  margin: 0;
  -webkit-tap-highlight-color: transparent;
}

:root {
  --bg: #f2f2f7;
  --card: #fff;
  --tx: #0b1b2b;
  --mu: #6b7785;
  --ln: #e4e7ec;
  --ac: #0a7f9e;
  --red: #ff3b30;
  --grn: #30c759;
}

html {
  background: var(--bg);
}

body {
  max-width: 460px;
  margin: 0 auto;
  min-height: 100vh;
  min-height: 100dvh;
  display: flex;
  flex-direction: column;
  padding: max(12px,env(safe-area-inset-top)) 18px calc(96px + env(safe-area-inset-bottom));
  font: 16px/1.45 -apple-system,BlinkMacSystemFont,"SF Pro Text",system-ui,Roboto,sans-serif;
  color: var(--tx);
  text-align: center;
  background: var(--bg);
}

body.live {
  padding-bottom: calc(24px + env(safe-area-inset-bottom));
}

[hidden] {
  display: none!important;
}

header {
  display: flex;
  justify-content: center;
  align-items: center;
  gap: 8px;
  min-height: 32px;
  font-weight: 700;
  font-size: 15px;
}

header svg {
  width: 18px;
  height: 18px;
  fill: var(--ac);
}

body.dark header svg {
  fill: #fff;
}

header span:not(:empty)::before {
  content: "· ";
}

header span {
  font-weight: 500;
  font-size: 14px;
  color: var(--mu);
}

#net:not(:empty) {
  background: #fff1c2;
  color: #5c4200;
  border-radius: 14px;
  padding: 9px 12px;
  margin: 8px 0;
  font-size: 14px;
}

#main {
  flex: 1;
  display: flex;
  flex-direction: column;
  justify-content: center;
  width: 100%;
}

h2 {
  font-size: 28px;
  font-weight: 700;
  letter-spacing: -.02em;
  line-height: 1.15;
  margin: 4px 0 6px;
  overflow-wrap: anywhere;
}

.hint {
  color: var(--mu);
  font-size: 15px;
  margin-bottom: 14px;
}

button,
input,
textarea,
select,
a.b {
  font: inherit;
  color: inherit;
  width: 100%;
}

input,
textarea,
select {
  display: block;
  border: 0;
  border-radius: 14px;
  background: var(--card);
  padding: 14px;
  min-height: 50px;
  margin-top: 6px;
  font-weight: 400;
  text-align: center;
  text-align-last: center;
}

textarea {
  min-height: 92px;
  resize: vertical;
}

button,
a.b {
  display: block;
  border: 0;
  border-radius: 16px;
  min-height: 52px;
  padding: 14px;
  margin-top: 10px;
  background: var(--ac);
  color: #fff;
  font-weight: 700;
  text-decoration: none;
  cursor: pointer;
  touch-action: manipulation;
  transition: transform .12s,opacity .15s;
}

button:active,
a.b:active {
  transform: scale(.96);
}

button:disabled {
  opacity: .5;
}

button.red {
  background: var(--red);
}

button.green {
  background: #1f9d4c;
}

button.alt {
  background: #dfeef2;
  color: #07546b;
}

a.b {
  background: transparent;
  color: var(--ac);
  font-weight: 600;
}

:focus-visible {
  outline: 3px solid #f2a900;
  outline-offset: 2px;
}

label {
  display: block;
  text-align: center;
  font-weight: 600;
  font-size: 13px;
  color: var(--mu);
  margin-top: 14px;
}

label textarea,
label input,
label select {
  font-size: 16px;
  color: var(--tx);
}

.bottom {
  padding-top: 14px;
}

.card,
details {
  text-align: center;
  background: var(--card);
  border-radius: 18px;
  padding: 14px 16px;
  margin-top: 10px;
  white-space: pre-line;
  overflow-wrap: anywhere;
}

#err,
.err {
  color: #c4141d;
  font-weight: 600;
  font-size: 14px;
  min-height: 20px;
  margin-top: 8px;
}

/* category tiles */
.chips {
  display: flex;
  flex-wrap: wrap;
  justify-content: center;
  gap: 8px;
  margin-top: 8px;
}

.chips button {
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 6px;
  width: calc((100% - 24px)/4);
  margin: 0;
  padding: 10px 2px;
  min-height: 72px;
  font-size: 12px;
  font-weight: 600;
  background: var(--card);
  color: var(--tx);
  border: 2px solid transparent;
  border-radius: 18px;
}

.chips svg {
  width: 26px;
  height: 26px;
  fill: none;
  stroke: var(--ac);
  stroke-width: 2;
  stroke-linecap: round;
  stroke-linejoin: round;
}

.chips button.on {
  border-color: var(--ac);
  background: #e2f3f8;
  color: #07546b;
}

/* availability switch */
.switchrow {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  text-align: left;
  background: var(--card);
  color: var(--tx);
  border-radius: 18px;
  padding: 14px 16px;
  font-weight: 600;
  min-height: 64px;
}

.switchrow:active {
  transform: none;
}

.sw {
  flex: none;
  position: relative;
  width: 51px;
  height: 31px;
  min-height: 31px;
  border-radius: 99px;
  background: #d9dce1;
  transition: background .25s;
}

.sw::after {
  content: "";
  position: absolute;
  top: 2px;
  left: 2px;
  width: 27px;
  height: 27px;
  border-radius: 50%;
  background: #fff;
  box-shadow: 0 2px 6px rgba(0,0,0,.25);
  transition: transform .25s;
}

.on>.sw {
  background: var(--grn);
}

.on>.sw::after {
  transform: translateX(20px);
}

/* mascot circle */
.av {
  position: relative;
  width: 148px;
  height: 148px;
  margin: 18px auto;
  border-radius: 50%;
  display: grid;
  place-items: center;
  background: #fff;
  box-shadow: 0 10px 30px rgba(0,0,0,.18);
  flex: none;
}

.av .becko {
  margin: 0;
  width: 96px;
  height: 104px;
}

.av.pulse::before,
.av.pulse::after {
  content: "";
  position: absolute;
  inset: 0;
  border-radius: 50%;
  border: 2px solid #5fe0e8;
  animation: pulse 2.1s ease-out infinite;
}

.av.pulse::after {
  animation-delay: 1.05s;
}

@keyframes pulse {
  from {
    transform: scale(1);
    opacity: .8;
  }

  to {
    transform: scale(1.55);
    opacity: 0;
  }
}

/* call screens */
body.dark {
  color: #fff;
  background: #0b1620 linear-gradient(165deg,#12485a 0%,#0e2433 48%,#05080d 100%) fixed;
  --mu: rgba(255,255,255,.66);
}

html:has(body.dark) {
  background: #05080d;
}

body.incoming {
  background: #1a0d14 linear-gradient(165deg,#5b1f2c 0%,#1d1a2e 52%,#05060a 100%) fixed;
}

body.dark .card {
  background: rgba(255,255,255,.11);
  -webkit-backdrop-filter: blur(20px);
  backdrop-filter: blur(20px);
  text-align: center;
  max-height: 22vh;
  overflow-y: auto;
}

.who {
  white-space: nowrap;
  font-size: 36px;
  font-weight: 600;
  letter-spacing: -.01em;
  margin-top: 22px;
}

.sub {
  color: var(--mu);
  font-size: 18px;
}

#timer {
  font-size: 22px;
  font-weight: 500;
  font-variant-numeric: tabular-nums;
  color: var(--mu);
  margin-top: 4px;
}

/* round call buttons */
.controls {
  display: flex;
  justify-content: center;
  gap: 34px;
  padding-top: 22px;
}

.controls.spread {
  justify-content: space-between;
  padding: 22px 16px 18px;
}

.cb {
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 9px;
  width: 84px;
  font-size: 14px;
  font-weight: 500;
}

.cb button {
  width: 76px;
  height: 76px;
  min-height: 76px;
  margin: 0;
  padding: 0;
  border-radius: 50%;
  display: grid;
  place-items: center;
  background: rgba(255,255,255,.16);
}

.cb button.red {
  background: var(--red);
}

.cb button.green {
  background: var(--grn);
}

.cb button.on {
  background: #fff;
  color: #0b1620;
}

.cb svg {
  width: 34px;
  height: 34px;
  fill: currentColor;
}

.cb button.red svg.end {
  transform: rotate(135deg);
}

.slide {
  position: relative;
  height: 76px;
  width: 100%;
  max-width: 340px;
  margin: 24px auto 0;
  border-radius: 99px;
  background: rgba(255,255,255,.14);
  display: flex;
  justify-content: space-between;
  align-items: center;
  padding: 0 22px;
  font-size: 14px;
  font-weight: 600;
  flex: none;
}

.slide .knob {
  position: absolute;
  top: 6px;
  left: calc(50% - 32px);
  width: 64px;
  height: 64px;
  min-height: 64px;
  margin: 0;
  padding: 0;
  border-radius: 50%;
  display: grid;
  place-items: center;
  background: #fff;
  color: #1f9d4c;
  touch-action: none;
  cursor: grab;
  transition: transform .25s;
}

.slide .knob:active {
  transform: none;
}

.slide .knob.drag {
  transition: none;
  cursor: grabbing;
}

.slide .knob svg {
  width: 30px;
  height: 30px;
  fill: currentColor;
}

.endrow {
  justify-content: center;
  padding: 20px 0 8px;
  margin: 0;
  display: flex;
}

/* recents */
#hist {
  display: none;
}

summary {
  text-align: left;
}

body.recents:not(.live) #hist {
  display: flex;
  flex: 1;
  flex-direction: column;
  justify-content: flex-start;
}

body.recents:not(.live) #main {
  display: none;
}

#hist h2 {
  margin: 14px 0 8px;
}

details {
  padding: 0;
  white-space: normal;
  margin-top: 8px;
}

summary {
  display: flex;
  align-items: center;
  gap: 12px;
  padding: 12px 14px;
  cursor: pointer;
  list-style: none;
}

summary::-webkit-details-marker {
  display: none;
}

.ic {
  flex: none;
  width: 40px;
  height: 40px;
  border-radius: 12px;
  display: grid;
  place-items: center;
  background: #e2f3f8;
  color: var(--ac);
}

.ic svg {
  width: 22px;
  height: 22px;
  fill: none;
  stroke: currentColor;
  stroke-width: 2;
  stroke-linecap: round;
  stroke-linejoin: round;
}

.miss .ic {
  background: #fdeaea;
  color: #c4141d;
}

.nm {
  flex: 1;
  min-width: 0;
}

.nm b {
  display: block;
  font-weight: 600;
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}

.nm small,
.tm {
  color: var(--mu);
  font-size: 13px;
}

.tm {
  flex: none;
  text-align: right;
}

.miss .nm b {
  color: #d70015;
}

summary::after {
  content: "";
  flex: none;
  width: 7px;
  height: 7px;
  border: solid #9aa4af;
  border-width: 0 2px 2px 0;
  transform: rotate(45deg);
  transition: transform .2s;
}

details[open] summary::after {
  transform: rotate(225deg);
}

.body {
  border-top: 1px solid var(--ln);
  padding: 4px 14px 14px;
  text-align: left;
  font-size: 14px;
}

.body h3 {
  font-size: 11px;
  font-weight: 700;
  letter-spacing: .06em;
  text-transform: uppercase;
  color: var(--mu);
  margin: 12px 0 4px;
}

dl {
  margin: 0;
}

.row {
  display: flex;
  justify-content: space-between;
  gap: 16px;
  padding: 7px 0;
  border-bottom: 1px solid var(--ln);
}

.row:last-child {
  border: 0;
}

dt {
  color: var(--mu);
  flex: none;
}

dd {
  margin: 0;
  text-align: right;
  font-weight: 600;
  min-width: 0;
  overflow-wrap: anywhere;
}

.note {
  background: var(--bg);
  border-radius: 12px;
  padding: 10px 12px;
  white-space: pre-line;
  overflow-wrap: anywhere;
}

.note+.note {
  margin-top: 8px;
}

.note small {
  display: block;
  color: var(--mu);
  font-weight: 600;
}

/* tab bar */
nav {
  position: fixed;
  left: 0;
  right: 0;
  bottom: 0;
  display: flex;
  justify-content: center;
  gap: 40px;
  padding: 6px 0 calc(6px + env(safe-area-inset-bottom));
  background: rgba(249,249,251,.92);
  -webkit-backdrop-filter: blur(16px);
  backdrop-filter: blur(16px);
  border-top: 1px solid var(--ln);
}

body.live nav {
  display: none;
}

nav button {
  width: 96px;
  min-height: 52px;
  margin: 0;
  padding: 4px;
  background: none;
  color: #8a94a0;
  font-size: 11px;
  font-weight: 600;
}

nav button svg {
  display: block;
  width: 25px;
  height: 25px;
  margin: 0 auto 2px;
  fill: currentColor;
}

nav button.on {
  color: var(--ac);
}

/* Becko mascot */
.becko {
  display: block;
  width: 88px;
  height: 96px;
  flex: none;
  overflow: visible;
  margin: 0 auto 8px;
  animation: mascot-bob 2.8s ease-in-out infinite;
  transform-origin: 50% 85%;
}

.becko .mascot-ray {
  transform-box: fill-box;
  transform-origin: center;
  animation: mascot-ray 1.8s ease-in-out infinite;
}

.becko.panic {
  animation: becko-panic .32s linear infinite;
}

.becko.panic .mascot-ray {
  stroke: #e0343f;
  animation-duration: .5s;
}

.becko.panic .sweat {
  animation: becko-sweat .8s ease-in infinite;
}

.becko.happy .mascot-ray {
  stroke: #22a565;
}

@keyframes becko-panic {
  0%,
  100% {
    transform: translateX(0) rotate(0);
  }

  25% {
    transform: translateX(-4px) rotate(-4deg);
  }

  75% {
    transform: translateX(4px) rotate(4deg);
  }
}

@keyframes becko-sweat {
  to {
    transform: translateY(12px);
    opacity: 0;
  }
}

@keyframes mascot-bob {
  0%,
  100% {
    transform: translateY(0) rotate(-1deg);
  }

  50% {
    transform: translateY(-5px) rotate(1deg);
  }
}

@keyframes mascot-ray {
  0%,
  100% {
    opacity: .45;
    transform: scale(.9);
  }

  50% {
    opacity: 1;
    transform: scale(1.08);
  }
}

.who {
  font-size: clamp(22px,7.4vw,34px)!important;
}

.menu {
  margin-top: 26px;
  border-radius: 18px;
  background: var(--card);
  overflow: hidden;
  box-shadow: 0 2px 10px rgba(11,27,43,.07);
  flex: none;
}

.menu a {
  display: flex;
  align-items: center;
  gap: 12px;
  padding: 14px 16px;
  min-height: 64px;
  text-decoration: none;
  color: var(--tx);
  text-align: left;
}

.menu a+a {
  border-top: 1px solid var(--ln);
}

.menu a:active {
  background: var(--ln);
}

.menu i {
  flex: none;
  width: 38px;
  height: 38px;
  border-radius: 11px;
  display: grid;
  place-items: center;
  background: #e2f3f8;
  color: var(--ac);
}

.menu svg {
  width: 21px;
  height: 21px;
  fill: none;
  stroke: currentColor;
  stroke-width: 2;
  stroke-linecap: round;
  stroke-linejoin: round;
}

.menu span {
  flex: 1;
}

.menu b {
  display: block;
  font-weight: 600;
}

.menu small {
  display: block;
  color: var(--mu);
  font-size: 13px;
}

.menu a::after {
  content: "";
  width: 7px;
  height: 7px;
  border: solid #9aa4af;
  border-width: 2px 2px 0 0;
  transform: rotate(45deg);
}

.menu {
  margin-top: 14px!important;
}

.menu a {
  padding: 9px 14px!important;
  min-height: 56px!important;
}

body:not(.live):not(.recents) #main h2 {
  margin: 4px 0;
}

body:not(.live) .chips button {
  min-height: 0;
  padding-top: 9px;
  padding-bottom: 9px;
}

body:not(.live) .chips~label textarea {
  height: 64px;
  min-height: 64px;
}

body:not(.live) .chips~.controls {
  padding-top: 12px;
}

body:not(.live) .chips~.controls button {
  width: 68px;
  height: 68px;
  min-height: 68px;
}

button.ghost {
  background: transparent;
  color: var(--ac);
  border: 1.5px solid var(--ac);
}

.controls.pair {
  justify-content: space-between;
  width: 100%;
  max-width: 260px;
  margin: 0 auto;
  padding: 22px 0 8px;
}

@media(max-height:640px) {
  .av {
    width: 104px;
    height: 104px;
    margin: 34px auto 30px;
  }

  .av .becko {
    width: 66px;
    height: 72px;
  }

  .who {
    font-size: 28px;
    margin-top: 8px;
  }

  .cb button {
    width: 64px;
    height: 64px;
    min-height: 64px;
  }

  .controls {
    padding-top: 12px;
  }

  .controls.spread {
    padding: 12px 16px;
  }
}

@media(prefers-reduced-motion:reduce) {
  * {
    animation: none!important;
    transition: none!important;
  }
}
  </style>
  <header><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M6.6 10.8a15 15 0 0 0 6.6 6.6l2.2-2.2a1 1 0 0 1 1-.25 11.4 11.4 0 0 0 3.6.6 1 1 0 0 1 1 1V20a1 1 0 0 1-1 1A17 17 0 0 1 3 4a1 1 0 0 1 1-1h3.5a1 1 0 0 1 1 1 11.4 11.4 0 0 0 .6 3.6 1 1 0 0 1-.25 1z"/></svg>Beacon call<span id="who"></span></header>
  <p id="net" role="status"></p>
  <div id="main"></div>
  <div id="hist"></div>
  <nav aria-label="Call sections">
    <button type="button" id="tabHome" class="on"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M6.6 10.8a15 15 0 0 0 6.6 6.6l2.2-2.2a1 1 0 0 1 1-.25 11.400 11.400 0 0 0 3.600.6 1 1 0 0 1 1 1V20a1 1 0 0 1-1 1A17 17 0 0 1 3 4a1 1 0 0 1 1-1h3.5a1 1 0 0 1 1 1 11.400 11.400 0 0 0 .6 3.600 1 1 0 0 1-.25 1z"/></svg>Call</button>
    <button type="button" id="tabRecents"><svg viewBox="0 0 24 24" aria-hidden="true"><path d="M12 2a10 10 0 1 0 0 20 10 10 0 0 0 0-20zm1 10.400 3.500 2.100-1 1.700L11 13.500V7h2z"/></svg>Recents</button>
  </nav>
  <audio id="au" autoplay></audio>
  <template id="mascot">
    <svg class="join-mascot" viewBox="0 0 100 108" role="img" aria-label="A smiling Beacon mascot">
      <path class="mascot-ray" d="M50 19V6M30 25 18 11M70 25 82 11" fill="none" stroke="#08afb7" stroke-width="7" stroke-linecap="round"/>
      <path class="mascot-ray r2" d="m86 52 11-4M86 62l10 2" fill="none" stroke="#08afb7" stroke-width="5" stroke-linecap="round"/>
      <ellipse cx="50" cy="89" rx="39" ry="10" fill="#fff" stroke="#05adb5" stroke-width="7"/>
      <path d="M21 71c3-11 13-32 21-42 5-6 11-7 16-2 8 9 17 31 21 44 3 10-6 15-29 15S18 82 21 71Z" fill="#fff" stroke="#07546b" stroke-width="4" stroke-linejoin="round"/>
      <path d="M27 77c8 4 38 5 47 0" fill="none" stroke="#ccebed" stroke-width="3" stroke-linecap="round"/>
      <path class="mascot-eye" d="M38 58c2-6 8-6 10 0m7 0c2-6 8-6 10 0" fill="none" stroke="#0f2945" stroke-width="4" stroke-linecap="round"/>
      <path d="M43 64q7 9 14 0" fill="none" stroke="#0f2945" stroke-width="4" stroke-linecap="round"/>
    </svg>
  </template>
  <script>
function becko(mood) {
  const N = 'fill="none" stroke="#0f2945" stroke-width="3.5" stroke-linecap="round"',
    dots = '<path d="M42 57v1M58 57v1" fill="none" stroke="#0f2945" stroke-width="6" stroke-linecap="round"/>';
  const FACE = {
    happy: dots + '<path d="M40 63q10 16 20 0z" fill="#0f2945"/><path d="M81 34l3 6 6 3-6 3-3 6-3-6-6-3 6-3z" fill="#facc15"/>',
    panic: '<circle cx="41" cy="56" r="7" fill="#fff" stroke="#0f2945" stroke-width="3"/><circle cx="59" cy="56" r="7" fill="#fff" stroke="#0f2945" stroke-width="3"/><circle cx="41" cy="56" r="2.5" fill="#0f2945"/><circle cx="59" cy="56" r="2.5" fill="#0f2945"/><ellipse cx="50" cy="71" rx="7" ry="7" fill="#0f2945"/><path d="M33 45l11-4M67 45l-11-4" ' + N + '/><path class="sweat" d="M76 34q7 10 0 13-7-3 0-13z" fill="#5cc8f2"/>',
    worried: dots + '<path d="M36 51l9-4M64 51l-9-4M43 70q7-7 14 0" ' + N + '/>',
    think: dots + '<path d="M36 48h9M55 47l9-4M44 68h12" ' + N + '/>',
    care: '<path d="M42 61c-9-6-5-12 0-7 5-5 9 1 0 7zM58 61c-9-6-5-12 0-7 5-5 9 1 0 7z" fill="#ef5a62"/><path d="M43 66q7 8 14 0" ' + N + '/>',
    sleep: '<path d="M37 57q5 4 10 0M53 57q5 4 10 0M46 68q4 3 8 0" ' + N + '/><text x="74" y="42" font-size="15" font-weight="700" fill="#07546b">z z</text>'
  };
  const m = document.getElementById('mascot').content.firstElementChild.cloneNode(true),
    paths = m.querySelectorAll(':scope>path');
  paths[paths.length - 1].remove();
  paths[paths.length - 2].remove();
  m.insertAdjacentHTML('beforeend', FACE[mood]);
  m.setAttribute('class', 'becko ' + mood);
  m.setAttribute('aria-label', 'Becko looking ' + ({
    panic: 'panicked',
    worried: 'worried',
    think: 'thoughtful',
    care: 'caring',
    sleep: 'sleepy',
    happy: 'cheerful'
  })[mood]);
  return m;
}

const $ = i => document.getElementById(i),
  el = (t, x, c) => {
    const e = document.createElement(t);
    if (x != null) e.textContent = x;
    if (c) e.className = c;
    return e
  };
const q = new URLSearchParams(location.hash.slice(1));
if (q.get('t')) {
  sessionStorage.t = q.get('t');
  sessionStorage.d = q.get('d') || '';
  sessionStorage.c = q.get('c') || 'Other';
  sessionStorage.m = q.get('m') || 'call';
  sessionStorage.i = q.get('i') || '';
  sessionStorage.e = q.get('e') || '';
  history.replaceState(0, '', location.pathname)
}
let ac, ringT;
addEventListener('pointerdown', () => {
  const a = document.getElementById('au');
  if (a && a.srcObject && a.paused) a.play().catch(() => {})
});

function unlock() {
  ac = ac || new(window.AudioContext || window.webkitAudioContext)();
  ac.resume()
}
addEventListener('pointerdown', unlock);

function notes(list) {
  if (!ac) return;
  list.forEach(([f, at, d]) => {
    const o = ac.createOscillator(),
      g = ac.createGain(),
      t = ac.currentTime + at;
    o.frequency.value = f;
    g.gain.setValueAtTime(.001, t);
    g.gain.exponentialRampToValueAtTime(.3, t + .02);
    g.gain.exponentialRampToValueAtTime(.001, t + d);
    o.connect(g).connect(ac.destination);
    o.start(t);
    o.stop(t + d)
  })
}
let ringKind = '',
  answered = 0;

function ring(kind) {
  kind = kind || '';
  if (kind === ringKind) return;
  ringKind = kind;
  clearInterval(ringT);
  ringT = 0;
  if (!kind) {
    if (navigator.vibrate && navigator.userActivation && navigator.userActivation.hasBeenActive) navigator.vibrate(0);
    return
  }
  const play = () => {
    notes(kind === 'in' ? [
      [784, 0, .2],
      [988, .22, .2],
      [1175, .44, .35],
      [784, .9, .2],
      [988, 1.12, .2],
      [1175, 1.34, .35]
    ] : [
      [440, 0, .9],
      [480, 0, .9]
    ]);
    if (kind === 'in' && navigator.vibrate) navigator.vibrate([300, 150, 300])
  };
  play();
  ringT = setInterval(play, kind === 'in' ? 2200 : 3000)
}
const availableSound = () => notes([
    [587, 0, .18],
    [880, .16, .4]
  ]),
  connectedSound = () => notes([
    [523, 0, .15],
    [659, .13, .15],
    [1047, .26, .4]
  ]),
  endSound = () => notes([
    [660, 0, .2],
    [440, .2, .2],
    [294, .4, .45]
  ]);

function theme(t) {
  const c = document.body.classList;
  c.toggle('dark', !!t);
  c.toggle('incoming', t === 'incoming')
}
const avatar = (mood, pulse) => {
  const a = el('div', null, 'av' + (pulse ? ' pulse' : ''));
  a.append(becko(mood));
  return a
};

function screen(mood, title, ...kids) {
  theme();
  $('main').replaceChildren(avatar(mood), el('h2', title), ...kids)
}
const PHONE = 'M6.6 10.8a15 15 0 0 0 6.6 6.6l2.2-2.2a1 1 0 0 1 1-.25 11.4 11.4 0 0 0 3.6.6 1 1 0 0 1 1 1V20a1 1 0 0 1-1 1A17 17 0 0 1 3 4a1 1 0 0 1 1-1h3.5a1 1 0 0 1 1 1 11.4 11.4 0 0 0 .6 3.6 1 1 0 0 1-.25 1z';
const ICON = {
  phone: PHONE,
  end: PHONE,
  mic: 'M12 15a3.5 3.5 0 0 0 3.5-3.5V6a3.5 3.5 0 0 0-7 0v5.500A3.500 3.500 0 0 0 12 15zm6-3.500a1 1 0 1 1 2 0 8 8 0 0 1-7 7.9V22h-2v-2.600a8 8 0 0 1-7-7.900 1 1 0 1 1 2 0 6 6 0 0 0 12 0z',
  sound: 'M4 9v6h4l5 5V4L8 9zm12-1.500v9a5 5 0 0 0 0-9z'
};

function round(icon, text, f, c) {
  const w = el('div', null, 'cb'),
    b = el('button', null, c || ''),
    l = el('span', text);
  b.type = 'button';
  b.setAttribute('aria-label', text);
  b.innerHTML = '<svg class="' + icon + '" viewBox="0 0 24 24" aria-hidden="true"><path d="' + ICON[icon] + '"/></svg>';
  b.onclick = f;
  w.append(b, l);
  return w
}

function slider(done) {
  const w = el('div', null, 'slide'),
    k = el('button', null, 'knob');
  let start = null,
    dx = 0,
    used = false;
  k.type = 'button';
  k.setAttribute('aria-label', 'Slide right to answer, left to decline. Arrow keys also work.');
  k.innerHTML = '<svg viewBox="0 0 24 24" aria-hidden="true"><path d="' + PHONE + '"/></svg>';
  const max = () => (w.clientWidth - k.offsetWidth) / 2 - 6,
    move = x => {
      dx = x;
      k.style.transform = 'translateX(' + x + 'px)';
      k.style.background = x > 10 ? '#30c759' : x < -10 ? '#ff3b30' : '';
      k.style.color = Math.abs(x) > 10 ? '#fff' : ''
    };
  const finish = yes => {
    if (used) return;
    used = true;
    k.disabled = true;
    move(yes ? max() : -max());
    done(yes)
  };
  k.onpointerdown = e => {
    if (used) return;
    start = e.clientX;
    k.setPointerCapture(e.pointerId);
    k.classList.add('drag')
  };
  k.onpointermove = e => {
    if (start === null) return;
    const m = max();
    move(Math.max(-m, Math.min(m, e.clientX - start)))
  };
  const drop = cancel => {
    if (start === null) return;
    start = null;
    k.classList.remove('drag');
    if (!cancel && Math.abs(dx) > max() * .75) finish(dx > 0);
    else move(0)
  };
  k.onpointerup = () => drop();
  k.onpointercancel = () => drop(true);
  k.onkeydown = e => {
    if (e.key === 'ArrowRight') finish(true);
    if (e.key === 'ArrowLeft') finish(false)
  };
  w.reset = () => {
    used = false;
    k.disabled = false;
    move(0)
  };
  w.append(el('span', '‹ Decline'), el('span', 'Answer ›'), k);
  return w
}
const row = (icon, title, note, href, act) => {
  const a = el('a'),
    i = el('i'),
    t = el('span');
  a.href = href;
  if (act) a.onclick = e => {
    e.preventDefault();
    act()
  };
  i.innerHTML = '<svg viewBox="0 0 24 24" aria-hidden="true"><path d="' + icon + '"/></svg>';
  t.append(el('b', title), el('small', note));
  a.append(i, t);
  return a
};
const homeMenu = () => {
  const m = el('div', null, 'menu');
  m.append(
    row('M12 3l8 3v6c0 5-3.5 8-8 9-4.5-1-8-4-8-9V6zM9 12l2 2 4-4', "I’m a Keeper", 'Sign in to receive calls', '#', () => {
      sessionStorage.m = 'keeper';
      key = '';
      draw()
    }));
  return m
};
const controls = (c, ...k) => {
  const r = el('div', null, 'controls' + (c ? ' ' + c : ''));
  r.append(...k);
  return r
};
const btn = (t, f, c) => {
  const b = el('button', t, c);
  b.onclick = f;
  return b
};
const mode = (t, m) => {
  const a = el('a', t, 'b');
  a.href = '#';
  a.onclick = e => {
    e.preventDefault();
    sessionStorage.m = m;
    key = '';
    draw()
  };
  return a
};
const back = (t, h) => {
  const a = el('a', t || 'Back to Beacon', 'b');
  a.href = h || beaconUrl();
  return a
};
const beaconUrl = () => 'http://192.168.4.1/#back&' + new URLSearchParams({
  n: s.me || '',
  i: sessionStorage.i || '',
  e: sessionStorage.e || ''
});
let noteAt = 0,
  s = {},
  call = null,
  pc = null,
  mic = null,
  haveGen = 0,
  since = 0,
  key = '',
  past = [],
  ended = null,
  busy = Promise.resolve(),
  polls = 0,
  making = false;
const C = ['Resolved', 'Assistance Initiated', 'Assistance Pending', 'Escalated', 'Unable to Resolve'],
  N = ['searching', 'connecting', 'connected', 'ended', 'no Keeper', 'cancelled', 'failed'];

function api(op, body) {
  return busy = busy.then(async () => {
    try {
      const h = op !== 'poll' || polls++ % 5 === 0 ? 1 : 0;
      const r = await fetch('/api?t=' + sessionStorage.t + '&op=' + op + '&c=' + (call ? call.id : op === 'report' && s.owed ? s.owed.id : 0) + '&g=' + haveGen + '&h=' + h + '&e=' + Math.floor(Date.now() / 1000), {
        method: 'POST',
        body: body || ''
      });
      apply(await r.json())
    } catch (e) {
      if (!call) key = '';
      $('net').textContent = 'Hub not reachable. Stay on the Beacon Wi-Fi.'
    }
  })
}

async function getMic() {
  if (!navigator.mediaDevices) {
    alert('Microphone is blocked. In Chrome open chrome://flags/#unsafely-treat-insecure-origin-as-secure, add http://192.168.4.1, choose Enabled, then Relaunch.');
    return false
  }
  try {
    if (!mic || mic.getTracks()[0].readyState !== 'live') mic = await navigator.mediaDevices.getUserMedia({
      audio: true
    });
    return true
  } catch (e) {
    alert('Allow microphone access, then try again.');
    return false
  }
}

function newPc() {
  if (pc) pc.close();
  const p = pc = new RTCPeerConnection({
    iceServers: []
  });
  mic.getTracks().forEach(t => p.addTrack(t, mic));
  p.ontrack = e => {
    $('au').srcObject = e.streams[0];
    $('au').play().catch(() => {})
  };
  p.onconnectionstatechange = () => {
    if (p !== pc) return;
    if (p.connectionState === 'connected') {
      ring();
      if (!since) {
        since = Date.now();
        connectedSound()
      }
      api('connected')
    }
    if (p.connectionState === 'failed' && call && call.caller === s.me) pc = null;
    draw()
  };
  return p
}
const gathered = p => new Promise(done => {
  const t = setTimeout(done, 3000);
  p.onicegatheringstatechange = () => {
    if (p.iceGatheringState === 'complete') {
      clearTimeout(t);
      done()
    }
  }
});

async function rtc(c) {
  if (making || !c || c.state < 1 || c.state > 2) return;
  making = true;
  try {
    if (c.caller === s.me) {
      if (!pc) {
        if (await getMic()) {
          const p = newPc(),
            g = gathered(p);
          await p.setLocalDescription(await p.createOffer());
          await g;
          api('offer', p.localDescription.sdp)
        }
      } else if (c.answer && pc.signalingState === 'have-local-offer') await pc.setRemoteDescription({
        type: 'answer',
        sdp: c.answer
      })
    } else if (c.offer && c.gen !== haveGen && await getMic()) {
      haveGen = c.gen;
      const p = newPc(),
        g = gathered(p);
      await p.setRemoteDescription({
        type: 'offer',
        sdp: c.offer
      });
      await p.setLocalDescription(await p.createAnswer());
      await g;
      api('answer', c.gen + '\n' + p.localDescription.sdp)
    }
  } finally {
    making = false
  }
}

function apply(r) {
  if (r.denied) {
    ring();
    document.body.classList.add('live');
    return screen('worried', 'Session expired', el('p', 'Open calling again from Beacon.'), back())
  }
  s = r;
  if (r.note) {
    $('net').textContent = r.note;
    noteAt = Date.now()
  } else if (Date.now() - noteAt > 6000) $('net').textContent = '';
  if (r.hist) {
    past = r.hist.filter(x => x);
    hist()
  }
  const c = r.call;
  if (c && c.state < 3) {
    call = c;
    ended = null;
    rtc(c)
  } else if (call) {
    ended = c && c.id === call.id ? c : {
      state: 6
    };
    call = null;
    haveGen = since = 0;
    ring();
    endSound();
    if (pc) pc.close();
    pc = null;
    if (mic) mic.getTracks().forEach(t => t.stop());
    mic = null
  } else if (c && c.state === 4 && !ended) ended = c;
  if (!call) ring(r.ring && r.ring.id !== answered ? 'in' : '');
  else if (call.state === 0) ring('out');
  else ring();
  draw()
}
const CATS = ['Medical', 'Water', 'Food', 'Rescue', 'Shelter', 'Hazard', 'Other'],
  draft = {};
let seek = 0;

function field(t, x) {
  const l = el('label', t);
  l.append(x);
  return l
}

function tab(t) {
  document.body.classList.toggle('recents', t === 'recents');
  $('tabHome').classList.toggle('on', t !== 'recents');
  $('tabRecents').classList.toggle('on', t === 'recents')
}
$('tabHome').onclick = () => tab('home');
$('tabRecents').onclick = () => tab('recents');

function draw() {
  const m = sessionStorage.m,
    st = pc ? pc.connectionState : '';
  const live = !!(call || s.ring || s.owed || ended);
  $('who').textContent = s.me || '';
  document.body.classList.toggle('live', live);
  if (live) tab('home');
  const k = [m, s.keeper, s.on, call && call.state, st, s.ring && s.ring.id, s.owed && s.owed.id, ended && ended.state, m === 'admin' && JSON.stringify(s.keepers)].join();
  if (k === key) return;
  key = k;
  if (call) {
    const t = el('p', '00:00');
    t.id = 'timer';
    if (call.state === 0) {
      if (!seek) seek = Date.now();
      theme('call');
      return $('main').replaceChildren(el('p', 'Looking for a Keeper', 'who'), el('p', call.cat ? call.cat + ' emergency' : 'Beacon call', 'sub'), avatar('think', true), el('p', 'Keep this page open.', 'hint'), el('div', call.desc, 'card'), controls('', round('end', 'Cancel', () => api('end'), 'red')))
    }
    seek = 0;
    theme('call');
    const track = () => mic && mic.getTracks()[0],
      muted = () => !!track() && !track().enabled;
    const mute = round('mic', muted() ? 'Unmute' : 'Mute', () => {
      if (!track()) return;
      track().enabled = !track().enabled;
      paint()
    }, '');
    const paint = () => {
      const x = muted(),
        b = mute.firstChild;
      b.classList.toggle('on', x);
      b.setAttribute('aria-pressed', x);
      b.setAttribute('aria-label', x ? 'Unmute' : 'Mute');
      mute.lastChild.textContent = x ? 'Unmute' : 'Mute'
    };
    paint();
    const status = st === 'connected' ? 'Connected' : since ? 'Reconnecting…' : 'Connecting…',
      other = call.caller === s.me ? call.keeper : call.caller;
    return $('main').replaceChildren(el('p', other || 'Keeper', 'who'), el('p', (call.caller === s.me ? 'Keeper · ' : '') + status, 'sub'), t, avatar(st === 'connected' ? 'happy' : 'think', st !== 'connected'), el('div', call.desc, 'card'),
      controls('pair', mute, round('end', 'End', () => api('end'), 'red')))
  }
  seek = 0;
  if (s.owed) {
    theme();
    return report(s.owed)
  }
  if (s.ring) {
    const x = s.ring;
    theme('incoming');
    let row;
    row = slider(async yes => {
      answered = x.id;
      ring();
      if (!yes) return api('decline');
      if (await getMic()) return api('accept');
      answered = 0;
      row.reset()
    });
    return $('main').replaceChildren(el('p', x.caller, 'who'), el('p', 'Beacon · ' + x.cat + ' emergency', 'sub'), avatar('panic', true), el('div', x.desc, 'card'), row)
  }
  if (ended) {
    screen(ended.state === 3 ? 'happy' : 'worried', ['', '', '', 'Call ended', 'No Keeper is available', 'Call cancelled', 'Call could not connect'][ended.state], el('p', ended.state === 4 ? 'Send a Help Request on Beacon instead.' : '', 'hint'));
    const foot = el('div', null, 'bottom');
    const last = ended;
    foot.append(last.state >= 4 && last.desc && last.caller === s.me ? btn('Try again', async () => {
      if (!await getMic()) return;
      ended = null;
      key = '';
      api('find', (last.cat || sessionStorage.c || 'Other') + '\n' + last.desc)
    }, 'green') : btn('Done', () => {
      ended = null;
      key = '';
      draw()
    }), back());
    return $('main').append(foot)
  }
  if (m === 'admin') {
    const ks = (s.keepers || []).filter(x => x);
    return screen('think', 'Call monitor', el('p', ks.filter(x => x.on).length + ' of ' + ks.length + ' Keepers available', 'hint'), ...ks.map(x => el('div', (x.on ? '🟢 ' : '⚪ ') + x.name + (x.on ? ', available' : ', unavailable'), 'card')), back('Back to Beacon'))
  }
  if (m === 'keeper') {
    if (!s.keeper) {
      const i = el('input');
      i.type = 'password';
      i.inputMode = 'numeric';
      const go = () => {
        key = '';
        api('keeper', i.value)
      };
      i.onkeydown = e => {
        if (e.key === 'Enter') go()
      };
      return screen('think', 'Keeper sign-in', el('p', 'Enter your code to receive calls.', 'hint'), field('Keeper code', i), btn('Sign in', go), mode('I need help', 'call'), back())
    }
    const sw = btn(null, async () => {
      sw.disabled = true;
      if (!s.on && !await getMic()) {
        sw.disabled = false;
        return
      }
      const was = !!s.on;
      await api('avail', was ? '0' : '1');
      sw.disabled = false;
      if (!was && s.on) {
        unlock();
        availableSound()
      }
    }, 'switchrow' + (s.on ? ' on' : ''));
    sw.setAttribute('role', 'switch');
    sw.setAttribute('aria-checked', !!s.on);
    sw.append(el('span', 'Available for calls'), el('span', null, 'sw'));
    screen(s.on ? 'happy' : 'sleep', s.on ? 'You are available' : 'You are unavailable', el('p', s.on ? 'Keep this page open and the screen on. It will ring here.' : 'Turn on to receive calls.', 'hint'), sw);
    const foot = el('div', null, 'bottom');
    foot.append(back());
    return $('main').append(foot)
  }
  const d = el('textarea'),
    chips = el('div', null, 'chips'),
    err = el('p');
  err.id = 'err';
  err.setAttribute('role', 'alert');
  d.value = sessionStorage.d || '';
  d.maxLength = 200;
  d.placeholder = 'What happened, and where are you?';
  d.oninput = () => {
    sessionStorage.d = d.value;
    err.textContent = ''
  };
  CATS.forEach((c, n) => {
    const b = btn(null, () => {
      sessionStorage.c = c;
      [...chips.children].forEach(x => {
        x.classList.toggle('on', x === b);
        x.setAttribute('aria-pressed', x === b)
      })
    }, sessionStorage.c === c ? 'on' : '');
    b.type = 'button';
    b.setAttribute('aria-pressed', sessionStorage.c === c);
    b.innerHTML = '<svg viewBox="0 0 24 24" aria-hidden="true"><path d="' + CI[n] + '"/></svg>';
    b.append(el('span', c));
    chips.append(b)
  });
  const find = round('phone', 'Find a Keeper', async () => {
    if (!d.value.trim()) {
      err.textContent = 'Describe what you need first.';
      return d.focus()
    }
    if (!await getMic()) return;
    ended = null;
    api('find', (sessionStorage.c || 'Other') + '\n' + d.value.trim())
  }, 'green');
  find.style.width = 'auto';
  theme();
  $('main').replaceChildren(el('h2', 'What help do you need?'), chips, field('Describe it', d), err, controls('', find), homeMenu(), back())
}

function helpButton(c, v) {
  const b = btn(v.help ? 'Help Request sent' : 'Create Help Request', async () => {
    const text = (v.actions || '').replace(/\s+/g, ' ').trim();
    if (!text) {
      $('err').textContent = 'Type what help is needed first.';
      return document.querySelector('#main textarea').focus()
    }
    $('err').textContent = '';
    b.disabled = true;
    b.textContent = 'Sending…';
    await api('help', text);
    if (s.helped) {
      v.help = true;
      b.textContent = 'Help Request sent'
    } else {
      b.disabled = false;
      b.textContent = 'Create Help Request';
      $('err').textContent = s.note || $('net').textContent || 'Could not send. Try again.'
    }
  }, 'ghost');
  b.disabled = !!v.help;
  return b
}

function report(c) {
  const f = {},
    v = draft[c.id] = draft[c.id] || {},
    kids = [el('div', c.desc + '\nCall length: ' + c.duration + ' s', 'card')],
    err = el('p');
  err.id = 'err';
  err.setAttribute('role', 'alert');
  const keep = (k, x, p = 'value') => {
    if (k in v) x[p] = v[k];
    x.oninput = () => v[k] = x[p];
    f[k] = x;
    return x
  };
  const sel = el('select');
  C.forEach((x, i) => {
    const o = el('option', x);
    o.value = i;
    sel.append(o)
  });
  kids.push(field('How did it end?', keep('status', sel)));
  const act = el('textarea');
  act.maxLength = 120;
  kids.push(field('What did you do, or what help is needed?', keep('actions', act)));
  const one = x => x.value.trim().replace(/\n/g, ' ');
  const send = btn('Submit report', async () => {
    if (!one(f.actions)) {
      err.textContent = 'Write what you did first.';
      return
    }
    const id = c.id;
    send.disabled = true;
    send.textContent = 'Sending…';
    err.textContent = '';
    await api('report', [sel.value, +(+sel.value > 1), +!!v.help, c.desc.replace(/\s+/g, ' ').slice(0, 120), one(f.actions), C[sel.value]].join('\n'));
    if (s.owed && s.owed.id === id) {
      send.disabled = false;
      send.textContent = 'Submit report';
      err.textContent = $('net').textContent || 'Report was not saved. Try again.'
    }
  }, 'green');
  kids.push(err, send, helpButton(c, v));
  screen('care', 'Call report', ...kids)
}
const CI = ['M9 3h6v6h6v6h-6v6H9v-6H3V9h6z', 'M12 3s6 6.5 6 11a6 6 0 0 1-12 0c0-4.5 6-11 6-11z', 'M6 3v6a2 2 0 0 0 4 0V3M8 3v18M18 21V3c-2.5 1-4 4-4 8v3h4', 'M3 12a9 9 0 1 0 18 0 9 9 0 1 0-18 0M8 12a4 4 0 1 0 8 0 4 4 0 1 0-8 0M5.6 5.6l3.6 3.6M14.8 14.8l3.6 3.6M18.4 5.6l-3.6 3.6M9.2 14.8l-3.6 3.6', 'M3 11l9-8 9 8M5 10v11h14V10M10 21v-6h4v6', 'M12 3 2 20h20zM12 10v4M12 17v.5', 'M5 12h.01M12 12h.01M19 12h.01'];
const info = rows => {
  const l = el('dl');
  rows.forEach(([k, v]) => {
    const d = el('div', null, 'row');
    d.append(el('dt', k), el('dd', v));
    l.append(d)
  });
  return l
};
const note = (t, label) => {
  const d = el('div', null, 'note');
  if (label) d.append(el('small', label));
  d.append(t || '—');
  return d
};
let histSig = null;

function hist() {
  const sig = JSON.stringify([past, s.me]);
  if (sig === histSig) return;
  histSig = sig;
  const open = new Set([...$('hist').querySelectorAll('details[open]')].map(x => x.dataset.id));
  const items = past.map(c => {
    const x = el('details', null, c.state >= 4 ? 'miss' : ''),
      sum = el('summary'),
      nm = el('span', null, 'nm'),
      tm = el('span', null, 'tm');
    x.dataset.id = c.id;
    x.open = open.has(String(c.id));
    const when = c.when ? new Date(c.when * 1000) : null,
      state = N[c.state].replace(/^./, x => x.toUpperCase()),
      length = c.duration < 60 ? c.duration + ' s' : Math.floor(c.duration / 60) + ' min ' + c.duration % 60 + ' s';
    const ic = el('span', null, 'ic');
    ic.innerHTML = '<svg viewBox="0 0 24 24" aria-hidden="true"><path d="' + CI[Math.max(0, CATS.indexOf(c.cat))] + '"/></svg>';
    nm.append(el('b', c.caller + ' → ' + (c.keeper || 'No Keeper')), el('small', c.cat + ' · ' + state));
    tm.append(el('div', when ? when.toLocaleTimeString([], {
      hour: 'numeric',
      minute: '2-digit'
    }) : ''), el('div', length));
    sum.append(ic, nm, tm);
    const body = el('div', null, 'body');
    body.append(el('h3', 'Call'), info([
      ['Caller', c.caller],
      ['Keeper', c.keeper || 'No Keeper'],
      ['Type', c.cat],
      ['Result', state],
      ['Date', when ? when.toLocaleDateString([], {
        day: 'numeric',
        month: 'short',
        year: 'numeric'
      }) : '—'],
      ['Duration', length]
    ]), el('h3', 'Description'), note(c.desc));
    if (c.reported) {
      const rows = [
        ['Status', C[c.status]],
        ['More help', c.more ? 'Yes' : 'No']
      ];
      if (c.helpMade) rows.push(['Help Request', 'Sent']);
      body.append(el('h3', 'Keeper report'), info(rows), note(c.actions, 'What was done'));
      if (c.asked && c.asked !== c.desc.replace(/\s+/g, ' ').slice(0, 120)) body.append(note(c.asked, 'Help asked for'));
      if (c.outcome && c.outcome !== C[c.status]) body.append(note(c.outcome, 'Situation'))
    }
    x.append(sum, body);
    return x
  });
  $('hist').replaceChildren(el('h2', 'Recents'), ...(items.length ? items : [el('p', 'No calls yet.', 'hint')]))
}
hist();
setInterval(() => {
  const t = $('timer');
  const from = since || seek;
  if (t && from) {
    const x = new Date(Date.now() - from).toISOString();
    t.textContent = x.slice(Date.now() - from < 36e5 ? 14 : 11, 19)
  }
}, 500);
screen('think', 'Connecting…');
(async function loop() {
  await api('poll');
  setTimeout(loop, 1200)
})();
  </script>
</html>
)CALL";

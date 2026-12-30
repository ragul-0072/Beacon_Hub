// Beacon web app served by Beacon.ino
// Works offline with no internet.
#pragma once

static const char PAGE_HTML[] PROGMEM = R"RN(<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
  <meta name="theme-color" content="#ffffff">
  <link rel="icon" type="image/png" href="/beacon-icon.png">
  <link rel="apple-touch-icon" href="/beacon-icon.png">
  <title>Beacon</title>
  <style>
:root {
  --gray-900: #0F172A;
  --gray-700: #334155;
  --gray-500: #64748B;
  --gray-400: #94A3B8;
  --gray-300: #CBD5E1;
  --gray-200: #E2E8F0;
  --gray-100: #F1F5F9;
  --bg: #f4f7fa;
  --p1: #fff;
  --p2: var(--gray-100);
  --ln: var(--gray-200);
  --tx: var(--gray-900);
  --mu: var(--gray-500);
  --ac: #0a7f9e;
  --acs: #e2f3f8;
  --rd: #c53a44;
  --rds: #fdecee;
  --am: #9a6700;
  --ams: #fff4d6;
  --gn: #16794a;
  --gns: #e3f5ec;
  --r: 18px;
  --sh: 0 1px 2px rgba(20,36,51,.05),0 6px 20px rgba(20,36,51,.06);
}

* {
  box-sizing: border-box;
  margin: 0;
  -webkit-tap-highlight-color: transparent;
}

html,
body {
  height: 100%;
}

body {
  background: var(--bg);
  color: var(--tx);
  font: 16px/1.5 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;
  -webkit-text-size-adjust: 100%;
}

button,
input,
select,
textarea {
  font: inherit;
  color: inherit;
}

button {
  min-height: 44px;
  touch-action: manipulation;
  cursor: pointer;
}

[hidden] {
  display: none!important;
}

svg.ic {
  width: 22px;
  height: 22px;
  fill: none;
  stroke: currentColor;
  stroke-width: 1.8;
  stroke-linecap: round;
  stroke-linejoin: round;
  flex: none;
}

:focus-visible {
  outline: 3px solid rgba(10,127,158,.4);
  outline-offset: 2px;
}

/* join screen */
.screen {
  position: relative;
  min-height: 100%;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 12px;
  padding: 20px 20px 56px;
  background: radial-gradient(900px 420px at 50% -10%,#d6eef6 0,transparent 70%),var(--bg);
}

.box {
  width: 100%;
  max-width: 400px;
  background: var(--p1);
  border: 1px solid var(--ln);
  border-radius: 26px;
  padding: clamp(22px,6vw,32px);
  box-shadow: var(--sh);
  animation: rise .4s both;
}

.logo {
  width: 64px;
  height: 64px;
  border-radius: 20px;
  background: #fff;
  border: 1px solid var(--ln);
  overflow: hidden;
  display: flex;
  align-items: center;
  justify-content: center;
  box-shadow: 0 8px 20px rgba(10,127,158,.16);
}

.logo .brand-icon {
  width: 100%;
  height: 100%;
  display: block;
  object-fit: cover;
}

.logo svg {
  width: 36px;
  height: 36px;
}

.logo .logo-fallback {
  fill: none;
  stroke: var(--ac);
  stroke-width: 4;
  stroke-linecap: round;
}

h1 {
  font-size: 28px;
  letter-spacing: .08em;
  margin-top: 18px;
  line-height: 1.1;
}

.sub {
  color: var(--mu);
  font-size: 15px;
  margin: 6px 0 20px;
}

label {
  display: block;
  font-size: 13px;
  font-weight: 600;
  color: var(--mu);
  margin: 14px 0 6px;
}

input,
select,
textarea {
  width: 100%;
  background: #f8fafb;
  border: 1.5px solid var(--ln);
  border-radius: 14px;
  padding: 12px 14px;
  min-height: 48px;
  outline: none;
  transition: border-color .15s,box-shadow .15s,background .15s;
}

input::placeholder,
textarea::placeholder {
  color: var(--gray-400);
}

input:focus,
select:focus,
textarea:focus {
  border-color: var(--ac);
  background: #fff;
  box-shadow: 0 0 0 4px rgba(10,127,158,.12);
}

textarea {
  resize: none;
  height: 84px;
}

.btn {
  width: 100%;
  margin-top: 16px;
  padding: 13px;
  min-height: 50px;
  border: 0;
  border-radius: 14px;
  background: var(--ac);
  color: #fff;
  font-weight: 700;
  letter-spacing: .01em;
  box-shadow: 0 6px 16px rgba(10,127,158,.25);
  transition: transform .12s,opacity .15s;
}

.btn:active {
  transform: scale(.98);
}

.btn.red {
  background: var(--rd);
  box-shadow: 0 6px 16px rgba(197,58,68,.25);
}

.btn.ghost {
  background: var(--p2);
  color: var(--tx);
  box-shadow: none;
  border: 1px solid var(--ln);
}

.btn:disabled,
.btn.ghost:disabled {
  opacity: 1;
  box-shadow: none;
  background: var(--gray-300);
  color: var(--gray-500);
}

.err {
  color: #b4232b;
  font-size: 14px;
  min-height: 20px;
  margin-top: 8px;
}

.fine {
  color: var(--mu);
  font-size: 13px;
  margin-top: 14px;
  display: flex;
  align-items: center;
  gap: 8px;
}

.join-status {
  position: absolute;
  left: 50%;
  bottom: max(14px,env(safe-area-inset-bottom));
  transform: translateX(-50%);
  width: 100%;
  max-width: 400px;
  padding: 0 28px;
}

.join-status .fine {
  margin: 0;
}

.fine::before {
  content: "";
  width: 8px;
  height: 8px;
  border-radius: 50%;
  background: var(--am);
  flex: none;
}

.fine.ok::before {
  background: var(--gn);
}

.join-brand {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
  margin-bottom: 18px;
}

.join-brand .logo {
  width: 58px;
  height: 58px;
  flex: none;
  border-radius: 17px;
}

.join-brand h1 {
  margin: 0;
  flex: 1;
  font-size: 27px;
  letter-spacing: .04em;
}

.join-mascot {
  display: block;
  width: 84px;
  height: 92px;
  flex: none;
  overflow: visible;
  animation: mascot-bob 2.8s ease-in-out infinite;
  transform-origin: 50% 85%;
}

.join-mascot .mascot-arm {
  transform-box: fill-box;
  transform-origin: 50% 15%;
  animation: mascot-wave 2.8s ease-in-out infinite;
}

.join-mascot .mascot-ray {
  transform-box: fill-box;
  transform-origin: center;
  animation: mascot-ray 1.8s ease-in-out infinite;
}

.join-mascot .mascot-ray.r2 {
  animation-delay: .3s;
}

.join-mascot .mascot-eye {
  animation: mascot-blink 4.5s infinite;
}

.join-actions {
  display: grid;
  justify-items: center;
  gap: 9px;
  margin-top: 12px;
}

#jbtn,
#nreq-start {
  width: min(100%,260px);
  min-height: 43px;
  margin: 0;
  padding: 8px 18px;
  border-radius: 999px;
  font-size: 14px;
  box-shadow: none;
}

.join-actions .btn.ghost {
  background: #f8fbfd;
}

.emergency-mini {
  display: flex;
  width: max-content;
  align-items: center;
  justify-content: center;
  gap: 6px;
  min-height: 34px;
  margin: 18px auto 0;
  padding: 4px 13px;
  border: 1.5px solid #ef5a62;
  border-radius: 999px;
  background: #fff5f5;
  color: #d52f39;
  font-size: 13px;
  font-weight: 750;
  text-decoration: none;
}

.emergency-mini:active {
  transform: scale(.97);
}

/* app layout */
#app {
  height: 100dvh;
  display: flex;
  flex-direction: column;
  position: relative;
}

header {
  display: flex;
  align-items: center;
  gap: 12px;
  padding: 10px 16px;
  padding-top: max(10px,env(safe-area-inset-top));
  background: rgba(255,255,255,.9);
  backdrop-filter: blur(12px);
  -webkit-backdrop-filter: blur(12px);
  border-bottom: 1px solid var(--ln);
  z-index: 5;
}

header .logo {
  width: 38px;
  height: 38px;
  border-radius: 12px;
  box-shadow: none;
}

header .logo svg {
  width: 22px;
  height: 22px;
}

header .t {
  flex: 1;
  min-width: 0;
}

header b {
  letter-spacing: .1em;
  font-size: 15px;
}

header small {
  display: block;
  color: var(--mu);
  font-size: 12px;
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}

#kwrap {
  position: relative;
  flex: none;
}

#kphone {
  display: flex;
  align-items: center;
  justify-content: center;
  width: 32px;
  height: 32px;
  min-height: 32px;
  margin: 0;
  padding: 0;
  border: 1px solid #BFE3F2;
  border-radius: 6px;
  background: #fff;
  font-size: 15px;
  cursor: pointer;
}

#kbubble {
  position: absolute;
  top: calc(100% + 14px);
  right: -8px;
  width: max-content;
  max-width: 220px;
  margin: 0;
  padding: 10px 14px;
  border: 0;
  border-radius: 16px;
  background: #0B1F2A;
  color: #fff;
  font-family: inherit;
  font-size: 13px;
  line-height: 1.4;
  text-align: left;
  box-shadow: 0 10px 26px rgba(11,31,42,.3);
  cursor: pointer;
  animation: kfloat 2.4s ease-in-out infinite,kbye 0s 6s forwards;
}

#kbubble::before {
  content: "";
  position: absolute;
  top: -6px;
  right: 18px;
  width: 12px;
  height: 12px;
  background: #0B1F2A;
  transform: rotate(45deg);
}

#kbubble span {
  color: #FF9C9C;
  font-weight: 700;
}

@keyframes kfloat {
  50% {
    transform: translateY(4px);
  }
}

@keyframes kbye {
  to {
    visibility: hidden;
  }
}

@media(prefers-reduced-motion:reduce) {
  #kbubble {
    animation: kbye 0s 6s forwards;
  }
}

.dot {
  width: 10px;
  height: 10px;
  border-radius: 50%;
  background: var(--am);
  flex: none;
}

.dot.on {
  background: var(--gn);
  box-shadow: 0 0 0 4px rgba(22,121,74,.15);
  animation: pulse 2.4s infinite;
}

.dot.off {
  background: var(--rd);
}

.pill {
  font-size: 12px;
  font-weight: 650;
  padding: 5px 11px;
  border-radius: 99px;
  background: var(--p2);
  color: var(--gray-700);
  white-space: nowrap;
}

main {
  flex: 1;
  min-height: 0;
  position: relative;
}

.page {
  position: absolute;
  inset: 0;
  display: none;
  overflow-y: auto;
  padding: 16px 16px calc(112px + env(safe-area-inset-bottom));
  scroll-padding: 16px;
  overscroll-behavior: contain;
}

.page.on {
  display: block;
  animation: fade .25s both;
}

#p-chat.on {
  display: flex;
  flex-direction: column;
  padding: 0;
}

#log {
  flex: 1;
  overflow-y: auto;
  padding: 16px;
  display: flex;
  flex-direction: column;
  gap: 10px;
}

.admin-msgs {
  display: flex;
  flex-direction: column;
  gap: 10px;
}

.msg {
  position: relative;
  max-width: 75%;
  padding: 10px 14px;
  border-radius: 18px;
  line-height: 1.45;
  animation: rise .2s both;
  box-shadow: 0 1px 2px rgba(20,36,51,.05);
  margin-bottom: 10px;
}

.msg.ot {
  align-self: flex-start;
  background: #fff;
  border: 1px solid var(--ln);
  border-bottom-left-radius: 6px;
}

.msg.me {
  align-self: flex-end;
  background: var(--ac);
  color: #fff;
  border-bottom-right-radius: 6px;
}

.msg.flagged .mh b {
  color: var(--rd)!important;
}

.mh {
  display: flex;
  gap: 12px;
  justify-content: space-between;
  font-size: 12px;
  color: var(--mu);
  margin-bottom: 2px;
}

.mh b {
  color: var(--ac);
}

.msg.me .mh,
.msg.me .mh b {
  color: rgba(255,255,255,.8);
}

.mt {
  white-space: pre-wrap;
  overflow-wrap: anywhere;
}

.msg {
  touch-action: pan-y;
}

.msg.swipe-replying {
  transform: translateX(14px);
  transition: transform .12s ease;
}

.msg.swipe-replying::before {
  content: '↩';
  position: absolute;
  left: -31px;
  top: 50%;
  transform: translateY(-50%);
  width: 25px;
  height: 25px;
  display: grid;
  place-items: center;
  border-radius: 50%;
  background: #fff;
  color: var(--ac);
  box-shadow: 0 2px 8px rgba(20,36,51,.16);
  font-size: 17px;
}

.msg-pop {
  position: fixed;
  z-index: 30;
  display: flex;
  flex-direction: column;
  gap: 7px;
  min-width: 235px;
  max-width: min(330px,calc(100vw - 24px));
  padding: 8px;
  background: #fff;
  color: var(--tx);
  border: 1px solid var(--ln);
  border-radius: 18px;
  box-shadow: 0 8px 26px rgba(20,36,51,.2);
  animation: rise .14s both;
}

.msg-pop-reactions {
  display: flex;
  justify-content: space-between;
  gap: 2px;
}

.msg-pop button {
  min-height: 36px;
  padding: 3px 9px;
  border: 0;
  border-radius: 12px;
  background: transparent;
  color: var(--tx);
  font-size: 17px;
}

.msg-pop button:active {
  background: var(--p2);
}

.msg-pop-custom {
  width: 100%;
  min-height: 40px;
  padding: 5px 10px;
  border: 1px solid var(--ln);
  border-radius: 12px;
  background: #fff;
  font-size: 15px;
}

.msg-pop-menu {
  border-top: 1px solid var(--ln);
  padding-top: 5px;
}

.msg-pop-menu button {
  width: 100%;
  text-align: left;
  font-size: 13px;
  font-weight: 650;
}

.reacts {
  position: absolute;
  left: 10px;
  bottom: -13px;
  display: flex;
  gap: 4px;
  z-index: 1;
}

.reacts span {
  font-size: 12px;
  padding: 2px 8px;
  border-radius: 999px;
  background: #fff;
  color: var(--tx);
  border: 1px solid var(--ln);
  box-shadow: 0 1px 4px rgba(20,36,51,.12);
}

.reply-quote {
  display: grid;
  gap: 2px;
  width: 100%;
  min-height: 0;
  margin: 0 0 7px;
  padding: 6px 9px;
  border: 0;
  border-left: 3px solid var(--ac);
  border-radius: 7px;
  background: rgba(15,23,42,.06);
  cursor: pointer;
  max-width: 100%;
  text-align: left;
  font: inherit;
}

.msg.me .reply-quote {
  background: rgba(255,255,255,.14);
  border-left-color: #fff;
}

.reply-quote b {
  font-size: 12px;
  color: var(--ac);
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}

.msg.me .reply-quote b {
  color: #fff;
}

.reply-quote span {
  font-size: 12px;
  line-height: 1.35;
  color: var(--mu);
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}

.msg.me .reply-quote span {
  color: rgba(255,255,255,.82);
}

.msg.reply-target {
  outline: 3px solid rgba(10,127,158,.35);
  outline-offset: 2px;
}

.sys {
  align-self: center;
  color: var(--mu);
  font-size: 12px;
  background: var(--p2);
  padding: 3px 12px;
  border-radius: 99px;
}

#composer {
  display: block;
  margin: 0 14px calc(92px + env(safe-area-inset-bottom));
  padding: 6px;
  background: #fff;
  border: 1px solid var(--ln);
  border-radius: 20px;
  box-shadow: var(--sh);
}

.composer-row {
  display: flex;
  gap: 8px;
  align-items: center;
  padding-left: 2px;
}

#composer input {
  flex: 1;
  min-width: 0;
  border: 0;
  background: transparent;
  box-shadow: none;
  min-height: 44px;
  padding: 0 10px;
}

#composer input:focus {
  box-shadow: none;
  background: transparent;
}

#composer.suspended {
  border-color: var(--rd);
  box-shadow: 0 0 0 3px var(--rds);
}

#composer .btn {
  width: auto;
  margin: 0;
  min-height: 44px;
  min-width: 76px;
  padding: 0 20px;
  border-radius: 99px;
  box-shadow: none;
}

.chat-count {
  padding: 0 10px 1px;
  text-align: right;
  color: var(--gray-400);
  font-size: 10px;
  line-height: 1.2;
  user-select: none;
}

#replyPreview {
  display: flex;
  align-items: center;
  gap: 10px;
  padding: 8px 10px 7px;
  margin: 0 0 3px;
  border-bottom: 1px solid var(--ln);
}

#replyPreview[hidden] {
  display: none;
}

#replyPreview .reply-preview-copy {
  display: grid;
  gap: 2px;
  min-width: 0;
  flex: 1;
  border-left: 3px solid var(--ac);
  padding-left: 9px;
}

#replyPreview b {
  font-size: 12px;
  color: var(--ac);
}

#replyPreview span {
  font-size: 12px;
  color: var(--mu);
  white-space: nowrap;
  overflow: hidden;
  text-overflow: ellipsis;
}

#replyCancel {
  width: 34px;
  min-width: 34px;
  height: 34px;
  min-height: 34px;
  padding: 0;
  border: 0;
  border-radius: 50%;
  background: transparent;
  color: var(--mu);
  font-size: 22px;
  line-height: 1;
}

/* bottom navigation */
.pill-nav {
  position: fixed;
  bottom: 14px;
  left: 50%;
  transform: translateX(-50%);
  width: fit-content;
  max-width: calc(100% - 24px);
  height: 64px;
  padding: 6px;
  box-sizing: border-box;
  background: #0B1F2A;
  border-radius: 999px;
  display: flex;
  align-items: center;
  gap: 2px;
  box-shadow: 0 12px 32px rgba(11,31,42,.28);
  z-index: 1000;
}

.pill-nav button {
  position: relative;
  flex: none;
  height: 52px;
  min-width: 48px;
  margin: 0;
  padding: 0 12px;
  border: none;
  background: transparent;
  border-radius: 999px;
  display: flex;
  flex-direction: row;
  align-items: center;
  justify-content: center;
  color: #A8B6C3;
  font: inherit;
  cursor: pointer;
  transition: all .35s ease;
  -webkit-tap-highlight-color: transparent;
}

.pill-nav .ic {
  width: 23px;
  height: 23px;
  flex: none;
  fill: none;
  stroke: currentColor;
  stroke-width: 2;
  stroke-linecap: round;
  stroke-linejoin: round;
}

.pill-nav .lb {
  display: none;
  font-size: 14px;
  font-weight: 700;
  color: #fff;
  white-space: nowrap;
}

.pill-nav button.active {
  background: #0E7C9B;
  color: #fff;
  padding: 0 16px;
  gap: 7px;
}

.pill-nav button.active .lb {
  display: inline;
}

.pill-nav button:focus-visible {
  outline: 2px solid #fff;
  outline-offset: -4px;
}

.pill-nav .bd {
  position: absolute;
  top: 4px;
  right: 2px;
  min-width: 16px;
  height: 16px;
  padding: 0 4px;
  border-radius: 9px;
  background: #c53a44;
  color: #fff;
  font-size: 10px;
  font-weight: 700;
  line-height: 16px;
  text-align: center;
}

@media(max-width:359px) {
  .pill-nav button {
    min-width: 40px;
    padding: 0 8px;
  }

  .pill-nav button.active {
    padding: 0 10px;
  }
}

.bd {
  position: absolute;
  top: 0;
  right: 0;
  min-width: 18px;
  height: 18px;
  border-radius: 9px;
  background: var(--rd);
  color: #fff;
  font-size: 10px;
  font-weight: 700;
  line-height: 18px;
  text-align: center;
  padding: 0 5px;
  border: 2px solid var(--gray-900);
  box-sizing: content-box;
}

/* shared components */
.seg {
  display: flex;
  gap: 4px;
  padding: 4px;
  background: var(--p2);
  border-radius: 14px;
  margin-bottom: 14px;
}

.seg button {
  flex: 1;
  min-height: 40px;
  border: 0;
  border-radius: 11px;
  background: none;
  color: var(--mu);
  font-weight: 650;
  display: flex;
  align-items: center;
  justify-content: center;
  gap: 6px;
  transition: background .2s,color .2s;
}

.seg button.on {
  background: #fff;
  color: var(--tx);
  box-shadow: 0 1px 4px rgba(20,36,51,.12);
}

#ad>.seg {
  overflow-x: auto;
  justify-content: flex-start;
}

#ad>.seg button {
  flex: 0 0 auto;
  padding: 0 12px;
  white-space: nowrap;
}

.cnt {
  background: var(--rd);
  color: #fff;
  border-radius: 99px;
  font-size: 11px;
  padding: 1px 7px;
  line-height: 18px;
}

.panel {
  background: var(--p1);
  border: 1px solid var(--ln);
  border-radius: var(--r);
  padding: 18px;
  margin-bottom: 14px;
  box-shadow: var(--sh);
}

.panel h2 {
  font-size: 18px;
  margin-bottom: 4px;
}

.issue-form {
  max-width: 680px;
  margin: 0 auto 14px;
}

.issue-form input,
.issue-form select,
.issue-form textarea {
  background: #fff;
}

.issue-form .note {
  margin-top: 8px;
}

.issue-privacy {
  padding: 9px 11px;
  background: var(--gray-100);
  border-radius: 12px;
  font-size: 12px;
}

.issue-tags {
  display: flex;
  align-items: center;
  gap: 8px;
  flex-wrap: wrap;
}

.help-admin-note {
  padding: 0 4px 10px;
}

.admin-queue-tools {
  display: grid;
  gap: 8px;
  margin: 0 0 14px;
}

.queue-filters {
  margin: 0;
  overflow-x: auto;
}

.queue-filters button {
  white-space: nowrap;
  padding: 0 8px;
  font-size: 13px;
}

.queue-search {
  min-height: 44px;
  background: #fff;
}

.admin-queue-actions {
  display: flex;
  gap: 8px;
  flex-wrap: wrap;
}

.issue-resolution {
  margin-top: 10px;
  padding: 10px 12px;
  border-radius: 12px;
  background: var(--gns);
  color: var(--gray-700);
  font-size: 13px;
  white-space: pre-wrap;
  overflow-wrap: anywhere;
}

.note {
  color: var(--mu);
  font-size: 14px;
  line-height: 1.5;
}

.callout {
  background: var(--rds);
  color: #7d1f27;
  border-radius: 12px;
  padding: 10px 12px;
  font-size: 13px;
  line-height: 1.45;
  margin-bottom: 6px;
}

.sec {
  font-size: 12px;
  font-weight: 700;
  color: var(--mu);
  text-transform: uppercase;
  letter-spacing: .07em;
  margin: 22px 0 8px;
}

.sec.first {
  margin-top: 12px;
}

.req {
  color: var(--rd);
}

.fld label {
  margin: 0 0 6px;
}

.g2 {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 10px;
}

.fld+.fld {
  margin-top: 10px;
}

.g2 .fld+.fld {
  margin-top: 0;
}

.chips {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
}

.chip {
  min-height: 40px;
  padding: 0 15px;
  border-radius: 99px;
  border: 1.5px solid var(--ln);
  background: #fff;
  font-size: 14px;
  font-weight: 600;
  color: var(--tx);
  transition: all .15s;
}

.chip.on {
  border-color: var(--ac);
  background: var(--acs);
  color: var(--ac);
}

.chips.red .chip.on {
  border-color: var(--rd);
  background: var(--rds);
  color: var(--rd);
}

.row {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  margin-bottom: 12px;
}

.rowl {
  font-size: 13px;
  font-weight: 600;
  color: var(--mu);
}

.step {
  display: flex;
  align-items: center;
  gap: 4px;
}

.step button {
  width: 44px;
  height: 44px;
  border-radius: 50%;
  border: 1.5px solid var(--ln);
  background: #fff;
  font-size: 22px;
  line-height: 1;
  font-weight: 600;
  color: var(--ac);
}

.step button:active {
  background: var(--acs);
}

.step b {
  min-width: 40px;
  text-align: center;
  font-size: 20px;
}

.cn {
  font-size: 12px;
  color: var(--mu);
  text-align: right;
  margin-top: 8px;
  min-height: 16px;
}

.cn.over {
  color: var(--rd);
  font-weight: 700;
}

.page#p-sos,
.page#p-issue {
  background: #EEF6F8;
  padding-bottom: calc(120px + env(safe-area-inset-bottom));
}

#p-sos .panel,
#p-sos .card,
#p-issue .panel,
#p-issue .card {
  padding: 20px;
  border: 1px solid #E2E8F0;
  border-radius: 24px;
  background: #fff;
  box-shadow: 0 4px 18px rgba(15,23,42,.045);
}

#p-sos input,
#p-sos textarea,
#p-issue input,
#p-issue textarea {
  width: 100%;
  height: 54px;
  min-height: 54px;
  padding: 0 16px;
  border: 1.5px solid #E2E8F0;
  border-radius: 16px;
  background: #F8FAFC;
  color: var(--gray-900);
  font-size: 16px;
}

#p-sos textarea,
#p-issue textarea {
  height: 132px;
  min-height: 132px;
  padding: 14px 16px 34px;
  resize: vertical;
}

#p-sos input:focus,
#p-sos textarea:focus,
#p-issue input:focus,
#p-issue textarea:focus {
  border-color: #0E7C9B;
  background: #fff;
  box-shadow: 0 0 0 4px rgba(14,124,155,.12);
}

#p-sos label,
#p-issue label {
  margin: 0 0 7px;
  color: var(--gray-900);
  font-size: 14px;
  font-weight: 650;
}

#p-sos .fld+.fld,
#p-issue .fld+.fld {
  margin-top: 16px;
}

#p-sos .g2 .fld+.fld,
#p-issue .g2 .fld+.fld {
  margin-top: 0;
}

#p-sos .g2,
#p-issue .g2 {
  gap: 16px;
}

#p-sos .sec,
#p-issue .sec {
  margin: 18px 0 8px;
  color: #64748B;
  font-size: 12px;
  letter-spacing: 1px;
}

#p-sos .seg,
#p-issue .seg {
  height: 52px;
  padding: 4px;
  border-radius: 16px;
  background: #E2E8F0;
}

#p-sos .seg button,
#p-issue .seg button {
  height: 44px;
  min-height: 44px;
  border-radius: 12px;
  color: #64748B;
}

#p-sos .seg button.on,
#p-issue .seg button.on {
  background: #fff;
  color: #0F172A;
  box-shadow: 0 2px 8px rgba(15,23,42,.08);
}

#p-sos .chips,
#p-issue .chips {
  gap: 8px;
}

#p-sos .chip,
#p-issue .chip {
  min-height: 42px;
  padding: 0 14px;
  border-radius: 999px;
}

#p-sos .help-type-chips .chip.on {
  border-color: #DC2626;
  background: #FEE2E2;
  color: #DC2626;
}

#p-issue .issue-type-chips .chip.on {
  border-color: #0E7C9B;
  background: #E0F2F6;
  color: #0E7C9B;
}

#p-issue .urgency-chip.low {
  border-color: #CBD5E1;
  background: #F1F5F9;
  color: #64748B;
}

#p-issue .urgency-chip.medium {
  border-color: #FACC15;
  background: #FEF9C3;
  color: #854D0E;
}

#p-issue .urgency-chip.high {
  border-color: #FCA5A5;
  background: #FEE2E2;
  color: #DC2626;
}

#p-issue .urgency-chip.low.on {
  border-color: #94A3B8;
  background: #E2E8F0;
  color: #334155;
}

#p-issue .urgency-chip.medium.on {
  border-color: #EAB308;
  background: #FACC15;
  color: #713F12;
}

#p-issue .urgency-chip.high.on {
  border-color: #DC2626;
  background: #DC2626;
  color: #fff;
}

#p-issue .urgency-badge.b2 {
  background: #F1F5F9;
  color: #64748B;
}

/* Becko moods */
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
  width: 112px;
  height: 122px;
  animation: becko-panic .32s linear infinite;
}

.becko.panic .mascot-ray {
  stroke: #e0343f;
  animation-duration: .5s;
}

.becko.panic .sweat {
  animation: becko-sweat .8s ease-in infinite;
}

.becko-note {
  display: flex;
  align-items: center;
  gap: 10px;
}

.becko-note .becko {
  width: 52px;
  height: 57px;
  margin: 0;
}

.empty .becko {
  margin-bottom: 10px;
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

@media(max-height:600px) {
  .becko.panic {
    width: 76px;
    height: 83px;
  }
}

/* announcements: red emergency, green general */
.btn.green {
  background: #16794a;
  color: #fff;
}

#alert.general {
  background: linear-gradient(180deg,#d8f5e3,#fff 78%);
}

#alert.general h2 {
  color: #16794a;
}

#alert.general .btn {
  background: #16794a;
}

#alert:not(.general) .btn {
  background: #c81e32;
}

.becko.happy {
  width: 112px;
  height: 122px;
}

.becko.happy .mascot-ray {
  stroke: #22a565;
}

.card.ann {
  border-left-color: #c81e32;
}

.card.ann.general {
  border-left-color: #16794a;
}

/* admin dashboard */
#ad .adm-nav {
  display: grid;
  grid-template-columns: repeat(4,1fr);
  gap: 6px;
  margin-bottom: 18px;
}

.adm-nav button {
  position: relative;
  min-width: 0;
  min-height: 62px;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 5px;
  padding: 8px 2px;
  border: 1px solid #E2E8F0;
  border-radius: 16px;
  background: #fff;
  color: #64748B;
  font-size: 12px;
  font-weight: 650;
  transition: background .2s,color .2s,border-color .2s;
}

.adm-nav svg {
  width: 21px;
  height: 21px;
  fill: none;
  stroke: currentColor;
  stroke-width: 2;
  stroke-linecap: round;
  stroke-linejoin: round;
}

.adm-nav button.on {
  background: #0E7C9B;
  border-color: #0E7C9B;
  color: #fff;
}

.adm-nav .n {
  position: absolute;
  top: 4px;
  right: 5px;
  min-width: 18px;
  height: 18px;
  padding: 0 5px;
  border-radius: 9px;
  background: #c53a44;
  color: #fff;
  font-size: 11px;
  font-style: normal;
  line-height: 18px;
}

.adm-nav .n[hidden] {
  display: none;
}

@media(min-width:640px) {
  #ad .adm-nav {
    grid-template-columns: repeat(8,1fr);
  }
}

.adm-head {
  margin-bottom: 14px;
}

.adm-head h2 {
  font-size: 22px;
  margin-bottom: 2px;
}

.adm-head .note {
  margin: 0;
}

#ad .panel {
  margin-bottom: 12px;
  padding: 16px;
  border-radius: 18px;
}

#ad .panel h3 {
  font-size: 15px;
  margin: 0 0 10px;
}

#ad .adm-stats {
  margin-bottom: 12px;
}

.adm-stats .stat {
  text-align: left;
  background: #fff;
  border: 1px solid #E2E8F0;
  border-left: 4px solid #0E7C9B;
  font: inherit;
}

.adm-stats .stat.hot {
  border-left-color: #c53a44;
}

.adm-stats .stat b {
  font-size: 28px;
}

#ad>.btn {
  margin: 0 0 12px;
}

.adm-kv {
  margin: 0;
}

.adm-kv div {
  display: flex;
  justify-content: space-between;
  gap: 12px;
  padding: 9px 0;
  border-bottom: 1px solid #EEF2F6;
  font-size: 14px;
}

.adm-kv div:last-child {
  border: 0;
}

.adm-kv dt {
  color: #64748B;
}

.adm-kv dd {
  margin: 0;
  font-weight: 700;
  text-align: right;
}

#ad .admin-queue-tools {
  padding: 10px;
  background: #fff;
  border: 1px solid #E2E8F0;
  border-radius: 18px;
}

#ad .card {
  margin-bottom: 10px;
  border-radius: 16px;
  box-shadow: 0 2px 10px rgba(15,23,42,.05);
}

#ad .act {
  display: grid;
  grid-template-columns: repeat(auto-fit,minmax(130px,1fr));
  gap: 8px;
  margin-top: 12px;
  padding-top: 12px;
  border-top: 1px solid #EEF2F6;
}

#ad .act .sm {
  min-height: 44px;
  border-radius: 12px;
}

#ad .adm-danger {
  color: #b4232f;
}

#ad .rp dl {
  margin: 10px 0 0;
}

#ad .rp dl div {
  display: flex;
  justify-content: space-between;
  gap: 16px;
  padding: 6px 0;
  border-bottom: 1px solid #EEF2F6;
}

#ad .rp dt {
  color: #64748b;
}

#ad .rp dd {
  margin: 0;
  min-width: 0;
  font-weight: 600;
  text-align: right;
  overflow-wrap: anywhere;
}

#ad .rp .why {
  margin-top: 10px;
  padding: 10px 12px;
  border-radius: 12px;
  background: #F4F7FA;
  white-space: pre-wrap;
  overflow-wrap: anywhere;
}

#ad .rp .act {
  grid-template-columns: 1fr 1fr;
}

#ad .rp .act .sm {
  margin: 0;
  padding: 8px;
}

#ad .rp .act .wide {
  grid-column: 1/-1;
  background: #b4232f;
  border-color: #b4232f;
  color: #fff;
}

.adm-send {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 8px;
  margin-top: 10px;
}

.adm-send .btn {
  margin: 0;
  padding-left: 6px;
  padding-right: 6px;
}

#ad textarea {
  min-height: 110px;
}

.adm-login {
  max-width: 420px;
  margin: 0 auto;
  text-align: center;
}

.adm-login label {
  display: block;
  text-align: left;
}

/* help and issue form steps */
#helpNew .panel.steps,
#if-issue .panel.steps {
  padding: 0;
  background: none;
  border: 0;
  box-shadow: none;
}

.steps .fcard {
  margin-bottom: 12px;
  padding: 18px 16px;
  background: #fff;
  border: 1px solid #E2E8F0;
  border-radius: 20px;
  box-shadow: 0 4px 16px rgba(15,23,42,.05);
  transition: border-color .2s,box-shadow .2s;
}

.steps .fcard:focus-within {
  border-color: #0E7C9B;
  box-shadow: 0 8px 24px rgba(14,124,155,.14);
}

.steps .fhead {
  display: flex;
  align-items: center;
  gap: 10px;
  margin: 0 0 14px;
  font-size: 16px;
}

.steps .fhead i {
  display: grid;
  place-items: center;
  flex: none;
  width: 28px;
  height: 28px;
  border-radius: 50%;
  background: #0E7C9B;
  color: #fff;
  font-size: 13px;
  font-style: normal;
}

#helpNew .steps .fcard .sec.first {
  margin: 0 0 8px;
  font-size: 14px;
}

.steps .fcard>:last-child {
  margin-bottom: 0;
}

.steps .help-type-chips,
.steps .issue-type-chips {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 8px;
}

.steps .urgency-chips {
  display: grid;
  grid-template-columns: repeat(3,1fr);
  gap: 8px;
}

.steps .chips .chip {
  min-height: 48px;
  justify-content: center;
  border-radius: 14px;
}

.steps input,
.steps textarea {
  min-height: 50px;
}

.steps textarea {
  min-height: 104px;
}

.steps>.btn {
  width: 100%;
  min-height: 56px;
  font-size: 17px;
  border-radius: 18px;
}

#if-issue .steps>h2 {
  margin: 0 4px 4px;
}

#if-issue .steps>h2+.note {
  margin: 0 4px 14px;
  border: 0;
  padding: 0;
}

/* request / offer button */
#helpFab {
  position: fixed;
  right: 16px;
  bottom: 92px;
  z-index: 9;
  display: flex;
  flex-direction: column;
  align-items: flex-end;
  gap: 10px;
}

#helpFab[hidden],
.hf-menu[hidden] {
  display: none;
}

.hf-menu {
  display: flex;
  flex-direction: column;
  align-items: flex-end;
  gap: 10px;
  animation: hf-in .18s ease;
}

.hf-menu button {
  min-height: 48px;
  padding: 0 20px;
  border: 0;
  border-radius: 16px;
  background: #fff;
  font-weight: 700;
  box-shadow: 0 8px 24px rgba(11,31,42,.2);
}

.hf-menu [data-k="S"] {
  color: #c53a44;
}

.hf-menu [data-k="R"] {
  color: #0E7C9B;
}

.hf-main {
  width: 60px;
  height: 60px;
  border: 0;
  border-radius: 18px;
  background: #DCF0F5;
  color: #0B1F2A;
  font-size: 32px;
  font-weight: 300;
  line-height: 1;
  box-shadow: 0 8px 24px rgba(11,31,42,.25);
  transition: transform .2s;
}

.hf-main[aria-expanded="true"] {
  transform: rotate(45deg);
}

@keyframes hf-in {
  from {
    opacity: 0;
    transform: translateY(8px);
  }
}

#p-sos {
  padding-bottom: 170px;
}

/* form styling */
#p-sos>*,
#p-issue>* {
  max-width: 640px;
  margin-left: auto;
  margin-right: auto;
}

#helpNew .panel,
#if-issue .panel {
  padding: clamp(18px,5vw,28px);
  box-shadow: 0 1px 2px rgba(15,23,42,.04),0 12px 32px rgba(15,23,42,.07);
}

#if-issue h2 {
  font-size: 22px;
  line-height: 1.25;
  margin-bottom: 6px;
}

#if-issue h2+.note {
  margin: 0 0 20px;
  padding-bottom: 16px;
  border-bottom: 1px solid #E2E8F0;
}

#helpNew .sec {
  color: #0F172A;
  font-size: 15px;
  font-weight: 700;
  letter-spacing: 0;
  text-transform: none;
  margin: 22px 0 10px;
}

#helpNew .sec.first {
  margin-top: 16px;
}

#helpNew .sec:not(.first) {
  padding-top: 18px;
  border-top: 1px solid #E2E8F0;
}

#p-sos input:hover,
#p-sos textarea:hover,
#p-issue input:hover,
#p-issue textarea:hover {
  border-color: #94A3B8;
}

#p-sos input:focus,
#p-sos textarea:focus,
#p-issue input:focus,
#p-issue textarea:focus {
  border-color: #0E7C9B;
}

#p-sos input[aria-invalid="true"],
#p-issue input[aria-invalid="true"] {
  border-color: #DC2626;
  box-shadow: 0 0 0 4px rgba(220,38,38,.1);
}

#helpNew .err:not(:empty),
#if-issue .err:not(:empty) {
  margin-top: 14px;
  padding: 10px 12px;
  border-radius: 12px;
  background: #FEE2E2;
}

#helpNew .chip,
#if-issue .chip,
#helpNew .btn,
#if-issue .btn,
#helpNew .step button {
  transition: transform .15s,box-shadow .15s,background-color .15s,border-color .15s,filter .15s;
}

#helpNew .btn:active,
#if-issue .btn:active,
#helpNew .chip:active,
#if-issue .chip:active {
  transform: scale(.98);
}

@media(hover:hover) {
  #helpNew .chip:hover,
  #if-issue .chip:hover {
    transform: translateY(-1px);
    box-shadow: 0 4px 10px rgba(15,23,42,.08);
  }

  #helpNew .btn:not(:disabled):hover,
  #if-issue .btn:not(:disabled):hover {
    transform: translateY(-1px);
    filter: brightness(1.06);
  }

  #helpNew .step button:hover {
    border-color: #0E7C9B;
  }
}

#p-sos .step button {
  width: 48px;
  height: 48px;
  min-height: 48px;
  border-radius: 50%;
  border-color: #E2E8F0;
  color: #0E7C9B;
}

#p-sos .btn,
#p-issue .btn {
  height: 60px;
  min-height: 60px;
  border-radius: 18px;
  font-size: 17px;
  font-weight: 700;
}

#p-sos .btn.red {
  background: #DC2626;
  box-shadow: 0 8px 18px rgba(220,38,38,.18);
}

#p-issue .btn {
  background: #0E7C9B;
  box-shadow: 0 8px 18px rgba(14,124,155,.18);
}

.issue-details-wrap {
  position: relative;
}

.issue-details-wrap textarea {
  display: block;
}

.issue-details-count {
  position: absolute;
  right: 13px;
  bottom: 10px;
  color: #64748B;
  font-size: 12px;
  line-height: 1;
  pointer-events: none;
}

.card {
  background: var(--p1);
  border: 1px solid var(--ln);
  border-left: 5px solid var(--ac);
  border-radius: var(--r);
  padding: 14px 16px;
  margin-bottom: 12px;
  box-shadow: var(--sh);
  animation: rise .25s both;
  transition: box-shadow .18s,border-color .18s;
}

.card.sos {
  border-left-color: var(--rd);
}

.card.sos.st0 {
  box-shadow: 0 0 0 3px rgba(197,58,68,.1),var(--sh);
}

.card.st1 {
  border-left-color: #d79a16;
}

.card.ann {
  border-left-color: #d79a16;
}

.card.st2 {
  opacity: .6;
  border-left-color: var(--gn);
}

.ct {
  display: flex;
  justify-content: space-between;
  gap: 8px;
  align-items: center;
}

.tag {
  font-weight: 700;
  font-size: 15px;
}

.badge {
  font-size: 12px;
  font-weight: 650;
  padding: 3px 10px;
  border-radius: 99px;
}

.b0 {
  color: var(--rd);
  background: var(--rds);
}

.b1 {
  color: var(--am);
  background: var(--ams);
}

.b2 {
  color: var(--gn);
  background: var(--gns);
}

.cd {
  margin: 8px 0;
  overflow-wrap: anywhere;
}

.cm {
  color: var(--mu);
  font-size: 13px;
  margin-top: 8px;
}

.loc {
  margin: 8px 0;
  padding: 10px 12px;
  background: var(--p2);
  border-radius: 12px;
  display: grid;
  grid-template-columns: auto 1fr;
  gap: 4px 12px;
  font-size: 14px;
}

.loc span {
  color: var(--mu);
  font-size: 12px;
  font-weight: 650;
  padding-top: 2px;
}

.loc b {
  font-weight: 600;
  overflow-wrap: anywhere;
}

.meta {
  display: flex;
  flex-wrap: wrap;
  gap: 8px;
  margin-top: 8px;
}

.mchip {
  font-size: 13px;
  font-weight: 600;
  padding: 4px 12px;
  border-radius: 99px;
  background: var(--p2);
  color: var(--gray-700);
}

a.call {
  font-size: 13px;
  font-weight: 700;
  padding: 4px 14px;
  border-radius: 99px;
  background: var(--acs);
  color: var(--ac);
  text-decoration: none;
}

.act {
  display: flex;
  gap: 8px;
  margin-top: 12px;
  flex-wrap: wrap;
}

.sm {
  padding: 8px 16px;
  border-radius: 12px;
  border: 1px solid var(--ln);
  background: var(--p2);
  font-weight: 600;
  transition: transform .12s;
}

.sm:active {
  transform: scale(.96);
}

.grid {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 10px;
}

.stat {
  background: var(--p2);
  border-radius: 14px;
  padding: 12px;
}

.stat b {
  display: block;
  font-size: 20px;
}

.stat span {
  font-size: 12px;
  color: var(--mu);
}

.stat.hot {
  background: var(--rds);
}

.stat.hot b {
  color: var(--rd);
}

.stat.cool {
  background: var(--acs);
}

.stat.cool b {
  color: var(--ac);
}

details.panel summary {
  font-weight: 700;
  cursor: pointer;
  min-height: 24px;
}

details.panel .grid {
  margin-top: 12px;
}

.empty {
  color: var(--mu);
  text-align: center;
  padding: 40px 12px;
  font-size: 15px;
}

#toast {
  position: fixed;
  left: 16px;
  right: 16px;
  bottom: calc(96px + env(safe-area-inset-bottom));
  width: fit-content;
  max-width: 420px;
  margin: 0 auto;
  background: #142433;
  color: #fff;
  padding: 12px 18px;
  border-radius: 18px;
  font-size: 14px;
  line-height: 1.45;
  text-align: center;
  overflow-wrap: anywhere;
  z-index: 1001;
  box-shadow: 0 8px 24px rgba(20,36,51,.25);
  animation: rise .2s both;
}

#adminAnnounceFab {
  position: fixed;
  right: max(18px,calc((100vw - 760px)/2 + 18px));
  bottom: calc(92px + env(safe-area-inset-bottom));
  z-index: 12;
  width: 56px;
  height: 56px;
  min-height: 56px;
  border: 0;
  border-radius: 50%;
  background: var(--ac);
  color: #fff;
  font-size: 25px;
  line-height: 1;
  box-shadow: 0 8px 22px rgba(10,127,158,.32);
  touch-action: none;
  user-select: none;
  cursor: grab;
  transition: box-shadow .2s,transform .15s;
}

#adminAnnounceFab:active {
  cursor: grabbing;
  transform: scale(.96);
}

#adminAnnounceFab[hidden] {
  display: none!important;
}

#reconnectHint {
  position: fixed;
  top: calc(58px + env(safe-area-inset-top));
  left: 50%;
  transform: translateX(-50%);
  width: min(calc(100% - 24px),736px);
  z-index: 9;
  padding: 10px 14px;
  border: 1px solid #f0d38b;
  border-radius: 14px;
  background: var(--ams);
  color: #704b00;
  font-size: 13px;
  line-height: 1.4;
  box-shadow: 0 4px 14px rgba(122,82,0,.12);
}

#modal {
  position: fixed;
  inset: 0;
  background: rgba(18,34,48,.5);
  backdrop-filter: blur(3px);
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 20px;
  z-index: 1030;
  animation: fade .2s both;
}

#modal .box {
  max-height: 90dvh;
  overflow: auto;
}

#tour {
  position: fixed;
  inset: 0;
  z-index: 1040;
  pointer-events: none;
}

.tour-spotlight {
  position: fixed;
  z-index: 1039;
  border: 2px solid #10afb6;
  border-radius: 15px;
  box-shadow: 0 0 0 9999px rgba(10,24,37,.58),0 0 0 6px rgba(16,175,182,.2);
  pointer-events: none;
  will-change: top,left,width,height;
  transition: border-radius .15s;
}

.tour-spotlight.nav-pill {
  border-radius: 999px;
}

.tour-guide {
  position: fixed;
  z-index: 1041;
  display: flex;
  align-items: center;
  gap: 8px;
  width: min(340px,calc(100vw - 24px));
  padding: 8px 10px 9px 7px;
  border: 1px solid var(--ln);
  border-radius: 20px;
  background: #fff;
  color: var(--tx);
  box-shadow: 0 12px 34px rgba(15,23,42,.25);
  pointer-events: auto;
  text-align: left;
  transition: top .22s,left .22s;
}

.tour-guide::after {
  content: "";
  position: absolute;
  left: var(--arrow-x,50%);
  width: 14px;
  height: 14px;
  background: #fff;
  border: 1px solid var(--ln);
  transform: translateX(-50%) rotate(45deg);
}

.tour-guide.above::after {
  bottom: -8px;
  border-left: 0;
  border-top: 0;
}

.tour-guide.below::after {
  top: -8px;
  border-right: 0;
  border-bottom: 0;
}

.tour-mascot {
  display: block;
  width: 66px;
  height: 74px;
  flex: none;
  overflow: visible;
  animation: mascot-bob 2.8s ease-in-out infinite;
  transform-origin: 50% 85%;
}

.tour-mascot .mascot-ray {
  transform-box: fill-box;
  transform-origin: center;
  animation: mascot-ray 1.8s ease-in-out infinite;
}

.tour-mascot .mascot-ray.r2 {
  animation-delay: .3s;
}

.tour-mascot .mascot-eye {
  animation: mascot-blink 4.5s infinite;
}

.tour-guide-body {
  position: relative;
  z-index: 1;
  flex: 1;
  min-width: 0;
}

.tour-kicker {
  color: var(--ac);
  font-size: 10px;
  font-weight: 750;
  letter-spacing: .08em;
  text-transform: uppercase;
}

.tour-guide h2 {
  margin: 1px 0 2px;
  font-size: 16px;
  line-height: 1.2;
}

.tour-copy {
  color: var(--mu);
  font-size: 12px;
  line-height: 1.35;
}

.tour-controls {
  display: flex;
  align-items: center;
  justify-content: flex-end;
  gap: 4px;
  margin-top: 5px;
}

.tour-controls button {
  min-height: 30px;
  padding: 0 9px;
  border: 0;
  border-radius: 999px;
  font-size: 11px;
  font-weight: 700;
}

.tour-skip {
  margin-right: auto;
  background: transparent;
  color: var(--mu);
}

.tour-back {
  background: var(--p2);
  color: var(--gray-700);
}

.tour-next {
  background: var(--ac);
  color: #fff;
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

@keyframes mascot-wave {
  0%,
  45%,
  100% {
    transform: rotate(0);
  }

  12%,
  28% {
    transform: rotate(17deg);
  }

  20%,
  36% {
    transform: rotate(-9deg);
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

@keyframes mascot-blink {
  0%,
  46%,
  49%,
  100% {
    transform: scaleY(1);
  }

  47%,
  48% {
    transform: scaleY(.12);
  }
}

/* full-screen announcement alert */
#alert {
  position: fixed;
  inset: 0;
  z-index: 1050;
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 24px;
  background: linear-gradient(180deg,#ffdadd,#fff 78%);
  animation: fade .2s both;
}

.abox {
  width: 100%;
  max-width: 420px;
  text-align: center;
}

.aic {
  width: 96px;
  height: 96px;
  margin: 0 auto 20px;
  border-radius: 50%;
  background: #c91f32;
  color: #fff;
  display: flex;
  align-items: center;
  justify-content: center;
  box-shadow: 0 0 0 10px rgba(201,31,50,.1);
  animation: danger-pulse .85s ease-in-out infinite;
}

.aic svg {
  width: 46px;
  height: 46px;
}

.abox h2 {
  font-size: 13px;
  letter-spacing: .14em;
  text-transform: uppercase;
  color: #a51527;
}

#atx {
  font-size: 24px;
  font-weight: 700;
  line-height: 1.3;
  overflow-wrap: anywhere;
  margin: 12px 0 8px;
}

#atm {
  color: var(--mu);
  font-size: 13px;
}

.success-screen {
  position: fixed;
  inset: 0;
  z-index: 1060;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 7px;
  padding: 28px;
  text-align: center;
  background: radial-gradient(520px 360px at 50% 35%,#e5f8ed 0,transparent 72%),#fff;
  animation: fade .18s both;
}

.success-screen.issue {
  background: radial-gradient(520px 360px at 50% 35%,#e3f6f8 0,transparent 72%),#fff;
}

.success-orbit {
  display: grid;
  place-items: center;
  width: 112px;
  height: 112px;
  margin-bottom: 12px;
  border-radius: 50%;
  background: #e3f5ec;
  color: #16794a;
  animation: success-pop .42s cubic-bezier(.2,.8,.2,1) both;
}

.success-screen.issue .success-orbit {
  background: #dff3f5;
  color: var(--ac);
}

.success-orbit svg {
  width: 62px;
  height: 62px;
  fill: none;
  stroke: currentColor;
  stroke-width: 5;
  stroke-linecap: round;
  stroke-linejoin: round;
}

.success-orbit path {
  stroke-dasharray: 48;
  stroke-dashoffset: 48;
  animation: success-check .36s .2s ease-out forwards;
}

.success-kicker {
  color: var(--gn);
  font-size: 12px;
  font-weight: 750;
  letter-spacing: .14em;
  text-transform: uppercase;
}

.success-screen.issue .success-kicker {
  color: var(--ac);
}

.success-screen h2 {
  font-size: 27px;
  line-height: 1.2;
}

.success-screen>p:not(.success-kicker) {
  max-width: 330px;
  color: var(--mu);
  font-size: 15px;
}

.success-done {
  min-height: 42px;
  margin-top: 20px;
  padding: 0 25px;
  border: 0;
  border-radius: 999px;
  background: var(--ac);
  color: #fff;
  font-size: 14px;
  font-weight: 700;
}

@keyframes success-pop {
  0% {
    opacity: 0;
    transform: scale(.55);
  }

  70% {
    transform: scale(1.08);
  }

  100% {
    opacity: 1;
    transform: scale(1);
  }
}

@keyframes success-check {
  to {
    stroke-dashoffset: 0;
  }
}

.success-screen {
  overflow: hidden;
}

.party {
  position: relative;
  flex: none;
  width: 100px;
  height: 110px;
}

.success-mascot {
  display: block;
  width: 100%;
  height: 100%;
  overflow: visible;
  animation: mascot-cheer .9s .15s ease-in-out 2 both;
}

.success-mascot .mascot-ray {
  transform-box: fill-box;
  transform-origin: center;
  animation: mascot-ray 1s ease-in-out infinite;
}

.confetti {
  position: absolute;
  left: 46px;
  top: 50px;
  width: 7px;
  height: 11px;
  border-radius: 2px;
  opacity: 0;
  pointer-events: none;
  animation: confetti-pop 1.5s cubic-bezier(.15,.7,.3,1) forwards;
}

@keyframes confetti-pop {
  0% {
    opacity: 0;
    transform: translate(0,0) scale(.4);
  }

  12% {
    opacity: 1;
  }

  75% {
    opacity: 1;
  }

  100% {
    opacity: 0;
    transform: translate(var(--x),calc(var(--y) + 34px)) rotate(420deg);
  }
}

@keyframes mascot-cheer {
  0%,
  100% {
    transform: translateY(0) rotate(0);
  }

  30% {
    transform: translateY(-14px) rotate(-7deg);
  }

  65% {
    transform: translateY(-6px) rotate(7deg);
  }
}

@media(prefers-reduced-motion:reduce) {
  .confetti {
    display: none;
  }
}

@media(max-height:560px) {
  .success-screen {
    gap: 3px;
    padding: 12px;
  }

  .success-orbit {
    width: 72px;
    height: 72px;
    margin-bottom: 2px;
  }

  .success-orbit svg {
    width: 42px;
    height: 42px;
  }

  .party {
    width: 76px;
    height: 84px;
  }

  .confetti {
    left: 34px;
    top: 38px;
  }

  .success-done {
    margin-top: 8px;
  }
}

@keyframes rise {
  from {
    opacity: 0;
    transform: translateY(8px);
  }

  to {
    opacity: 1;
    transform: none;
  }
}

@keyframes fade {
  from {
    opacity: 0;
  }

  to {
    opacity: 1;
  }
}

@keyframes floatup {
  from {
    opacity: 0;
    transform: translate(-50%,40px);
  }

  to {
    opacity: 1;
    transform: translate(-50%,0);
  }
}

@keyframes pulse {
  50% {
    opacity: .4;
  }
}

@keyframes ring {
  0%,
  60%,
  100% {
    transform: rotate(0);
  }

  10% {
    transform: rotate(14deg);
  }

  20% {
    transform: rotate(-12deg);
  }

  30% {
    transform: rotate(8deg);
  }

  40% {
    transform: rotate(-6deg);
  }
}

@keyframes danger-pulse {
  0%,
  100% {
    transform: scale(1);
    box-shadow: 0 0 0 8px rgba(201,31,50,.12);
  }

  50% {
    transform: scale(1.06);
    box-shadow: 0 0 0 15px rgba(201,31,50,.2);
  }
}

@media(prefers-reduced-motion:reduce) {
  * {
    animation: none!important;
    transition: none!important;
  }
}

@media(max-width:360px) {
  .g2 {
    grid-template-columns: 1fr;
  }

  .g2 .fld+.fld {
    margin-top: 10px;
  }

  .join-brand .logo {
    width: 50px;
    height: 50px;
  }

  .join-brand h1 {
    font-size: 24px;
  }

  .join-mascot {
    width: 72px;
    height: 80px;
  }
}

@media(min-width:700px) {
  #app {
    max-width: 760px;
    margin: 0 auto;
    border-left: 1px solid var(--ln);
    border-right: 1px solid var(--ln);
    background: var(--bg);
  }
}

/* send bar and tile layouts */
.steps .sendbar {
  position: sticky;
  bottom: -20px;
  z-index: 4;
  width: 84%;
  max-width: 360px;
  margin: 14px auto 0;
}

.steps .sendbar .btn {
  width: 100%;
  min-height: 54px;
  margin: 0;
  border-radius: 999px;
  font-size: 16px;
  box-shadow: 0 10px 24px rgba(11,31,42,.24);
}

.steps .sendbar .btn::after {
  content: ' \2192';
}

#helpNew .steps .sendbar .err:not(:empty),
#if-issue .steps .sendbar .err:not(:empty) {
  margin: 0 0 8px;
  box-shadow: 0 6px 16px rgba(11,31,42,.15);
  text-align: center;
}

.sendbar .cn:not(:empty) {
  background: #fff;
  border-radius: 10px;
  padding: 4px 10px;
  margin-bottom: 6px;
}

#p-sos textarea[aria-invalid="true"],
#p-issue textarea[aria-invalid="true"] {
  border-color: #DC2626;
  box-shadow: 0 0 0 4px rgba(220,38,38,.1);
}

.issue-hello.callout {
  background: #E3F4F8;
  color: #0B4A5C;
  margin-bottom: 12px;
}

.steps .chips .chip:last-child:nth-child(odd) {
  grid-column: 1/-1;
}

.steps .urgency-chips .chip:last-child:nth-child(odd) {
  grid-column: auto;
}

#ad .adm-nav {
  grid-template-columns: repeat(12,1fr);
}

.adm-nav button {
  grid-column: span 3;
}

@media(min-width:640px) {
  #ad .adm-nav {
    grid-template-columns: repeat(8,1fr);
  }

  #ad .adm-nav button {
    grid-column: auto;
  }
}

#helpFab {
  bottom: 164px;
}

#p-sos {
  padding-bottom: calc(112px + env(safe-area-inset-bottom));
}

#ad .admin-queue-actions {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 8px;
}

#ad .admin-queue-actions button {
  width: 100%;
  min-width: 0;
  min-height: 44px;
  margin: 0;
  padding: 6px 4px;
  font-size: 13px;
  white-space: nowrap;
}

.sys {
  max-width: 88%;
  text-align: center;
  overflow-wrap: anywhere;
  border-radius: 14px;
  padding: 5px 12px;
}

body.keyboard-open .pill-nav {
  transform: translate(-50%,calc(100% + 40px));
  opacity: 0;
  pointer-events: none;
}

body.keyboard-open #composer {
  margin-bottom: 8px;
}

body.keyboard-open .steps .sendbar {
  position: static;
}

body.keyboard-open #helpFab {
  display: none;
}

#ad .act.done {
  grid-template-columns: 1fr 1fr;
}

#ad .act.done [data-s="2"] {
  grid-column: 1/-1;
  order: -1;
  background: #16794a;
  color: #fff;
  border-color: #16794a;
}

#ad .dz {
  border: 1px solid #F1C7C7;
}

.dz-row {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  padding: 12px 0;
  border-top: 1px solid #EEF2F6;
}

.dz-row b {
  display: block;
  font-size: 14px;
}

.dz-row span {
  display: block;
  font-size: 12px;
  color: #64748B;
}

.dz-btn {
  flex: none;
  min-height: 40px;
  padding: 0 16px;
  border: 1px solid #E5B4B4;
  border-radius: 10px;
  background: #fff;
  color: #B4232F;
  font-weight: 700;
}

#modal .corp {
  text-align: left;
  border-radius: 16px;
}

.corp h2 {
  font-size: 18px;
}

.corp-check {
  display: flex;
  gap: 10px;
  align-items: flex-start;
  margin: 14px 0;
  font-size: 13px;
}

.corp-check input {
  width: 18px;
  height: 18px;
  min-height: 0;
  flex: none;
  margin: 0;
  padding: 0;
}

.corp-actions {
  display: grid;
  grid-template-columns: 1fr 1.4fr;
  gap: 8px;
}

.corp-actions .btn {
  margin: 0;
}

.corp-actions .btn:disabled {
  opacity: .45;
}

.tour-guide {
  width: min(360px,calc(100vw - 24px));
  padding: 14px 14px 12px 10px;
  gap: 12px;
  border-radius: 24px;
  box-shadow: 0 20px 50px rgba(8,30,48,.3);
}

.tour-mascot {
  width: 84px;
  height: 92px;
}

.tour-guide h2 {
  font-size: 18px;
}

.tour-copy {
  font-size: 13px;
  line-height: 1.45;
}

.tour-controls button {
  min-height: 36px;
  padding: 0 14px;
  font-size: 12px;
}

.tour-dots {
  display: flex;
  gap: 5px;
  margin-top: 10px;
}

.tour-dots i {
  width: 6px;
  height: 6px;
  border-radius: 9px;
  background: #D5DEE7;
  transition: width .3s,background .3s;
}

.tour-dots i.seen {
  background: #8FD3DC;
}

.tour-dots i.on {
  width: 20px;
  background: #0E7C9B;
}

.tour-guide-body.enter {
  animation: tour-in .35s ease both;
}

.tour-spotlight {
  animation: tour-glow 1.6s ease-in-out infinite;
  transition: top .3s,left .3s,width .3s,height .3s,border-radius .15s;
}

.tour-mascot.move0 {
  animation: tour-wave 1.4s ease-in-out infinite;
}

.tour-mascot.move1 {
  animation: tour-jump 1.1s ease-in-out infinite;
}

.tour-mascot.move2 {
  animation: tour-look 2s ease-in-out infinite;
}

.tour-mascot.move3 {
  animation: becko-panic .35s linear infinite;
}

.tour-mascot.move3 .sweat {
  animation: becko-sweat .8s ease-in infinite;
}

.tour-mascot.move4 {
  animation: tour-nod 1.6s ease-in-out infinite;
}

@keyframes tour-in {
  from {
    opacity: 0;
    transform: translateX(14px);
  }
}

@keyframes tour-glow {
  50% {
    box-shadow: 0 0 0 9999px rgba(10,24,37,.58),0 0 0 11px rgba(16,175,182,.32);
  }
}

@keyframes tour-wave {
  0%,
  100% {
    transform: rotate(-9deg);
  }

  50% {
    transform: rotate(9deg);
  }
}

@keyframes tour-jump {
  0%,
  100% {
    transform: translateY(0) scale(1.05,.95);
  }

  45% {
    transform: translateY(-13px) scale(.95,1.05);
  }
}

@keyframes tour-look {
  0%,
  100% {
    transform: translateX(-4px) rotate(-5deg);
  }

  50% {
    transform: translateX(4px) rotate(5deg);
  }
}

@keyframes tour-nod {
  0%,
  100% {
    transform: translateY(0);
  }

  30% {
    transform: translateY(6px) scale(1.03,.95);
  }

  60% {
    transform: translateY(-3px);
  }
}

/* guided tour */
#tour {
  pointer-events: auto;
  background: rgba(8,24,37,.68);
  display: flex;
  align-items: flex-end;
  justify-content: center;
  padding: 0 12px calc(96px + env(safe-area-inset-bottom));
}

#tour[hidden] {
  display: none;
}

#tour .tour-guide {
  position: relative;
  left: auto;
  top: auto;
  display: block;
  width: 100%;
  max-width: 400px;
  margin: 0;
  padding: 62px 22px 16px;
  border: 0;
  border-radius: 30px;
  text-align: center;
}

#tour .tour-guide::after {
  display: none;
}

#tour .tour-mascot {
  position: absolute;
  left: calc(50% - 60px);
  top: -72px;
  width: 120px;
  height: 132px;
}

#tour h2 {
  font-size: 22px;
  margin: 4px 0 6px;
}

#tour .tour-copy {
  font-size: 14px;
  min-height: 42px;
}

#tour .tour-dots {
  justify-content: center;
  margin: 12px 0;
}

#tour .tour-controls {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 8px;
  margin: 0;
}

#tour .tour-controls button {
  min-height: 46px;
  font-size: 14px;
  margin: 0;
}

#tour .tour-next {
  grid-column: 1/-1;
  order: -1;
  min-height: 50px;
}

#tour .tour-skip {
  margin: 0;
  background: var(--p2);
}

body.touring .pill-nav {
  z-index: 1045;
  pointer-events: none;
}

body.touring .pill-nav button.active {
  box-shadow: 0 0 0 3px #fff,0 0 0 8px rgba(16,175,182,.6);
}

@media(max-height:560px) {
  #tour .tour-guide {
    padding-top: 38px;
  }

  #tour .tour-mascot {
    width: 80px;
    height: 88px;
    left: calc(50% - 40px);
    top: -52px;
  }
}

/* message composer */
#composer {
  padding: 5px;
  border: 1px solid #DCE5ED;
  border-radius: 30px;
  box-shadow: 0 10px 30px rgba(11,31,42,.13);
  transition: border-color .2s,box-shadow .2s;
}

#composer:focus-within {
  border-color: #0E7C9B;
  box-shadow: 0 0 0 4px rgba(14,124,155,.14),0 10px 30px rgba(11,31,42,.13);
}

#composer input {
  padding: 0 14px;
  font-size: 16px;
}

#composer .btn {
  flex: none;
  width: 48px;
  min-width: 48px;
  height: 48px;
  padding: 0;
  border-radius: 50%;
  font-size: 0;
  display: flex;
  align-items: center;
  justify-content: center;
  background: linear-gradient(135deg,#12A3BF,#0B6F8C);
  transition: transform .15s;
}

#composer .btn:active {
  transform: scale(.9);
}

#composer .btn::after {
  content: "";
  width: 22px;
  height: 22px;
  background: #fff;
  -webkit-mask: var(--plane) center/contain no-repeat;
  mask: var(--plane) center/contain no-repeat;
}

#composer {
  --plane: url('data:image/svg+xml,<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24"><path d="M3 20l19-8L3 4v6l12 2-12 2z"/></svg>');
}

body.keyboard-open #composer {
  margin-bottom: 8px;
}

#composer input,
#composer input:focus,
#composer input:focus-visible {
  border: 0;
  outline: 0;
  box-shadow: none;
  background: transparent;
}

#composer .chat-count {
  padding: 2px 14px 0;
  text-align: right;
}

#tour .tour-back {
  order: 1;
}

#tour .tour-skip {
  order: 2;
}

#tour .tour-controls button:disabled {
  opacity: .35;
  cursor: default;
}

.hf-hint {
  position: relative;
  max-width: 220px;
  padding: 10px 14px;
  border-radius: 16px;
  background: #0B1F2A;
  color: #fff;
  font-size: 13px;
  line-height: 1.4;
  box-shadow: 0 10px 26px rgba(11,31,42,.3);
  animation: hf-in .25s ease;
}

.hf-hint[hidden] {
  display: none;
}

.hf-hint::after {
  content: "";
  position: absolute;
  right: 23px;
  bottom: -6px;
  width: 12px;
  height: 12px;
  background: #0B1F2A;
  transform: rotate(45deg);
}

.hf-hint b {
  font-size: 16px;
}

.hf-hint span {
  color: #FF9C9C;
  font-weight: 700;
}

.hf-hint em {
  color: #7FE3EF;
  font-style: normal;
  font-weight: 700;
}

.helpers {
  margin-top: 10px;
  padding: 8px 12px;
  border-radius: 12px;
  background: #E3F5EA;
  color: #155F3A;
  font-size: 13px;
  font-weight: 700;
}

.locked {
  margin-top: 10px;
  font-size: 12px;
  color: #64748B;
}

.claim {
  width: 100%;
  min-height: 46px;
  margin-top: 10px;
  border: 0;
  border-radius: 999px;
  background: #0E7C9B;
  color: #fff;
  font-weight: 700;
  transition: transform .15s;
}

.claim:active {
  transform: scale(.98);
}

.claim.on {
  background: #F1F5F9;
  color: #334155;
}

.claim:disabled {
  opacity: .6;
}

/* show the tick when animations are off */
@media(prefers-reduced-motion:reduce) {
  .success-orbit path {
    stroke-dashoffset: 0;
  }
}

.edited {
  font-style: italic;
  font-size: 11px;
  opacity: .75;
  margin-left: 6px;
}
  </style>
</head>
<body>
  <svg width="0" height="0" style="position:absolute" aria-hidden="true">
    <symbol id="i-logo" viewBox="0 0 64 64">
      <circle cx="32" cy="40" r="3.5" fill="currentColor"/>
      <path d="M23 31a13 13 0 0 1 18 0M15 23a24 24 0 0 1 34 0M32 44v12"/>
    </symbol>
    <symbol id="i-chat" viewBox="0 0 24 24">
      <path d="M21 12a8 8 0 0 1-11.6 7.1L4 20l1-4.6A8 8 0 1 1 21 12z"/>
    </symbol>
    <symbol id="i-sos" viewBox="0 0 24 24">
      <circle cx="12" cy="12" r="9"/>
      <circle cx="12" cy="12" r="4"/>
      <path d="m5.64 5.64 3.53 3.53m5.66 5.66 3.53 3.53m0-12.72-3.53 3.53m-5.66 5.66-3.53 3.53"/>
    </symbol>
    <symbol id="i-box" viewBox="0 0 24 24">
      <path d="M3 7l9-4 9 4v10l-9 4-9-4V7z"/>
      <path d="M3 7l9 4 9-4M12 11v10"/>
    </symbol>
    <symbol id="i-bell" viewBox="0 0 24 24">
      <path d="M6 8a6 6 0 1 1 12 0c0 7 3 8 3 8H3s3-1 3-8z"/>
      <path d="M10 20a2 2 0 0 0 4 0"/>
    </symbol>
    <symbol id="i-shield" viewBox="0 0 24 24">
      <path d="M12 3l8 3v6c0 5-3.5 8-8 9-4.5-1-8-4-8-9V6l8-3z"/>
      <path d="M9 12l2 2 4-4"/>
    </symbol>
    <symbol id="i-issue" viewBox="0 0 24 24">
      <path d="M12 3 2.8 19h18.4L12 3z"/>
      <path d="M12 9v4M12 16h.01"/>
    </symbol>
  </svg>

  <div id="join" class="screen">
    <div class="box">
      <div class="join-brand">
        <div class="logo">
          <img class="brand-icon" src="/beacon-icon.png" alt="Beacon logo">
          <svg class="logo-fallback" viewBox="0 0 64 64" role="img" aria-label="Beacon logo" hidden>
            <use href="#i-logo"/>
          </svg>
        </div>
        <h1>Beacon</h1>
        <svg class="join-mascot" viewBox="0 0 100 108" role="img" aria-label="A smiling Beacon mascot">
          <path class="mascot-ray" d="M50 19V6M30 25 18 11M70 25 82 11" fill="none" stroke="#08afb7" stroke-width="7" stroke-linecap="round"/>
          <path class="mascot-ray r2" d="m86 52 11-4M86 62l10 2" fill="none" stroke="#08afb7" stroke-width="5" stroke-linecap="round"/>
          <ellipse cx="50" cy="89" rx="39" ry="10" fill="#fff" stroke="#05adb5" stroke-width="7"/>
          <path d="M21 71c3-11 13-32 21-42 5-6 11-7 16-2 8 9 17 31 21 44 3 10-6 15-29 15S18 82 21 71Z" fill="#fff" stroke="#07546b" stroke-width="4" stroke-linejoin="round"/>
          <path d="M27 77c8 4 38 5 47 0" fill="none" stroke="#ccebed" stroke-width="3" stroke-linecap="round"/>
          <path class="mascot-eye" d="M38 58c2-6 8-6 10 0m7 0c2-6 8-6 10 0" fill="none" stroke="#0f2945" stroke-width="4" stroke-linecap="round"/>
          <path d="M43 64q7 9 14 0" fill="none" stroke="#0f2945" stroke-width="4" stroke-linecap="round"/>
        </svg>
      </div>
      <p class="sub">A nearby network for people who need help.</p>
      <label for="nm">Your real name</label>
      <input id="nm" maxlength="16" autocomplete="off" autocapitalize="words" placeholder="e.g. Alex" aria-describedby="name-lock-note">
      <p class="note" id="name-lock-note" style="font-size:13px;margin-top:8px">Use your real name. It locks on this phone after you join.</p>
      <div class="err" id="jerr" role="alert"></div>
      <div class="join-actions">
        <button class="btn" id="jbtn" disabled>Join network</button>
        <button class="btn ghost" id="nreq-start" hidden disabled>Request name change</button>
      </div>
      <a class="emergency-mini" href="tel:112" title="Emergency calling requires mobile signal" aria-label="Call emergency number 112">☎ &nbsp;Emergency call 112</a>
    </div>
    <div class="join-status">
      <p class="fine" id="jst">Connecting to hub&hellip;</p>
    </div>
  </div>

  <div id="app" hidden>
    <header>
      <div class="logo">
        <img class="brand-icon" src="/beacon-icon.png" alt="Beacon logo">
        <svg class="logo-fallback" viewBox="0 0 64 64" role="img" aria-label="Beacon logo" hidden>
          <use href="#i-logo"/>
        </svg>
      </div>
      <div class="t">
        <b>Beacon</b>
        <small id="hsub">Connecting&hellip;</small>
      </div>
      <div id="kwrap">
        <button type="button" id="kphone" aria-label="Call a Keeper">&#128222;</button>
        <button type="button" id="kbubble">Need urgent help?<br>Tap &#128222; to <span>call a Keeper</span>.</button>
      </div>
      <span class="pill" id="online">0 online</span>
      <span class="dot" id="dot"></span>
    </header>
    <div id="reconnectHint" role="status" hidden>Trying to reconnect. Keep your phone on the Beacon Wi-Fi. If it stays offline, reopen <b>http://192.168.4.1</b>.</div>
    <main>
      <section class="page on" id="p-chat">
        <div id="log"></div>
        <div id="composer">
          <div id="replyPreview" hidden>
            <div class="reply-preview-copy">
              <b id="replyName"></b>
              <span id="replyText"></span>
            </div>
            <button id="replyCancel" type="button" aria-label="Cancel reply">×</button>
          </div>
          <div class="composer-row">
            <input id="mi" maxlength="1000" placeholder="Message everyone&hellip;" autocomplete="off" aria-label="Message (500 characters maximum)">
            <button class="btn" id="ms">Send</button>
          </div>
          <div class="chat-count" id="chatCount" hidden>0 / 500</div>
        </div>
      </section>
      <section class="page" id="p-sos">
        <div class="seg" id="helpView">
          <button data-v="new" class="on">New request</button>
          <button data-v="list">Requests <span class="cnt" id="helpCnt" hidden></span></button>
        </div>
        <div id="helpNew">
          <div id="helpS">
            <div id="fm-S"></div>
          </div>
          <div id="helpR" hidden>
            <div id="fm-R"></div>
          </div>
        </div>
        <div id="hl" hidden></div>
      </section>
      <section class="page" id="p-issue">
        <div class="seg" id="issueSeg">
          <button data-v="new" class="on">Report issue</button>
          <button data-v="list">My reports<span class="cnt" hidden></span></button>
        </div>
        <div id="if-issue"></div>
        <div id="il" hidden></div>
      </section>
      <section class="page" id="p-ann">
        <div id="al"></div>
      </section>
      <section class="page" id="p-adm">
        <div id="ad"></div>
      </section>
    </main>
    <div id="helpFab" hidden>
      <div class="hf-menu" hidden>
        <button type="button" data-k="S">Request help</button>
        <button type="button" data-k="R">Offer help</button>
      </div>
      <div class="hf-hint" role="status" hidden>Need help, or want to help?<br>Tap <b>+</b> to <span>request</span> or <em>offer</em>.</div>
      <button type="button" class="hf-main" aria-label="Request or offer help" aria-expanded="false">+</button>
    </div>
    <nav class="pill-nav" aria-label="Main">
      <button type="button" data-p="chat" class="active" aria-current="page" aria-label="Chat">
        <svg class="ic" viewBox="0 0 24 24" aria-hidden="true">
          <path d="M21 12a8 8 0 0 1-11.6 7.1L4 20l1-4.6A8 8 0 1 1 21 12z"/>
        </svg>
        <span class="lb">Chat</span>
        <span class="bd" hidden></span>
      </button>
      <button type="button" data-p="sos" aria-label="Help">
        <svg class="ic" viewBox="0 0 24 24" aria-hidden="true">
          <circle cx="12" cy="12" r="9"/>
          <circle cx="12" cy="12" r="4"/>
          <path d="m5.6 5.6 3.6 3.6m5.6 5.6 3.6 3.6m0-12.8-3.6 3.6m-5.6 5.6-3.6 3.6"/>
        </svg>
        <span class="lb">Help</span>
        <span class="bd" hidden></span>
      </button>
      <button type="button" data-p="issue" aria-label="Issues">
        <svg class="ic" viewBox="0 0 24 24" aria-hidden="true">
          <path d="M12 3 2.5 20h19L12 3z"/>
          <path d="M12 9v5M12 17h.01"/>
        </svg>
        <span class="lb">Issues</span>
        <span class="bd" hidden></span>
      </button>
      <button type="button" data-p="ann" aria-label="Notices">
        <svg class="ic" viewBox="0 0 24 24" aria-hidden="true">
          <path d="M6 8a6 6 0 1 1 12 0c0 7 3 8 3 8H3s3-1 3-8z"/>
          <path d="M10 20a2 2 0 0 0 4 0"/>
        </svg>
        <span class="lb">Notices</span>
        <span class="bd" hidden></span>
      </button>
      <button type="button" data-p="adm" aria-label="Admin">
        <svg class="ic" viewBox="0 0 24 24" aria-hidden="true">
          <path d="M12 3l8 3v6c0 5-3.5 8-8 9-4.5-1-8-4-8-9V6l8-3z"/>
          <path d="m9 12 2 2 4-4"/>
        </svg>
        <span class="lb">Admin</span>
        <span class="bd" hidden></span>
      </button>
    </nav>
  </div>

  <button id="adminAnnounceFab" type="button" aria-label="Open announcement composer" title="New announcement" hidden>📣</button>

  <div id="tour" role="dialog" aria-modal="true" aria-labelledby="tourTitle" aria-describedby="tourCopy" hidden>
    <div class="tour-guide" id="tourGuide">
      <svg class="tour-mascot" viewBox="0 0 100 108" aria-hidden="true">
        <path class="mascot-ray" d="M50 19V6M30 25 18 11M70 25 82 11" fill="none" stroke="#08afb7" stroke-width="7" stroke-linecap="round"/>
        <path class="mascot-ray r2" d="m86 52 11-4M86 62l10 2" fill="none" stroke="#08afb7" stroke-width="5" stroke-linecap="round"/>
        <ellipse cx="50" cy="89" rx="39" ry="10" fill="#fff" stroke="#05adb5" stroke-width="7"/>
        <path d="M21 71c3-11 13-32 21-42 5-6 11-7 16-2 8 9 17 31 21 44 3 10-6 15-29 15S18 82 21 71Z" fill="#fff" stroke="#07546b" stroke-width="4" stroke-linejoin="round"/>
        <path d="M27 77c8 4 38 5 47 0" fill="none" stroke="#ccebed" stroke-width="3" stroke-linecap="round"/>
        <path class="mascot-eye" d="M38 58c2-6 8-6 10 0m7 0c2-6 8-6 10 0" fill="none" stroke="#0f2945" stroke-width="4" stroke-linecap="round"/>
        <path d="M43 64q7 9 14 0" fill="none" stroke="#0f2945" stroke-width="4" stroke-linecap="round"/>
      </svg>
      <div class="tour-guide-body">
        <div class="tour-kicker" id="tourCount">Becko’s guide · 1 of 5</div>
        <h2 id="tourTitle">Chat</h2>
        <p class="tour-copy" id="tourCopy">Use this box to message the group.</p>
        <div class="tour-controls">
          <button class="tour-skip" id="tourSkip" type="button">Skip</button>
          <button class="tour-back" id="tourBack" type="button">Back</button>
          <button class="tour-next" id="tourNext" type="button">Next</button>
        </div>
      </div>
    </div>
  </div>

  <div id="alert" role="alertdialog" aria-modal="true" aria-labelledby="atl" hidden>
    <div class="abox">
      <h2 id="atl">Announcement</h2>
      <p id="atx"></p>
      <p id="atm"></p>
      <button class="btn" id="aok">Got it</button>
    </div>
  </div>

  <div id="successScreen" class="success-screen" role="dialog" aria-modal="true" aria-labelledby="successTitle" aria-describedby="successCopy" hidden>
    <div class="success-orbit">
      <svg viewBox="0 0 64 64" aria-hidden="true">
        <path d="m17 33 10 10 21-23"/>
      </svg>
    </div>
    <p class="success-kicker">Beacon</p>
    <h2 id="successTitle">Sent successfully</h2>
    <p id="successCopy">Your request has been shared with the hub.</p>
    <button class="success-done" id="successDone" type="button">Done</button>
  </div>

  <script>
(() => {
  'use strict';
  // Message fields are separated by byte 0x1F.
  const US = '\x1f',
    $ = i => document.getElementById(i);
  const el = (t, c, x) => {
    const e = document.createElement(t);
    if (c) e.className = c;
    if (x != null) e.textContent = x;
    return e
  };

  function loadDeviceId() {
    try {
      let id = localStorage.getItem('rn_device_id') || '';
      if (!/^[a-f0-9]{32}$/.test(id)) {
        const a = new Uint8Array(16);
        if (window.crypto && window.crypto.getRandomValues) window.crypto.getRandomValues(a);
        else
          for (let i = 0; i < a.length; i++) a[i] = Math.random() * 256;
        id = [...a].map(x => x.toString(16).padStart(2, '0')).join('');
        localStorage.setItem('rn_device_id', id)
      }
      return id
    } catch (e) {
      return ''
    }
  }
  let deviceId = loadDeviceId();
  const SOSC = ['Medical assistance', 'Water', 'Food', 'Shelter', 'Other'];
  const RELC = ['Drinking water', 'Food', 'Medical supplies', 'Shelter', 'Clothing', 'Other'];
  const STAT = ['Open', 'In progress', 'Resolved'],
    ACT = ['Reopen', 'Acknowledge', 'Resolve'];
  const LIM = {
    chat: 30,
    req: 20,
    ann: 10
  };
  let nameEpoch = '0';
  try {
    nameEpoch = localStorage.getItem('rn_epoch') || '0'
  } catch (e) {}
  let ws = null,
    me = '',
    joined = false,
    wasJoined = false,
    isAdmin = false,
    retry = 0,
    lastRx = 0,
    live = false,
    tries = 0,
    hiddenKey = '',
    chatSuspended = false,
    nameLocked = false,
    retrying = false,
    replyTarget = null;
  let upB = 0,
    upT = 0,
    page = 'chat',
    cs = 'Connecting\u2026',
    stt = null,
    usr = [],
    at = 'over';
  const sos = new Map(),
    rel = new Map(),
    notes = [],
    reports = [],
    nameRequests = [],
    issues = [],
    chatRecords = [],
    chatNodes = new Map(),
    hiddenChat = new Set(),
    moderation = new Map(),
    un = {
      chat: 0,
      ann: 0,
      admin: 0
    },
    log = $('log'),
    FS = {};
  let issueBusy = false,
    helpBusy = false,
    pendingHelpKind = '';
  let pendingAnnouncementText = '';
  let resubmit = null,
    helpUpdate = '',
    issueUpdate = '';
  let queueFilter = 'all',
    queueSearch = '';
  const exportedResolvedIds = new Set();
  let queueArchiveBusy = false;
  const pad = n => String(n).padStart(2, '0');
  const fmtT = s => {
    s = Math.floor(+s || 0);
    return pad(Math.floor(s / 3600)) + ':' + pad(Math.floor(s / 60) % 60) + ':' + pad(s % 60)
  };
  const bytes = s => new TextEncoder().encode(s).length;

  //time: convert hub uptime to this phone's clock ----
  const hubNow = () => upB + (Date.now() - upT) / 1000;
  const wall = t => new Date(upT + ((+t || 0) - upB) * 1000);
  const clock = t => wall(t).toLocaleTimeString([], {
    hour: 'numeric',
    minute: '2-digit'
  });

  function ago(t) {
    const d = hubNow() - t;
    if (d < 45) return 'Just now';
    if (d < 3600) return Math.max(1, Math.round(d / 60)) + ' min ago';
    if (d < 43200) return clock(t);
    return wall(t).toLocaleString([], {
      day: 'numeric',
      month: 'short',
      hour: 'numeric',
      minute: '2-digit'
    });
  }
  setInterval(() => {
    document.querySelectorAll('.tm').forEach(e => {
      e.textContent = ago(+e.dataset.t)
    })
  }, 30000);

  // ---- sounds ----
  let ac = null,
    alT = 0;

  function unlock() {
    try {
      if (!ac) {
        const C = window.AudioContext || window.webkitAudioContext;
        if (C) ac = new C()
      }
      if (ac && ac.state === 'suspended') ac.resume();
    } catch (e) {}
  }
  document.addEventListener('pointerdown', unlock);
  document.addEventListener('keydown', unlock);

  function tone(f, s, d) {
    const o = ac.createOscillator(),
      g = ac.createGain(),
      t = ac.currentTime + s;
    o.type = 'sine';
    o.frequency.value = f;
    o.connect(g);
    g.connect(ac.destination);
    g.gain.setValueAtTime(.0001, t);
    g.gain.exponentialRampToValueAtTime(.4, t + .02);
    g.gain.exponentialRampToValueAtTime(.0001, t + d);
    o.start(t);
    o.stop(t + d + .05);
  }

  function chime() {
    if (!ac) return;
    const play = () => {
      try {
        [
          [1046, 0],
          [740, .17],
          [1046, .34],
          [740, .51],
          [1046, .68],
          [740, .85]
        ].forEach(x => {
          const o = ac.createOscillator(),
            g = ac.createGain(),
            t = ac.currentTime + x[1];
          o.type = 'square';
          o.frequency.value = x[0];
          o.connect(g);
          g.connect(ac.destination);
          g.gain.setValueAtTime(.0001, t);
          g.gain.exponentialRampToValueAtTime(.68, t + .012);
          g.gain.exponentialRampToValueAtTime(.0001, t + .16);
          o.start(t);
          o.stop(t + .19)
        })
      } catch (e) {}
    };
    try {
      if (ac.state === 'suspended') ac.resume().then(play).catch(() => {});
      else play()
    } catch (e) {}
  }

  function joinChime() {
    if (!ac) return;
    const play = () => {
      try {
        [
          [523.25, 0],
          [659.25, .18],
          [783.99, .36],
          [1046.5, .54]
        ].forEach(x => {
          const o = ac.createOscillator(),
            g = ac.createGain(),
            t = ac.currentTime + x[1];
          o.type = 'sine';
          o.frequency.value = x[0];
          o.connect(g);
          g.connect(ac.destination);
          g.gain.setValueAtTime(.0001, t);
          g.gain.exponentialRampToValueAtTime(.13, t + .025);
          g.gain.exponentialRampToValueAtTime(.0001, t + .28);
          o.start(t);
          o.stop(t + .31)
        })
      } catch (e) {}
    };
    try {
      if (ac.state === 'suspended') ac.resume().then(play).catch(() => {});
      else play()
    } catch (e) {}
  }

  function playUiNotes(notes, wave, volume, duration) {
    if (!ac) return;
    const play = () => {
      try {
        notes.forEach(([freq, offset]) => {
          const o = ac.createOscillator(),
            g = ac.createGain(),
            t = ac.currentTime + offset;
          o.type = wave;
          o.frequency.value = freq;
          o.connect(g);
          g.connect(ac.destination);
          g.gain.setValueAtTime(.0001, t);
          g.gain.exponentialRampToValueAtTime(volume, t + .018);
          g.gain.exponentialRampToValueAtTime(.0001, t + duration);
          o.start(t);
          o.stop(t + duration + .025)
        })
      } catch (e) {}
    };
    try {
      if (ac.state === 'suspended') ac.resume().then(play).catch(() => {});
      else play()
    } catch (e) {}
  }

  function messageSentSound() {
    playUiNotes([
      [880, 0],
      [1174.66, .075]
    ], 'sine', .07, .13)
  }

  function successSound(kind) {
    playUiNotes(kind === 'issue' ? [
      [493.88, 0],
      [659.25, .14],
      [783.99, .28],
      [987.77, .42]
    ] : [
      [392, 0],
      [523.25, .14],
      [659.25, .28],
      [1046.5, .42]
    ], 'triangle', .18, .28)
  }
  let successTimer = 0;

  function showSuccessScreen(kind, updated) {
    clearTimeout(successTimer);
    const issue = kind === 'issue',
      screen = $('successScreen');
    screen.className = 'success-screen' + (issue ? ' issue' : '');
    $('successTitle').textContent = issue ? 'Issue report sent' : 'Help request sent';
    $('successCopy').textContent = issue ? 'Your issue was shared with the admins.' : 'Your request was shared with people connected to this hub.';
    if (updated) $('successTitle').textContent = issue ? 'Issue report updated' : 'Help request updated';
    celebrate(screen);
    screen.hidden = false;
    successSound(kind);
    $('successDone').focus();
    successTimer = setTimeout(closeSuccessScreen, 2600);
  }

  function celebrate(screen) {
    screen.querySelector('.party')?.remove();
    const party = el('div', 'party'),
      mascot = document.querySelector('.join-mascot').cloneNode(true),
      colors = ['#10afb6', '#0a7f9e', '#16794a', '#facc15', '#ef5a62'];
    mascot.setAttribute('class', 'success-mascot');
    mascot.setAttribute('aria-hidden', 'true');
    party.append(mascot);
    for (let i = 0; i < 28; i++) {
      const c = el('i', 'confetti'),
        a = i / 28 * Math.PI * 2,
        d = 70 + (i % 4) * 18;
      c.style.setProperty('--x', Math.round(Math.cos(a) * d) + 'px');
      c.style.setProperty('--y', Math.round(Math.sin(a) * d * .8) + 'px');
      c.style.background = colors[i % colors.length];
      c.style.animationDelay = (.2 + (i % 5) * .04) + 's';
      party.append(c)
    }
    screen.querySelector('.success-orbit').after(party);
  }

  function closeSuccessScreen() {
    clearTimeout(successTimer);
    $('successScreen').hidden = true
  }
  $('successDone').onclick = closeSuccessScreen;
  document.addEventListener('keydown', e => {
    if (!$('successScreen').hidden && e.key === 'Escape') closeSuccessScreen()
  });

  function stopAlert() {
    clearInterval(alT);
    alT = 0
  }

  // ---- Becko mascot moods ----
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
    const m = document.querySelector('.join-mascot').cloneNode(true),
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
  // Notices starting with "[G] " are general; all others are emergencies.
  const GEN = '[G] ',
    noteOf = t => t.startsWith(GEN) ? {
      g: true,
      text: t.slice(GEN.length)
    } : {
      g: false,
      text: t
    };

  function emptyState(msg) {
    const d = el('div', 'empty', msg);
    d.prepend(becko('sleep'));
    return d
  }

  function showAlert(raw, t) {
    const {
      g,
      text
    } = noteOf(raw), box = $('alert');
    if (g && !box.hidden && !box.classList.contains('general')) {
      toast('New general notice in Notices');
      return
    }
    box.classList.toggle('general', g);
    box.querySelector('.becko')?.remove();
    box.querySelector('.abox').prepend(becko(g ? 'happy' : 'panic'));
    $('atl').textContent = g ? 'General notice' : 'Emergency alert';
    $('atx').textContent = text;
    $('atm').textContent = 'Administrator \u00b7 ' + clock(t);
    $('alert').hidden = false;
    $('aok').focus();
    if (g) {
      stopAlert();
      const tune = () => playUiNotes([523, 659, 784, 1047, 880, 988, 1319, 1047].map((f, i) => [f, i * .24]), 'sine', .18, .5);
      tune();
      let r = 0;
      alT = setInterval(() => {
        if (++r >= 5) stopAlert();
        else tune()
      }, 2600);
      return
    }
    try {
      navigator.vibrate && navigator.vibrate([300, 120, 300, 120, 300])
    } catch (e) {}
    stopAlert();
    chime();
    let n = 0;
    alT = setInterval(() => {
      if (++n >= 5) stopAlert();
      else chime()
    }, 2600);
  }
  $('aok').onclick = () => {
    stopAlert();
    $('alert').hidden = true;
    un.ann = 0;
    badges()
  };

  // ---- helpers ----
  function toast(m) {
    const o = $('toast');
    if (o) o.remove();
    const t = el('div', null, m);
    t.id = 'toast';
    document.body.append(t);
    setTimeout(() => t.remove(), 3200)
  }

  function ping(m) {
    toast(m);
    try {
      navigator.vibrate && navigator.vibrate([120, 60, 120])
    } catch (e) {}
  }

  function confirmDelete(title, detail, cb) {
    const m = el('div');
    m.id = 'modal';
    const b = el('div', 'box corp'),
      agree = el('input'),
      lab = el('label', 'corp-check'),
      row = el('div', 'corp-actions'),
      no = el('button', 'btn ghost', 'Cancel'),
      yes = el('button', 'btn red', 'Delete permanently');
    agree.type = 'checkbox';
    yes.disabled = true;
    agree.onchange = () => {
      yes.disabled = !agree.checked
    };
    lab.append(agree, el('span', null, 'I understand that this action cannot be undone.'));
    no.onclick = () => m.remove();
    yes.onclick = () => {
      m.remove();
      cb()
    };
    row.append(no, yes);
    b.append(el('h2', null, 'Delete ' + title.toLowerCase() + '?'), el('p', 'note', detail + ' will be permanently removed from this hub for everyone.'), lab, row);
    m.append(b);
    document.body.append(m);
  }

  function openRemoveNames() {
    const m = el('div');
    m.id = 'modal';
    const b = el('div', 'box corp'),
      row = el('div', 'corp-actions'),
      no = el('button', 'btn ghost', 'Cancel'),
      yes = el('button', 'btn red', 'Remove selected');
    b.style.maxHeight = '85vh';
    b.style.overflowY = 'auto';
    const option = (text, checked) => {
      const lab = el('label', 'corp-check'),
        box = el('input');
      box.type = 'checkbox';
      box.checked = checked;
      lab.append(box, el('span', null, text));
      b.append(lab);
      return box
    };
    b.append(el('h2', null, 'Remove all names'), el('p', 'note', 'Names, name locks and pending name changes are always removed. What else should be deleted?'));
    const picks = [
      ['B', 'Bans', false],
      ['S', 'Suspensions', false],
      ['C', 'Chat history', false],
      ['H', 'Help requests and offers', false],
      ['I', 'Issue reports', false],
      ['R', 'User reports', false],
      ['N', 'Announcements', false],
      ['K', 'Call history', false]
    ].map(([k, t, on]) => [k, option(t, on)]);
    const all = el('button', 'btn ghost', 'Select all');
    all.type = 'button';
    all.onclick = () => picks.forEach(p => p[1].checked = true);
    b.append(all);
    const agree = option('I understand that this action cannot be undone.', false);
    yes.disabled = true;
    agree.onchange = () => {
      yes.disabled = !agree.checked
    };
    no.onclick = () => m.remove();
    yes.onclick = () => {
      send('V', 'P', picks.filter(p => p[1].checked).map(p => p[0]).join(''));
      m.remove()
    };
    row.append(no, yes);
    b.append(row);
    m.append(b);
    document.body.append(m);
  }

  function ask(msg, label, cb) {
    const m = el('div');
    m.id = 'modal';
    const b = el('div', 'box');
    const p = el('p', 'note', msg);
    p.style.margin = '10px 0 4px';
    const y = el('button', 'btn red', label),
      n = el('button', 'btn ghost', 'Cancel');
    y.onclick = () => {
      m.remove();
      cb()
    };
    n.onclick = () => m.remove();
    m.onclick = e => {
      if (e.target === m) m.remove()
    };
    b.append(becko('think'), el('h2', null, 'Please confirm'), p, y, n);
    m.append(b);
    document.body.append(m);
  }

  function send() {
    if (!ws || ws.readyState !== 1) {
      toast('Not connected to the hub');
      return false
    }
    ws.send(Array.prototype.join.call(arguments, US));
    return true;
  }

  function conn(s) {
    if (s === 'on') retrying = false;
    const offline = s === 'off' || (s === 'wait' && retrying);
    cs = s === 'on' ? 'Connected to hub' : offline ? 'Offline \u2013 reconnecting\u2026' : 'Connecting\u2026';
    $('dot').className = 'dot ' + (s === 'on' ? 'on' : offline ? 'off' : '');
    $('reconnectHint').hidden = !offline;
    $('jst').textContent = offline ? 'Offline \u2013 reconnecting. Keep Beacon Wi-Fi on.' : cs;
    $('jst').className = 'fine' + (s === 'on' ? ' ok' : '');
    $('hsub').textContent = cs;
    $('jbtn').disabled = s !== 'on';
    const nr = $('nreq-start');
    nr.hidden = !nameLocked;
    nr.disabled = s !== 'on';
  }

  // ---- connection ----
  function connect() {
    conn('wait');
    let s;
    try {
      s = new WebSocket('ws://' + location.hostname + ':81/')
    } catch (e) {
      retry++;
      setTimeout(connect, 2000);
      return
    }
    ws = s;
    s.onopen = () => {
      retry = 0;
      lastRx = Date.now();
      conn('on');
      if (wasJoined && me) send('J', me, deviceId, nameEpoch)
    };
    s.onmessage = e => {
      lastRx = Date.now();
      if (typeof e.data === 'string') rx(e.data)
    };
    s.onclose = () => dead(s);
    s.onerror = () => {
      try {
        s.close()
      } catch (e) {}
    };
  }

  function dead(s) {
    if (ws !== s) return;
    ws = null;
    joined = false;
    isAdmin = false;
    live = false;
    retrying = true;
    conn('off');
    renderAll();
    retry++;
    setTimeout(connect, Math.min(800 * retry, 5000));
  }
  setInterval(() => {
    if (!ws || ws.readyState !== 1) return;
    send('P');
    if (Date.now() - lastRx > 30000) {
      const s = ws;
      s.onclose = null;
      s.onmessage = null;
      try {
        s.close()
      } catch (e) {}
      dead(s)
    }
  }, 10000);

  // ---- names reset by admin: go back to the join screen ----
  function resetNames(epoch) {
    if (epoch === nameEpoch) return;
    nameEpoch = epoch;
    try {
      localStorage.setItem('rn_epoch', epoch);
      localStorage.removeItem('rn_name');
      localStorage.removeItem('rn_name_locked')
    } catch (e) {}
    const had = nameLocked || wasJoined;
    me = '';
    joined = wasJoined = isAdmin = live = nameLocked = false;
    tries = 0;
    $('nm').value = '';
    $('nm').readOnly = false;
    $('nm').removeAttribute('aria-readonly');
    $('nreq-start').hidden = true;
    if (!had) return;
    sos.clear();
    rel.clear();
    issues.length = 0;
    reports.length = 0;
    nameRequests.length = 0;
    chatRecords.length = 0;
    chatNodes.clear();
    moderation.clear();
    hiddenChat.clear();
    log.textContent = '';
    clearReplyTarget();
    $('modal')?.remove();
    renderAll();
    $('app').hidden = true;
    $('join').hidden = false;
    $('jerr').textContent = 'An admin removed all names. Enter your name to join again.';
  }

  // ---- Keeper calls (handled on the call page) ----
  const CALL_URL = 'http://192.168.4.1/call';
  let kGo = null;

  function openKeeper() {
    $('kbubble').style.display = 'none';
    const m = el('div');
    m.id = 'modal';
    const b = el('div', 'box');
    const yes = el('button', 'btn red', 'Yes, open'),
      no = el('button', 'btn ghost', 'Not now');
    yes.onclick = () => {
      kGo = {
        mode: 'call',
        d: '',
        c: 'Other'
      };
      if (send('G', Math.floor(Date.now() / 1000))) m.remove()
    };
    no.onclick = () => m.remove();
    b.append(el('h2', null, 'Open Beacon call?'), yes, no);
    m.append(b);
    document.body.append(m);
  }
  $('kphone').onclick = openKeeper;
  $('kbubble').onclick = openKeeper;

  function offerHelp() {
    if (!location.hash.startsWith('#help=')) return;
    const text = decodeURIComponent(location.hash.slice(6)).slice(0, 100);
    history.replaceState(null, '', location.pathname);
    ask('Send this Help Request to everyone? ' + text, 'Send', () => send('S', 4, text, Math.floor(Date.now() / 1000), ''));
  }

  // ---- incoming frames ----
  function rx(s) {
    const f = s.split(US);
    switch (f[0]) {
      case 'W': {
        me = f[2];
        joined = wasJoined = true;
        tries = 0;
        upB = +f[3] || 0;
        upT = Date.now();
        nameLocked = true;
        try {
          localStorage.setItem('rn_name', me);
          localStorage.setItem('rn_name_locked', '1')
        } catch (e) {}
        $('nm').value = me;
        $('nm').readOnly = true;
        $('nm').setAttribute('aria-readonly', 'true');
        chatSuspended = f[8] === '1';
        applyChatLock();
        $('online').textContent = f[4] + ' online';
        LIM.chat = +f[5] || 30;
        LIM.req = +f[6] || 20;
        LIM.ann = +f[7] || 10;
        log.textContent = '';
        chatNodes.clear();
        chatRecords.length = 0;
        hiddenChat.clear();
        moderation.clear();
        hiddenKey = 'rn_hidden_' + Math.floor(Date.now() / 1000 - upB);
        try {
          JSON.parse(localStorage.getItem(hiddenKey) || '[]').forEach(id => hiddenChat.add(+id))
        } catch (e) {}
        sos.clear();
        rel.clear();
        notes.length = 0;
        reports.length = 0;
        nameRequests.length = 0;
        issues.length = 0;
        issueBusy = helpBusy = false;
        pendingHelpKind = '';
        const ib = $('if-issue').querySelector('.btn');
        if (ib) ib.disabled = false;
        ['sb', 'rb'].forEach(id => {
          if ($(id)) $(id).disabled = false
        });
        live = false;
        un.chat = un.ann = un.admin = 0;
        restoreNavAfterKeyboard();
        $('join').hidden = true;
        $('app').hidden = false;
        $('jerr').textContent = '';
        renderAll();
        joinChime();
        startQuickTour();
        offerHelp();
        break
      }
      case 'H':
        live = true;
        break;
      case 'k':
        if (kGo) {
          location.href = CALL_URL + '#t=' + f[1] + '&m=' + kGo.mode + '&c=' + kGo.c + '&d=' + encodeURIComponent(kGo.d) + '&i=' + deviceId + '&e=' + nameEpoch
        }
        break;
      case 'J': {
        const old = f[1],
          next = f[2],
          mine = me === old;
        if (mine) {
          me = next;
          $('nm').value = next;
          try {
            localStorage.setItem('rn_name', next);
            localStorage.setItem('rn_name_locked', '1')
          } catch (e) {}
        }
        reports.forEach(r => {
          if (r.target === old) r.target = next
        });
        renameChat(old, next);
        if (isAdmin) renderAdmin();
        toast(mine ? 'Username changed' : old + ' is now ' + next);
        break
      }
      case 'C':
        addChat(+f[1], f[3], +f[2], f[4], +f[5] || 0, +f[6] || 0, f[7] || '', f[8] || '', reactionPairs(f, 9));
        if (isAdmin && f[3] && !(page === 'adm' && at === 'messages')) {
          un.admin++;
          badges()
        } else if (isAdmin && page === 'adm' && at === 'messages') renderAdmin();
        break;
      case 'e':
        applyEdit(+f[1], f[2]);
        break;
      case 'V':
        updateReactions(+f[1], reactionPairs(f, 2));
        break;
      case 'Z':
        deleteForEveryone(+f[1], +f[2] || 1);
        if (pendingAct && pendingAct.action === 'D' && +pendingAct.value === +f[1]) settleReports();
        break;
      case 'G': {
        const r = {
            id: +f[1],
            t: +f[2],
            by: f[3],
            target: f[4],
            chat: +f[5],
            reason: f[6] || ''
          },
          i = reports.findIndex(x => x.id === r.id);
        if (done.includes(reportKey(r))) break;
        if (i < 0) reports.push(r);
        else reports[i] = r;
        if (reports.length > 10) reports.shift();
        if (isAdmin && page === 'adm' && at === 'reports') renderAdmin();
        break
      }
      case 'L': {
        const r = {
            id: +f[1],
            old: f[2],
            next: f[3],
            reason: f[4] || '',
            status: +f[5] || 0
          },
          i = nameRequests.findIndex(x => x.id === r.id);
        if (i < 0) nameRequests.push(r);
        else nameRequests[i] = r;
        if (nameRequests.length > 10) nameRequests.shift();
        if (isAdmin && page === 'adm' && at === 'names') renderAdmin();
        badges();
        break
      }
      case 'F':
        applyModeration(f[1], f[2]);
        if (pendingAct && pendingAct.action === f[1] && pendingAct.target.toLowerCase() === f[2].toLowerCase()) settleReports();
        if (isAdmin && page === 'adm' && at === 'reports') renderAdmin();
        else updStats();
        break;
      case 'B': {
        const kind = f[1],
          id = f[2],
          status = +f[3] || 0,
          key = 'rn_queue_status_' + kind + '_' + id,
          labels = ['Open', 'In progress', 'Resolved'];
        let previous = '';
        try {
          previous = localStorage.getItem(key) || '';
          localStorage.setItem(key, String(status))
        } catch (e) {}
        if (status > 0 && previous !== String(status)) toast((kind === 'I' ? 'Issue' : 'Help request') + ' #' + id + ' is now ' + (labels[status] || 'updated'));
        break
      }
      case 'X': {
        const kind = f[1],
          id = +f[2];
        if (kind === 'I') {
          const i = issues.findIndex(x => x.id === id);
          if (i >= 0) issues.splice(i, 1);
          renderIssues();
          if (isAdmin && page === 'adm' && at === 'issues') renderAdmin()
        } else {
          (kind === 'S' ? sos : rel).delete(id);
          renderHelpRequests();
          if (isAdmin && page === 'adm' && at === 'requests') renderAdmin()
        }
        badges();
        break
      }
      case 'I': {
        if (f.length > 2) {
          receiveIssue(f)
        } else {
          log.append(el('div', 'sys', f[1]));
          trimLog()
        }
        break
      }
      case 'S':
      case 'R': {
        const m = f[0] === 'S' ? sos : rel,
          id = +f[1],
          isNew = !m.has(id);
        const previous = m.get(id);
        if (previous && previous.st !== +f[5]) exportedResolvedIds.delete(f[0] + ':' + id);
        m.set(id, {
          id: id,
          t: +f[2],
          name: f[3],
          cat: +f[4],
          st: +f[5],
          desc: f[6] || '',
          helpers: f[7] || '',
          mine: f[8] === '1',
          locked: f[9] === '1'
        });
        while (m.size > LIM.req) m.delete(m.keys().next().value);
        const acceptedMine = helpBusy && f[0] === pendingHelpKind && f[3] === me && (isNew || (!!helpUpdate && f[6] === helpUpdate));
        if (acceptedMine) {
          helpBusy = false;
          pendingHelpKind = '';
          const b = $(f[0] === 'S' ? 'sb' : 'rb');
          if (b) b.disabled = false;
          resetHelpForm(f[0]);
          setHelpView('list')
        }
        if (live && isNew && f[3] !== me) ping((f[0] === 'S' ? 'SOS from ' : 'Help offer from ') + f[3]);
        renderReq(f[0]);
        if (isAdmin && page === 'adm' && at === 'requests') renderAdmin();
        badges();
        if (acceptedMine) showSuccessScreen('help', !!helpUpdate);
        if (acceptedMine && f[0] === 'R') {
          $('successTitle').textContent = helpUpdate ? 'Help offer updated' : 'Help offer sent';
          $('successCopy').textContent = 'Your offer was shared with people connected to this hub.'
        };
        break
      }
      case 'N': {
        const n = {
          id: +f[1],
          t: +f[2],
          text: f[3]
        };
        notes.push(n);
        while (notes.length > LIM.ann) notes.shift();
        if (live) {
          showAlert(n.text, n.t);
          if (!isAdmin && page !== 'ann') un.ann++;
        }
        renderNotes();
        badges();
        break
      }
      case 'U':
        $('online').textContent = f[1] + ' online';
        break;
      case 'Y':
        isAdmin = f[1] === '1';
        renderAll();
        toast(isAdmin ? 'Admin mode enabled' : 'Admin mode off');
        break;
      case 'D':
        stt = f.slice(1).map(Number);
        updStats();
        break;
      case 'O':
        usr = f.slice(2);
        updStats();
        break;
      case '!':
        if (f[1] === 'P') {
          resetNames(f[2]);
          break
        }
        if (f[1] === 'C') {
          log.textContent = '';
          chatNodes.clear();
          chatRecords.length = 0;
          un.chat = 0;
          badges();
          if (isAdmin && page === 'adm') renderAdmin();
          break
        }
        if (f[1] === 'N') {
          notes.length = 0;
          un.ann = 0;
          renderNotes();
          badges();
          break
        }
        sos.clear();
        rel.clear();
        issues.length = 0;
        exportedResolvedIds.clear();
        renderHelpRequests();
        renderIssues();
        if (isAdmin && page === 'adm') renderAdmin();
        badges();
        break;
      case 'E':
        if (pendingAct && pendingAct.action === 'D' && f[2] === 'Message no longer exists') {
          settleReports();
          toast('Message already gone. Report cleared.');
          break
        }
        if (f[1] !== 'sent' && issueBusy) {
          issueBusy = false;
          const b = $('if-issue')?.querySelector('.btn');
          if (b) b.disabled = false
        }
        if (f[1] !== 'sent' && helpBusy) {
          helpBusy = false;
          const b = $(pendingHelpKind === 'S' ? 'sb' : 'rb');
          if (b) b.disabled = false;
          pendingHelpKind = ''
        }
        if (f[1] === 'sent') {
          const t = document.querySelector('#ad textarea');
          if (t && t.value.trim() === pendingAnnouncementText) {
            t.value = '';
            const c = document.querySelector('#ad .cn');
            if (c) c.textContent = ''
          }
          pendingAnnouncementText = '';
          toast(f[2] || 'Announcement sent')
        } else {
          if (pendingAnnouncementText) pendingAnnouncementText = '';
          err(f[1], f[2])
        }
        break;
    }
  }

  function err(c, m) {
    if (c === 'suspended' || c === 'restored') {
      chatSuspended = c === 'suspended';
      applyChatLock()
    }
    if (c === 'duplicate') {
      ask(m, 'Update', () => resubmit && resubmit());
      return
    }
    if (c === 'moved') {
      wasJoined = joined = false;
      $('app').hidden = true;
      $('join').hidden = false;
      $('jerr').textContent = m;
      return
    }
    if (!joined) {
      if (c === 'request') {
        $('jerr').textContent = '';
        toast(m + '. After approval, tap Join network.');
        return
      }
      const lockPrefix = 'This phone is locked to ';
      if (c === 'locked' && m.startsWith(lockPrefix)) {
        me = m.slice(lockPrefix.length);
        nameLocked = true;
        $('nm').value = me;
        $('nm').readOnly = true;
        $('nm').setAttribute('aria-readonly', 'true');
        $('nreq-start').hidden = false;
        try {
          localStorage.setItem('rn_name', me);
          localStorage.setItem('rn_name_locked', '1')
        } catch (e) {}
      }
      if (c === 'dup' && wasJoined && tries < 6) {
        tries++;
        toast('Waiting for old session to clear\u2026');
        setTimeout(() => send('J', me, deviceId, nameEpoch), 3000);
        return
      }
      wasJoined = false;
      $('app').hidden = true;
      $('join').hidden = false;
      $('jerr').textContent = m;
      return;
    }
    toast(m);
  }

  // ---- chat ----
  function trimLog() {
    while (log.childElementCount > LIM.chat + 20) log.firstChild.remove()
  }

  // ---- editing: your own messages, for 5 minutes ----
  function msgAge(t) {
    return upB + (Date.now() - upT) / 1000 - t
  }

  function openEdit(id) {
    const rec = chatRecords.find(x => x.id === id);
    if (!rec) return;
    const m = el('div');
    m.id = 'modal';
    const b = el('div', 'box corp'),
      ta = el('textarea'),
      err = el('div', 'err'),
      row = el('div', 'corp-actions'),
      no = el('button', 'btn ghost', 'Cancel'),
      yes = el('button', 'btn', 'Save');
    ta.value = rec.text;
    ta.maxLength = 500;
    ta.setAttribute('aria-label', 'Edit message');
    no.onclick = () => m.remove();
    yes.onclick = () => {
      const v = ta.value.trim();
      if (!v) {
        err.textContent = 'A message cannot be empty.';
        return
      }
      if (msgAge(rec.t) > 300) {
        err.textContent = 'The 5 minute edit time has ended.';
        return
      }
      if (v === rec.text || send('H', id, v)) m.remove()
    };
    row.append(no, yes);
    b.append(el('h2', null, 'Edit message'), ta, err, row);
    m.append(b);
    document.body.append(m);
    ta.focus();
  }

  function applyEdit(id, text) {
    const rec = chatRecords.find(x => x.id === id),
      d = chatNodes.get(id);
    if (rec) {
      rec.text = text;
      rec.edited = true
    }
    if (!d || !d.querySelector('.mt')) return;
    d.querySelector('.mt').textContent = text;
    if (!d.querySelector('.edited')) d.querySelector('.mh').append(el('span', 'edited', 'edited'));
  }

  function reactionPairs(f, start) {
    const r = [];
    for (let i = start; i + 1 < f.length; i += 2) {
      const n = +f[i + 1] || 0;
      if (n) r.push([f[i], n])
    }
    return r
  }
  const EMOJI = ['👍', '❤️', '😂', '😮', '🙏'];

  function paintReactions(d, pairs) {
    let r = d.querySelector('.reacts');
    if (!r) {
      r = el('div', 'reacts');
      d.append(r)
    }
    r.textContent = '';
    pairs.forEach(([emoji, n]) => r.append(el('span', null, emoji + ' ' + n)));
    r.hidden = !r.childElementCount;
  }

  function addChat(id, name, t, text, deleted, replyId, replyName, replyText, counts) {
    if (hiddenChat.has(id)) return;
    const reply = replyId ? {
        id: replyId,
        name: replyName || 'Message',
        text: replyText || ''
      } : null,
      rec = {
        id,
        name,
        t,
        text,
        deleted: deleted || 0,
        reply,
        counts: counts || []
      },
      ri = chatRecords.findIndex(x => x.id === id);
    if (ri < 0) chatRecords.push(rec);
    else chatRecords[ri] = rec;
    while (chatRecords.length > 100) chatRecords.shift();
    if (!name) {
      const near = log.scrollHeight - log.scrollTop - log.clientHeight < 80,
        n = el('div', 'sys', text + ' \u00b7 ' + clock(t));
      chatNodes.set(id, n);
      log.append(n);
      trimLog();
      if (near) log.scrollTop = log.scrollHeight;
      return
    }
    const mine = name === me,
      d = el('div', 'msg ' + (mine ? 'me' : 'ot')),
      h = el('div', 'mh');
    d.dataset.id = id;
    d.dataset.author = name;
    h.append(el('b', null, mine ? 'You' : name), el('span', null, clock(t)));
    d.append(h);
    if (reply) {
      const q = el('button', 'reply-quote'),
        qname = el('b', null, reply.name === me ? 'You' : reply.name),
        qtext = el('span', null, reply.text);
      q.type = 'button';
      q.append(qname, qtext);
      q.onclick = e => {
        e.stopPropagation();
        const target = chatNodes.get(reply.id);
        if (target) {
          target.scrollIntoView({
            behavior: 'smooth',
            block: 'center'
          });
          target.classList.add('reply-target');
          setTimeout(() => target.classList.remove('reply-target'), 1200)
        }
      };
      d.append(q)
    }
    d.append(el('div', 'mt', deleted ? deletedText(deleted) : text));
    paintReactions(d, counts || []);
    updateBubbleFlag(d);
    if (!deleted) {
      let timer = 0,
        ignoreClickUntil = 0;
      const show = () => {
        if (d.dataset.deleted === '1') return;
        const existing = document.querySelector('.msg-pop');
        if (existing && existing.dataset.mid === String(id)) {
          existing.remove();
          return
        }
        document.querySelectorAll('.msg-pop').forEach(x => x.remove());
        const pop = el('div', 'msg-pop');
        pop.dataset.mid = String(id);
        const row = el('div', 'msg-pop-reactions');
        EMOJI.forEach(v => {
          const b = el('button', null, v);
          b.type = 'button';
          b.setAttribute('aria-label', 'React ' + v);
          b.onclick = e => {
            e.stopPropagation();
            send('Q', id, v);
            pop.remove()
          };
          row.append(b)
        });
        const plus = el('button', null, '+');
        plus.type = 'button';
        plus.setAttribute('aria-label', 'Choose emoji from keyboard');
        plus.onclick = e => {
          e.stopPropagation();
          if (pop.querySelector('.msg-pop-custom')) return;
          const input = el('input', 'msg-pop-custom');
          input.type = 'text';
          input.inputMode = 'text';
          input.maxLength = 32;
          input.placeholder = 'Choose an emoji';
          input.setAttribute('aria-label', 'Emoji reaction');
          input.onclick = ev => ev.stopPropagation();
          input.onkeydown = ev => {
            if (ev.key === 'Enter') {
              ev.preventDefault();
              const v = input.value.trim();
              if (!v) return;
              if (bytes(v) > 32) {
                toast('That emoji is too long');
                return
              }
              send('Q', id, v);
              pop.remove()
            }
          };
          pop.insertBefore(input, menu);
          input.focus()
        };
        row.append(plus);
        pop.append(row);
        const menu = el('div', 'msg-pop-menu'),
          replyBtn = el('button', null, 'Reply'),
          action = el('button', null, mine ? 'Delete' : 'Report');
        replyBtn.type = action.type = 'button';
        replyBtn.onclick = e => {
          e.stopPropagation();
          pop.remove();
          setReplyTarget(rec)
        };
        action.onclick = e => {
          e.stopPropagation();
          pop.remove();
          if (mine) openDeleteChoice(id);
          else openReport(String(id), name)
        };
        menu.append(replyBtn, action);
        if (mine && msgAge(t) <= 300) {
          const edit = el('button', null, 'Edit');
          edit.type = 'button';
          edit.onclick = e => {
            e.stopPropagation();
            pop.remove();
            openEdit(id)
          };
          menu.prepend(edit)
        }
        pop.append(menu);
        pop.onclick = e => e.stopPropagation();
        document.body.append(pop);
        const r = d.getBoundingClientRect(),
          pr = pop.getBoundingClientRect(),
          pad = 12,
          left = Math.max(pad, Math.min(innerWidth - pr.width - pad, mine ? r.right - pr.width : r.left)),
          below = r.bottom + pr.height + 8 <= innerHeight - pad,
          top = below ? r.bottom + 8 : Math.max(pad, r.top - pr.height - 8);
        pop.style.left = left + 'px';
        pop.style.top = top + 'px'
      };
      d.addEventListener('click', e => {
        if (e.target.closest('.msg-pop,.reply-quote')) return;
        e.stopPropagation();
        if (Date.now() < ignoreClickUntil) return;
        const open = document.querySelector('.msg-pop');
        if (open && open.dataset.mid === String(id)) open.remove();
        else show()
      });
      let sx = 0,
        sy = 0,
        swipeActive = false;
      d.addEventListener('pointerdown', e => {
        if (e.target.closest('.msg-pop,.reply-quote')) return;
        sx = e.clientX;
        sy = e.clientY;
        swipeActive = true;
        timer = setTimeout(() => {
          ignoreClickUntil = Date.now() + 500;
          swipeActive = false;
          show()
        }, 500)
      });
      d.addEventListener('pointermove', e => {
        if (!swipeActive) return;
        const dx = e.clientX - sx,
          dy = e.clientY - sy;
        if (Math.abs(dx) > 12 || Math.abs(dy) > 12) clearTimeout(timer);
        d.classList.toggle('swipe-replying', dx > 20 && dx > Math.abs(dy) * 1.15)
      });
      d.addEventListener('pointerup', e => {
        clearTimeout(timer);
        if (!swipeActive) return;
        const dx = e.clientX - sx,
          dy = e.clientY - sy,
          replySwipe = dx >= 48 && Math.abs(dy) <= 54 && dx > Math.abs(dy) * 1.15;
        swipeActive = false;
        d.classList.remove('swipe-replying');
        if (replySwipe) {
          ignoreClickUntil = Date.now() + 500;
          setReplyTarget(rec)
        }
      });
      d.addEventListener('pointercancel', () => {
        clearTimeout(timer);
        swipeActive = false;
        d.classList.remove('swipe-replying')
      });
      d.addEventListener('pointerleave', () => clearTimeout(timer));
      d.addEventListener('contextmenu', e => {
        e.preventDefault();
        show()
      });
    }
    const near = log.scrollHeight - log.scrollTop - log.clientHeight < 80;
    chatNodes.set(id, d);
    log.append(d);
    trimLog();
    if (near || mine) log.scrollTop = log.scrollHeight;
    if (live && !mine && page !== 'chat') {
      un.chat++;
      badges()
    }
  }

  function updateBubbleFlag(d) {
    const s = moderation.get(d.dataset.author) || {},
      tags = [];
    if (s.reported) tags.push('Reported');
    if (s.suspended) tags.push('Suspended');
    if (s.terminated) tags.push('Terminated');
    d.classList.toggle('flagged', !!tags.length);
    const n = d.querySelector('.mh b');
    if (n) n.title = tags.join(' · ')
  }

  function applyModeration(name, kind) {
    const s = moderation.get(name) || {
      reported: false,
      suspended: false,
      terminated: false
    };
    if (kind === 'R') s.reported = true;
    else if (kind === 'S') s.suspended = true;
    else if (kind === 'U') s.suspended = s.terminated = false;
    else if (kind === 'T') s.terminated = true;
    else if (kind === 'C' || kind === 'H') {
      s.reported = false;
      if (kind === 'C') s.suspended = s.terminated = false;
      for (let i = reports.length - 1; i >= 0; i--)
        if (reports[i].target.toLowerCase() === name.toLowerCase()) reports.splice(i, 1)
    }
    moderation.set(name, s);
    chatNodes.forEach(d => {
      if (d.dataset.author === name) updateBubbleFlag(d)
    })
  }

  function renameChat(oldName, newName) {
    const s = moderation.get(oldName);
    if (s) {
      moderation.set(newName, s);
      moderation.delete(oldName)
    }
    chatRecords.forEach(r => {
      if (r.name === oldName) r.name = newName
    });
    chatNodes.forEach(d => {
      if (d.dataset.author !== oldName) return;
      d.dataset.author = newName;
      d.className = 'msg ' + (newName === me ? 'me' : 'ot');
      const n = d.querySelector('.mh b');
      if (n) n.textContent = newName === me ? 'You' : newName;
      updateBubbleFlag(d)
    })
  }
  document.addEventListener('click', e => {
    const pop = document.querySelector('.msg-pop');
    if (pop && !pop.contains(e.target)) pop.remove()
  });

  function updateReactions(id, pairs) {
    const d = chatNodes.get(id),
      r = chatRecords.find(x => x.id === id);
    if (r) r.counts = pairs;
    if (d) paintReactions(d, pairs)
  }

  function setReplyTarget(r) {
    replyTarget = {
      id: r.id,
      name: r.name,
      text: r.deleted ? deletedText(r.deleted) : r.text
    };
    $('replyName').textContent = replyTarget.name === me ? 'Replying to yourself' : 'Replying to ' + replyTarget.name;
    $('replyText').textContent = replyTarget.text;
    $('replyPreview').hidden = false;
    $('mi').focus()
  }

  function clearReplyTarget() {
    replyTarget = null;
    $('replyPreview').hidden = true;
    $('replyName').textContent = '';
    $('replyText').textContent = ''
  }

  function replyQuoteNode(reply) {
    const q = el('div', 'reply-quote');
    q.append(el('b', null, reply.name === me ? 'You' : reply.name), el('span', null, reply.text));
    return q
  }
  const deletedText = v => v === 2 ? 'This message was deleted by an admin' : 'This message was deleted';

  function deleteForEveryone(id, by) {
    const d = chatNodes.get(id),
      r = chatRecords.find(x => x.id === id);
    if (r) r.deleted = by;
    if (!d) return;
    d.dataset.deleted = '1';
    document.querySelector('.msg-pop[data-mid="' + id + '"]')?.remove();
    const body = d.querySelector('.mt');
    if (body) body.textContent = deletedText(by);
    d.querySelector('.reacts')?.remove()
  }

  function openDeleteChoice(id) {
    const m = el('div');
    m.id = 'modal';
    m.setAttribute('role', 'dialog');
    m.setAttribute('aria-modal', 'true');
    const b = el('div', 'box');
    b.append(el('h2', null, 'Delete message'), el('p', 'note', 'Choose where to delete this message.'));
    const local = el('button', 'btn red', 'Delete for me');
    local.onclick = () => {
      hiddenChat.add(id);
      try {
        localStorage.setItem(hiddenKey, JSON.stringify([...hiddenChat]))
      } catch (e) {}
      chatNodes.get(id)?.remove();
      m.remove()
    };
    const everyone = el('button', 'btn red', 'Delete for everyone');
    everyone.onclick = () => {
      send('X', id);
      m.remove()
    };
    const no = el('button', 'btn ghost', 'Cancel');
    no.onclick = () => m.remove();
    b.append(local, everyone, no);
    m.onclick = e => {
      if (e.target === m) m.remove()
    };
    m.append(b);
    document.body.append(m);
  }

  function openReport(id, name) {
    const m = el('div');
    m.id = 'modal';
    m.setAttribute('role', 'dialog');
    m.setAttribute('aria-modal', 'true');
    const b = el('div', 'box');
    b.append(el('h2', null, 'Report'), el('p', 'note', 'Choose a message or person and add a reason.'));
    let kind = 'M';
    const sg = el('div', 'seg');
    [
      ['M', 'This message'],
      ['P', 'This person']
    ].forEach(([k, label]) => {
      const x = el('button', k === 'M' ? 'on' : null, label);
      x.onclick = () => {
        kind = k;
        [...sg.children].forEach(y => y.classList.toggle('on', y === x))
      };
      sg.append(x)
    });
    const ta = el('textarea');
    ta.maxLength = 100;
    ta.placeholder = 'Add a short reason';
    ta.setAttribute('aria-label', 'Report reason');
    ta.style.marginTop = '12px';
    const er = el('div', 'err');
    er.setAttribute('role', 'alert');
    const yes = el('button', 'btn red', 'Send report');
    yes.onclick = () => {
      const reason = ta.value.trim();
      if (!reason) {
        er.textContent = 'Please add a short reason.';
        return
      }
      if (bytes(reason) > 100) {
        er.textContent = 'Please keep the reason under 100 bytes.';
        return
      }
      if (send('T', kind, kind === 'M' ? id : name, reason)) m.remove()
    };
    const no = el('button', 'btn ghost', 'Cancel');
    no.onclick = () => m.remove();
    b.append(sg, ta, er, yes, no);
    m.onclick = e => {
      if (e.target === m) m.remove()
    };
    m.append(b);
    document.body.append(m);
    ta.focus();
  }
  // Remember handled reports so they stay cleared.
  let pendingAct = null,
    done = [];
  try {
    done = JSON.parse(localStorage.getItem('rn_done')) || []
  } catch (e) {}
  const reportKey = r => [r.id, r.t, r.by, r.target, r.chat, r.reason].join('|');

  function settleReports() {
    const p = pendingAct;
    pendingAct = null;
    const name = p.target.toLowerCase();
    for (let i = reports.length - 1; i >= 0; i--) {
      const r = reports[i];
      if (p.action === 'D' ? r.chat === +p.value : r.target.toLowerCase() === name) {
        done.push(reportKey(r));
        reports.splice(i, 1)
      }
    }
    done = done.slice(-60);
    try {
      localStorage.setItem('rn_done', JSON.stringify(done))
    } catch (e) {}
    const s = moderation.get(p.target);
    if (s && !reports.some(r => r.target.toLowerCase() === name)) {
      s.reported = false;
      chatNodes.forEach(d => {
        if (d.dataset.author === p.target) updateBubbleFlag(d)
      })
    }
    renderAdmin();
    badges();
  }

  function adminChatAction(action, value, target) {
    const words = {
      D: 'Delete message for everyone',
      S: 'Suspend chat for ' + target,
      U: 'Restore ' + target,
      T: 'Ban ' + target,
      C: 'Clear reports on ' + target
    };
    const warning = {
      D: 'This removes the message for everyone.',
      S: 'They cannot send chat until restored.',
      U: 'Any ban or suspension is lifted.',
      T: 'This name stays blocked until an admin restores it.',
      C: 'Their reports are removed and any ban or suspension is lifted.'
    };
    ask(warning[action], words[action], () => {
      if (send('F', action, value) && 'DSTU'.includes(action)) pendingAct = {
        action,
        value,
        target
      }
    });
  }

  function adminNameDecision(approve, r) {
    ask(approve ? 'This changes the name across the chat.' : 'This declines the name change.', approve ? 'Approve request' : 'Decline request', () => send('F', approve ? 'A' : 'R', r.id));
  }

  function openNameRequest() {
    const m = el('div');
    m.id = 'modal';
    m.setAttribute('role', 'dialog');
    m.setAttribute('aria-modal', 'true');
    const b = el('div', 'box');
    b.append(el('h2', null, 'Request username change'), el('p', 'note', 'An admin must approve the new name.'));
    const l = el('label', null, 'New name'),
      name = el('input');
    name.maxLength = 16;
    name.autocomplete = 'off';
    name.placeholder = 'Your requested name';
    l.htmlFor = 'requested-name';
    name.id = 'requested-name';
    const reason = el('textarea');
    reason.maxLength = 100;
    reason.placeholder = 'Reason (optional)';
    reason.style.marginTop = '12px';
    const er = el('div', 'err');
    er.setAttribute('role', 'alert');
    const yes = el('button', 'btn', 'Send request');
    yes.onclick = () => {
      const n = name.value.trim();
      if (!/^[A-Za-z0-9 _.\-]{1,16}$/.test(n)) {
        er.textContent = 'Use 1–16 letters, numbers, spaces, _ . -';
        return
      }
      if (bytes(reason.value) > 100) {
        er.textContent = 'Keep the reason under 100 bytes.';
        return
      }
      if (send('L', n, reason.value.trim())) m.remove()
    };
    const no = el('button', 'btn ghost', 'Cancel');
    no.onclick = () => m.remove();
    b.append(l, name, reason, er, yes, no);
    m.onclick = e => {
      if (e.target === m) m.remove()
    };
    m.append(b);
    document.body.append(m);
    name.focus();
  }

  function sendChat() {
    const i = $('mi'),
      t = i.value.trim();
    if (!t) return;
    if (Array.from(t).length > 500) {
      toast('Messages can be up to 500 characters');
      return
    }
    if (send('M', t, replyTarget ? replyTarget.id : 0)) {
      i.value = '';
      updateChatCount();
      clearReplyTarget();
      messageSentSound()
    }
  }

  function updateChatCount() {
    const i = $('mi'),
      chars = Array.from(i.value);
    if (chars.length > 500) i.value = chars.slice(0, 500).join('');
    $('chatCount').textContent = Array.from(i.value).length + ' / 500'
  }
  $('mi').oninput = updateChatCount;
  $('replyCancel').onclick = clearReplyTarget;

  function applyChatLock() {
    const i = $('mi'),
      b = $('ms'),
      c = $('composer');
    if (i) {
      i.disabled = chatSuspended;
      i.placeholder = chatSuspended ? 'Chat suspended by admin' : 'Message everyone…'
    }
    if (b) b.disabled = chatSuspended;
    if (c) c.classList.toggle('suspended', chatSuspended);
    b && (b.title = chatSuspended ? 'Chat suspended' : '')
  }

  // ---- request details are stored in the description ----
  //   "<text>||A:<area>|S:<street>|L:<landmark>|B:<building>|C:<phone>|P:<people>"
  const DMAX = 240;
  const MOBILE = /^[6-9]\d{9}$/;
  const mobileMsg = v => v ? 'Enter a valid 10-digit mobile number starting with 6, 7, 8 or 9.' : 'Enter your mobile number.';
  const LN = {
    A: 'Area',
    S: 'Street',
    L: 'Landmark',
    B: 'Building'
  };
  const LOCF = [
    ['A', 'Area / locality', 'e.g. Anna Nagar', 22, 0],
    ['S', 'Street / road', 'e.g. 4th Main Rd', 28, 0],
    ['L', 'Nearby landmark', 'e.g. Opposite the bus stop', 28, 1],
    ['B', 'Building, floor or room', 'e.g. Block B, 2nd floor', 22, 0]
  ];
  const clean = v => v.replace(/[|\x00-\x1f]+/g, ' ').replace(/\s+/g, ' ').trim();

  function parseDesc(s) {
    s = s || '';
    const i = s.lastIndexOf('||');
    if (i < 0) return {
      d: s,
      l: [],
      c: '',
      p: 0
    };
    const o = {
      d: s.slice(0, i),
      l: [],
      c: '',
      p: 0
    };
    s.slice(i + 2).split('|').forEach(x => {
      const k = x.charAt(0),
        v = x.slice(2);
      if (!v) return;
      if (k === 'C') o.c = v;
      else if (k === 'P') o.p = +v || 0;
      else o.l.push([k, v]);
    });
    return o;
  }

  // ---- request cards ----
  function card(k, r, adminActions = false) {
    const d = el('div', 'card ' + (k === 'S' ? 'sos' : 'rel') + ' st' + r.st),
      top = el('div', 'ct'),
      p = parseDesc(r.desc);
    if (adminActions) {
      d.classList.add('admin-queue-card');
      d.dataset.queueStatus = String(r.st);
      d.dataset.queueSearch = (r.name + ' ' + p.d + ' ' + p.l.map(x => x[1]).join(' ') + ' ' + (k === 'S' ? SOSC : RELC)[r.cat] + ' ' + p.c + ' ' + STAT[r.st] + (k === 'R' ? ' offer' : ' request')).toLowerCase()
    }
    top.append(el('span', 'tag', (k === 'R' ? 'Offer · ' : '') + ((k === 'S' ? SOSC : RELC)[r.cat] || 'Other')), el('span', 'badge b' + r.st, STAT[r.st] || '?'));
    d.append(top, el('div', 'cd', p.d || 'No description'));
    if (p.l.length) {
      const L = el('div', 'loc');
      p.l.forEach(x => L.append(el('span', null, LN[x[0]] || 'Info'), el('b', null, x[1])));
      d.append(L)
    }
    const digits = p.c.replace(/[^0-9+]/g, '');
    if (p.p || digits.length >= 7) {
      const m = el('div', 'meta');
      if (p.p) m.append(el('span', 'mchip', p.p + (p.p === 1 ? ' person' : ' people')));
      if (digits.length >= 7) {
        const a = el('a', 'call', 'Call ' + p.c);
        a.href = 'tel:' + digits;
        m.append(a)
      }
      d.append(m);
    }
    if (r.helpers) d.append(el('div', 'helpers', (k === 'S' ? 'On the way: ' : 'Interested: ') + r.helpers));
    if (!adminActions && r.name !== me && r.st !== 2) {
      const b = el('button', 'claim' + (r.mine ? ' on' : ''), r.mine ? (k === 'S' ? 'I can\u2019t make it' : 'No longer needed') : (k === 'S' ? 'I can help' : 'I need this'));
      b.type = 'button';
      b.onclick = () => {
        b.disabled = true;
        if (!send('W', k, r.id)) b.disabled = false;
        else setTimeout(() => {
          b.disabled = false
        }, 3000)
      };
      d.append(b);
    }
    const cm = el('div', 'cm', r.name + ' \u00b7 '),
      tm = el('span', 'tm', ago(r.t));
    tm.dataset.t = r.t;
    cm.append(tm);
    d.append(cm);
    if (adminActions && isAdmin) {
      const a = el('div', 'act');
      [0, 1, 2].forEach(s => {
        if (s !== r.st) {
          const b = el('button', 'sm', ACT[s]);
          b.onclick = () => send('K', k, r.id, s, Math.floor(Date.now() / 1000), '');
          a.append(b)
        }
      });
      d.append(a);
    }
    return d;
  }

  function renderReq(k) {
    renderHelpRequests();
  }

  function renderHelpRequests() {
    const box = $('hl');
    box.textContent = '';
    const a = [...sos.values()].map(r => ({
      k: 'S',
      r
    })).concat([...rel.values()].map(r => ({
      k: 'R',
      r
    }))).sort((x, y) => ((x.r.st === 2) - (y.r.st === 2)) || (y.r.id - x.r.id));
    if (!a.length) {
      box.append(emptyState('No help requests yet.'));
      return
    }
    if (!isAdmin) box.append(el('div', 'note help-admin-note', 'Admins update request status from the Admin tab.'));
    a.forEach(x => box.append(card(x.k, x.r)));
  }

  function setHelpView(v) {
    document.querySelectorAll('#helpView button').forEach(b => b.classList.toggle('on', b.dataset.v === v));
    $('helpNew').hidden = v !== 'new';
    $('hl').hidden = v !== 'list';
    if (v === 'list') renderHelpRequests()
  }

  function applyAdminQueueFilters() {
    const words = queueSearch.trim().toLowerCase().split(/\s+/).filter(Boolean),
      cards = [...document.querySelectorAll('#ad .admin-queue-card')];
    let shown = 0;
    cards.forEach(c => {
      c.hidden = (queueFilter !== 'all' && c.dataset.queueStatus !== queueFilter) || !words.every(w => c.dataset.queueSearch.includes(w));
      if (!c.hidden) shown++
    });
    let none = document.querySelector('#ad .queue-none');
    if (!none && cards.length) {
      none = el('div', 'empty queue-none', 'No matching records.');
      $('ad').append(none)
    }
    if (none) none.hidden = shown > 0 || !cards.length;
  }

  function adminQueueTools() {
    const wrap = el('div', 'admin-queue-tools'),
      filters = el('div', 'seg queue-filters');
    [
      ['all', 'All'],
      ['0', 'Open'],
      ['1', 'In progress'],
      ['2', 'Resolved']
    ].forEach(([value, label]) => {
      const b = el('button', queueFilter === value ? 'on' : null, label);
      b.onclick = () => {
        queueFilter = value;
        [...filters.children].forEach(x => x.classList.toggle('on', x === b));
        applyAdminQueueFilters()
      };
      filters.append(b)
    });
    const search = el('input', 'queue-search');
    search.type = 'search';
    search.maxLength = 80;
    search.placeholder = 'Search name, place, type or number';
    search.setAttribute('aria-label', 'Search requests and issues (80 characters maximum)');
    search.value = queueSearch;
    search.oninput = () => {
      queueSearch = search.value;
      applyAdminQueueFilters()
    };
    const actions = el('div', 'admin-queue-actions'),
      exportBtn = el('button', 'sm', 'Export resolved'),
      archiveBtn = el('button', 'sm', 'Archive exported');
    exportBtn.onclick = exportResolvedQueue;
    archiveBtn.onclick = archiveExportedQueue;
    actions.append(exportBtn, archiveBtn);
    wrap.append(filters, search, actions);
    return wrap;
  }

  function resolvedQueueRecords() {
    const out = [];
    for (const [kind, map] of [
        ['S', sos],
        ['R', rel]
      ]) map.forEach(r => {
      if (r.st === 2) {
        const p = parseDesc(r.desc);
        out.push({
          kind: kind === 'S' ? 'Emergency help' : 'Help offer',
          id: r.id,
          status: 'Resolved',
          createdSeconds: r.t,
          name: r.name,
          description: p.d,
          location: p.l
        })
      }
    });
    issues.forEach(r => {
      if (r.status === 2) out.push({
        kind: 'Community issue',
        id: r.id,
        status: 'Resolved',
        createdSeconds: r.t,
        name: r.name,
        type: ISSUE_TYPES[r.type],
        urgency: ['Normal', 'Urgent', 'Immediate danger'][r.urgency],
        details: r.details,
        area: r.area,
        street: r.street,
        landmark: r.landmark,
        contact: r.phone,
        resolutionNote: r.resolutionNote || ''
      })
    });
    return out;
  }

  function exportResolvedQueue() {
    const records = resolvedQueueRecords();
    if (!records.length) {
      toast('No resolved records to export');
      return
    }
    records.forEach(r => exportedResolvedIds.add((r.kind === 'Community issue' ? 'I' : r.kind === 'Emergency help' ? 'S' : 'R') + ':' + r.id));
    const blob = new Blob([JSON.stringify({
        app: 'Beacon',
        exportedAt: new Date().toISOString(),
        records
      }, null, 2)], {
        type: 'application/json'
      }),
      url = URL.createObjectURL(blob),
      a = el('a');
    a.href = url;
    a.download = 'beacon-resolved-' + new Date().toISOString().replace(/[:.]/g, '-') + '.json';
    document.body.append(a);
    a.click();
    a.remove();
    setTimeout(() => URL.revokeObjectURL(url), 1000);
    toast(records.length + ' resolved record' + (records.length === 1 ? '' : 's') + ' exported')
  }

  function archiveExportedQueue() {
    if (queueArchiveBusy) return;
    const items = resolvedQueueRecords().filter(r => exportedResolvedIds.has((r.kind === 'Community issue' ? 'I' : r.kind === 'Emergency help' ? 'S' : 'R') + ':' + r.id));
    if (!items.length) {
      toast('Export resolved records first');
      return
    }
    ask('Remove ' + items.length + ' exported resolved record' + (items.length === 1 ? '' : 's') + ' from the hub? The downloaded JSON will keep the archive.', 'Archive resolved', () => {
      queueArchiveBusy = true;
      toast('Archiving exported records…');
      let i = 0;
      const step = () => {
        if (i >= items.length) {
          queueArchiveBusy = false;
          toast('Resolved records archived');
          return
        }
        const r = items[i++],
          kind = r.kind === 'Community issue' ? 'I' : r.kind === 'Emergency help' ? 'S' : 'R';
        if (!send('K', kind, r.id, 3, Math.floor(Date.now() / 1000), '')) {
          queueArchiveBusy = false;
          return
        }
        exportedResolvedIds.delete(kind + ':' + r.id);
        setTimeout(step, 220)
      };
      step()
    })
  }
  document.querySelectorAll('#helpView button').forEach(b => b.onclick = () => setHelpView(b.dataset.v));
  document.querySelectorAll('#issueSeg button').forEach(b => b.onclick = () => setIssueView(b.dataset.v));

  // ---- request form ----
  function field(k, key, label, ph, max, req) {
    const w = el('div', 'fld'),
      id = 'lf' + k + key,
      l = el('label', null, label + (req ? ' ' : ' (optional)')),
      i = el('input');
    l.htmlFor = id;
    if (req) l.append(el('span', 'req', '*'));
    i.id = id;
    i.maxLength = max;
    i.placeholder = ph;
    i.autocomplete = 'off';
    w.append(l, i);
    return w;
  }

  function raw(k) {
    const parts = LOCF.map(f => [f[0], clean($('lf' + k + f[0]).value)]).filter(x => x[1]);
    const ph = clean($('ph' + k).value);
    if (ph) parts.push(['C', ph]);
    parts.push(['P', String(FS[k].n)]);
    return clean($('d' + k).value) + '||' + parts.map(x => x[0] + ':' + x[1]).join('|');
  }

  function validate(k) {
    if (FS[k].cat < 0) return {
      e: 'Choose a request type.'
    };
    if (!clean($('d' + k).value)) return {
      e: k === 'S' ? 'Please describe what is happening.' : 'Please describe what you can offer.',
      f: 'd' + k
    };
    for (const f of LOCF)
      if (f[4] && !clean($('lf' + k + f[0]).value)) return {
        e: 'Please fill in: ' + f[1] + '.',
        f: 'lf' + k + f[0]
      };
    const ph = clean($('ph' + k).value);
    if (!MOBILE.test(ph)) return {
      e: mobileMsg(ph),
      f: 'ph' + k
    };
    const s = raw(k);
    if (bytes(s) > DMAX) return {
      e: 'Request details exceed the 240-byte limit. Shorten the description or location.'
    };
    return {
      s: s
    };
  }

  function buildForm(k) {
    const F = FS[k] = {
        cat: -1,
        n: 1
      },
      cats = k === 'S' ? SOSC : RELC,
      P = el('div', 'panel');
    const note = el('div', 'callout becko-note');
    note.append(becko(k === 'S' ? 'worried' : 'care'), el('span', null, k === 'S' ? 'Shared with everyone on this network. If you can, also call your local emergency number.' : 'Your offer and mobile number are visible to everyone on this network.'));
    P.append(note);
    const typeSection = el('div', 'sec first', 'Type ');
    typeSection.append(el('span', 'req', '*'));
    P.append(typeSection);
    const ch = el('div', 'chips help-type-chips');
    ch.setAttribute('role', 'radiogroup');
    ch.setAttribute('aria-label', 'Request type');
    cats.forEach((n, i) => {
      const b = el('button', 'chip', n);
      b.type = 'button';
      b.setAttribute('role', 'radio');
      b.setAttribute('aria-checked', 'false');
      b.onclick = () => {
        F.cat = i;
        [...ch.children].forEach((x, j) => {
          x.classList.toggle('on', j === i);
          x.setAttribute('aria-checked', j === i ? 'true' : 'false')
        })
      };
      ch.append(b);
    });
    P.append(ch);
    const dl = el('label', null, k === 'S' ? 'What is happening? ' : 'What can you offer? '),
      ta = el('textarea');
    dl.htmlFor = 'd' + k;
    dl.style.marginTop = '16px';
    dl.append(el('span', 'req', '*'));
    ta.id = 'd' + k;
    ta.maxLength = 90;
    ta.placeholder = k === 'S' ? 'Describe the situation and the help needed' : 'What you can give, how much and when';
    P.append(dl, ta);
    P.append(el('div', 'sec', 'Location'));
    const g = el('div', 'g2');
    g.append(field(k, 'A', ...LOCF[0].slice(1)), field(k, 'S', ...LOCF[1].slice(1)));
    P.append(g, field(k, 'L', ...LOCF[2].slice(1)), field(k, 'B', ...LOCF[3].slice(1)));
    P.append(el('div', 'sec', 'Contact'));
    const row = el('div', 'row'),
      st = el('div', 'step'),
      num = el('b', null, '1');
    const mn = el('button', null, '\u2212'),
      pl = el('button', null, '+');
    mn.type = pl.type = 'button';
    mn.setAttribute('aria-label', 'Fewer people');
    pl.setAttribute('aria-label', 'More people');
    const setN = n => {
      F.n = Math.min(99, Math.max(1, n));
      num.textContent = F.n;
      upd()
    };
    mn.onclick = () => setN(F.n - 1);
    pl.onclick = () => setN(F.n + 1);
    st.append(mn, num, pl);
    const rl = el('span', 'rowl', k === 'S' ? 'People who need help' : 'People you can help');
    row.append(rl, st);
    const pf = el('div', 'fld'),
      pL = el('label', null, 'Mobile number '),
      pi = el('input');
    pL.htmlFor = 'ph' + k;
    pi.id = 'ph' + k;
    pi.type = 'tel';
    pi.inputMode = 'numeric';
    pi.pattern = '[0-9]{10}';
    pi.maxLength = 10;
    pi.placeholder = '10-digit mobile number';
    pi.required = true;
    pL.append(el('span', 'req', '*'));
    pi.autocomplete = 'off';
    pi.addEventListener('input', () => {
      pi.value = pi.value.replace(/\D/g, '').slice(0, 10);
      pi.removeAttribute('aria-invalid')
    });
    pf.append(pL, pi);
    P.append(row, pf);
    const cn = el('div', 'cn');
    cn.id = 'cn-' + k;
    const er = el('div', 'err');
    er.id = 'fe-' + k;
    er.setAttribute('role', 'alert');
    const sb = el('button', 'btn' + (k === 'S' ? ' red' : ''), k === 'S' ? 'Send SOS request' : 'Send help offer');
    sb.id = k === 'S' ? 'sb' : 'rb';
    P.append(cn, er, sb);
    $('fm-' + k).append(P);

    function upd() {
      const n = bytes(raw(k)),
        left = DMAX - n;
      cn.textContent = left < 0 ? 'Too long by ' + (-left) + ' bytes' : left <= 50 ? left + ' bytes left' : '';
      cn.className = 'cn' + (left < 0 ? ' over' : '');
      er.textContent = '';
    }
    P.addEventListener('input', upd);
    sb.onclick = () => {
      if (helpBusy) {
        toast('Your request is still sending');
        return
      }
      const r = validate(k);
      if (r.e) {
        er.textContent = r.e;
        if (r.f) {
          $(r.f).setAttribute('aria-invalid', 'true');
          $(r.f).focus()
        }
        return
      }
      ask('Send ' + (k === 'S' ? 'an SOS request' : 'a help offer') + ' (' + cats[F.cat] + ') to everyone on this network?', 'Send', () => {
        if (helpBusy) {
          toast('Your request is still sending');
          return
        }
        helpBusy = true;
        pendingHelpKind = k;
        sb.disabled = true;
        const post = u => {
          helpBusy = true;
          pendingHelpKind = k;
          sb.disabled = true;
          helpUpdate = u ? r.s : '';
          resubmit = () => post(true);
          return send(k, F.cat, r.s, Math.floor(Date.now() / 1000), u ? 'U' : '')
        };
        if (post(false)) toast('Sending request…');
        else {
          helpBusy = false;
          pendingHelpKind = '';
          sb.disabled = false
        }
      });
    };
  }

  function resetHelpForm(k) {
    const root = $('fm-' + k),
      F = FS[k];
    if (!root) return;
    if (F) {
      F.cat = -1;
      F.n = 1
    }
    root.querySelectorAll('input,textarea').forEach(x => {
      x.value = '';
      x.removeAttribute('aria-invalid')
    });
    LOCF.forEach(f => {
      const x = $('lf' + k + f[0]);
      if (x) x.value = ''
    });
    root.querySelectorAll('.chips .chip').forEach(x => {
      x.classList.remove('on');
      x.setAttribute('aria-checked', 'false')
    });
    const n = root.querySelector('.step b');
    if (n) n.textContent = '1';
    const c = root.querySelector('.cn');
    if (c) c.textContent = '';
    const e = root.querySelector('.err');
    if (e) e.textContent = '';
  }
  buildForm('S');
  buildForm('R');

  function stepCard(n, title, nodes) {
    const c = el('div', 'fcard'),
      h = el('h3', 'fhead');
    h.append(el('i', null, String(n)), el('span', null, title));
    c.append(h, ...nodes);
    return c
  }
  document.addEventListener('input', e => e.target.removeAttribute('aria-invalid'));

  function sendBar(P, nodes) {
    const bar = el('div', 'sendbar');
    bar.append(...nodes);
    P.append(bar)
  }
  ['S', 'R'].forEach(k => {
    const P = $('fm-' + k).firstElementChild,
      titles = [k === 'S' ? 'What do you need?' : 'What can you give?', 'Where are you?', 'How can people reach you?'],
      groups = [];
    [...P.children].forEach(x => {
      if (x.classList.contains('cn')) groups.done = true;
      else if (!groups.done) {
        if (x.classList.contains('sec')) groups.push([x]);
        else if (groups.length) groups[groups.length - 1].push(x)
      }
    });
    groups.forEach((g, i) => {
      if (i) g[0].remove();
      else g[0].firstChild.textContent = 'Type ';
      P.insertBefore(stepCard(i + 1, titles[i], i ? g.slice(1) : g), P.querySelector(':scope>.cn'))
    });
    P.classList.add('steps');
    sendBar(P, [$('cn-' + k), $('fe-' + k), $(k === 'S' ? 'sb' : 'rb')]);
  });
  const helpFab = $('helpFab'),
    hfMain = helpFab.querySelector('.hf-main'),
    hfMenu = helpFab.querySelector('.hf-menu');

  function toggleHelpMenu(open) {
    if (open) showFabHint(false);
    hfMenu.hidden = !open;
    hfMain.setAttribute('aria-expanded', String(open))
  }

  function setHelpKind(k) {
    $('helpS').hidden = k !== 'S';
    $('helpR').hidden = k !== 'R';
    document.querySelector('#helpView [data-v="new"]').textContent = k === 'S' ? 'New request' : 'New offer';
    setHelpView('new');
    window.scrollTo(0, 0);
    $('p-sos').scrollTop = 0
  }
  hfMain.onclick = () => toggleHelpMenu(hfMenu.hidden);
  hfMenu.querySelectorAll('button').forEach(b => b.onclick = () => {
    toggleHelpMenu(false);
    setHelpKind(b.dataset.k)
  });
  document.addEventListener('click', e => {
    if (!helpFab.contains(e.target)) toggleHelpMenu(false)
  });
  document.addEventListener('keydown', e => {
    if (e.key === 'Escape') toggleHelpMenu(false)
  });

  // ---- community issue reports ----
  const ISSUE_TYPES = ['Infrastructure', 'Blocked road', 'Safety hazard', 'Fire or smoke', 'Water or power', 'Other'];
  const ISSUE_STATUS = ['Open', 'In progress', 'Resolved'];
  let issueTypeChoice = -1,
    issueUrgencyChoice = -1;

  function setIssueView(v) {
    document.querySelectorAll('#issueSeg button').forEach(b => b.classList.toggle('on', b.dataset.v === v));
    $('if-issue').hidden = v !== 'new';
    $('il').hidden = v !== 'list';
    if (v === 'list') renderIssues()
  }

  function buildIssueForm() {
    const P = el('div', 'panel issue-form'),
      details = el('textarea'),
      area = el('input'),
      street = el('input'),
      landmark = el('input'),
      phone = el('input'),
      errBox = el('div', 'err'),
      detailsCount = el('span', 'issue-details-count', '0 / 160');
    issueTypeChoice = issueUrgencyChoice = -1;
    const hello = el('div', 'callout becko-note issue-hello');
    hello.append(becko('think'), el('span', null, 'Spotted a problem? Tell the admins. For urgent help, use Help.'));
    P.append(hello);
    const addField = (label, node, required = true) => {
      const f = el('div', 'fld'),
        l = el('label', null, label + (required ? ' ' : ' (optional)'));
      if (required) l.append(el('span', 'req', '*'));
      if (node.id) l.htmlFor = node.id;
      f.append(l, node);
      if (required) node.setAttribute('aria-required', 'true');
      return f
    };
    const type = el('div', 'chips issue-type-chips');
    type.setAttribute('role', 'radiogroup');
    type.setAttribute('aria-label', 'Issue type');
    ISSUE_TYPES.forEach((v, i) => {
      const b = el('button', 'chip', v);
      b.type = 'button';
      b.setAttribute('role', 'radio');
      b.setAttribute('aria-checked', 'false');
      b.onclick = () => {
        issueTypeChoice = i;
        [...type.children].forEach((x, j) => {
          x.classList.toggle('on', j === i);
          x.setAttribute('aria-checked', j === i ? 'true' : 'false')
        })
      };
      type.append(b)
    });
    const urg = el('div', 'chips urgency-chips');
    urg.setAttribute('role', 'radiogroup');
    urg.setAttribute('aria-label', 'Urgency');
    [
      ['Low', 'low'],
      ['Medium', 'medium'],
      ['High', 'high']
    ].forEach(([v, level], i) => {
      const b = el('button', 'chip urgency-chip ' + level, v);
      b.type = 'button';
      b.setAttribute('role', 'radio');
      b.setAttribute('aria-checked', 'false');
      b.onclick = () => {
        issueUrgencyChoice = i;
        [...urg.children].forEach((x, j) => {
          x.classList.toggle('on', j === i);
          x.setAttribute('aria-checked', j === i ? 'true' : 'false')
        })
      };
      urg.append(b)
    });
    details.maxLength = 160;
    details.required = true;
    details.placeholder = 'What is happening? Include what people need to know.';
    details.setAttribute('aria-label', 'Issue details');
    area.maxLength = 22;
    area.placeholder = 'Area or locality';
    street.maxLength = 28;
    street.placeholder = 'Street or road';
    landmark.maxLength = 28;
    landmark.placeholder = 'Nearby landmark';
    landmark.id = 'issueLandmark';
    landmark.required = true;
    phone.type = 'tel';
    phone.inputMode = 'numeric';
    phone.pattern = '[0-9]{10}';
    phone.maxLength = 10;
    phone.placeholder = '10-digit mobile number';
    phone.required = true;
    phone.autocomplete = 'tel';
    phone.addEventListener('input', () => {
      phone.value = phone.value.replace(/\D/g, '').slice(0, 10);
      phone.removeAttribute('aria-invalid')
    });
    details.id = 'issueDetails';
    const detailsWrap = el('div', 'issue-details-wrap');
    detailsWrap.append(details, detailsCount);
    const where = el('div', 'g2');
    where.append(addField('Area', area, false), addField('Street', street, false));
    const detailsField = addField('Details', detailsWrap);
    detailsField.querySelector('label').htmlFor = details.id;
    phone.id = 'issuePhone';
    P.append(addField('Issue type', type), addField('Urgency', urg), detailsField, where, addField('Landmark', landmark), addField('Mobile number', phone), el('p', 'note issue-privacy', 'Your report and contact details are visible to you and admins.'));
    details.addEventListener('input', () => {
      detailsCount.textContent = Array.from(details.value).length + ' / 160'
    });
    const sendBtn = el('button', 'btn', 'Send issue report');
    sendBtn.onclick = () => {
      const d = clean(details.value),
        a = clean(area.value),
        p = clean(phone.value);
      errBox.textContent = '';
      if (issueTypeChoice < 0) {
        errBox.textContent = 'Choose an issue type.';
        return
      }
      if (issueUrgencyChoice < 0) {
        errBox.textContent = 'Choose an urgency.';
        return
      }
      if (!d) {
        errBox.textContent = 'Add a short description.';
        details.setAttribute('aria-invalid', 'true');
        details.focus();
        return
      }
      if (!clean(landmark.value)) {
        errBox.textContent = 'Add a nearby landmark.';
        landmark.setAttribute('aria-invalid', 'true');
        landmark.focus();
        return
      }
      if (!MOBILE.test(p)) {
        errBox.textContent = mobileMsg(p);
        phone.setAttribute('aria-invalid', 'true');
        phone.focus();
        return
      }
      if (bytes(d) > 160 || bytes(a) > 22 || bytes(clean(street.value)) > 28 || bytes(clean(landmark.value)) > 28) {
        errBox.textContent = 'Shorten one of the text fields.';
        return
      }
      if (issueBusy) {
        toast('Issue report is sending');
        return
      }
      const packed = [d, a, clean(street.value), clean(landmark.value), p].join(US);
      if (bytes(packed) > 300) {
        errBox.textContent = 'Shorten the details or location.';
        return
      }
      issueBusy = true;
      sendBtn.disabled = true;
      const args = [issueTypeChoice, issueUrgencyChoice, d, a, clean(street.value), clean(landmark.value), p];
      const post = u => {
        issueBusy = true;
        sendBtn.disabled = true;
        issueUpdate = u ? d : '';
        resubmit = () => post(true);
        return send('I', ...args, Math.floor(Date.now() / 1000), u ? 'U' : '')
      };
      if (!post(false)) {
        issueBusy = false;
        sendBtn.disabled = false;
        return
      }
      toast('Sending issue report…');
    };
    P.append(errBox, sendBtn);
    $('if-issue').append(P);
    P.addEventListener('input', () => {
      errBox.textContent = ''
    })
  }
  buildIssueForm();
  (() => {
    const P = $('if-issue').firstElementChild,
      fld = id => $(id).closest('.fld'),
      where = P.querySelector(':scope>.g2'),
      privacy = P.querySelector('.issue-privacy'),
      err = P.querySelector(':scope>.err');
    const type = P.querySelector('.issue-type-chips').closest('.fld'),
      urgency = P.querySelector('.urgency-chips').closest('.fld');
    [stepCard(1, 'What happened?', [type, urgency, fld('issueDetails')]), stepCard(2, 'Where is it?', [fld('issueLandmark'), where]), stepCard(3, 'How can admins reach you?', [fld('issuePhone'), privacy])].forEach(c => P.insertBefore(c, err));
    P.classList.add('steps');
    sendBar(P, [err, P.querySelector(':scope>.btn')]);
  })();

  function receiveIssue(f) {
    const r = {
      id: +f[1],
      t: +f[2],
      name: f[3],
      type: +f[4],
      urgency: +f[5],
      details: f[6] || '',
      area: f[7] || '',
      street: f[8] || '',
      landmark: f[9] || '',
      phone: f[10] || '',
      status: +f[11] || 0,
      resolutionNote: f[12] || ''
    };
    const i = issues.findIndex(x => x.id === r.id),
      previous = i < 0 ? null : issues[i];
    if (previous && (previous.status !== r.status || previous.resolutionNote !== r.resolutionNote)) exportedResolvedIds.delete('I:' + r.id);
    if (i < 0) issues.push(r);
    else issues[i] = r;
    if (issues.length > 10) issues.shift();
    if (r.name === me && issueBusy && (!previous || (!!issueUpdate && r.details === issueUpdate))) {
      issueBusy = false;
      $('if-issue').querySelector('.btn').disabled = false;
      clearIssueForm();
      setIssueView('list');
      showSuccessScreen('issue', !!issueUpdate)
    }
    renderIssues();
    if (isAdmin && page === 'adm' && at === 'issues') renderAdmin();
    badges();
  }

  function clearIssueForm() {
    const f = $('if-issue');
    f.querySelector('textarea').value = '';
    f.querySelectorAll('input').forEach(x => x.value = '');
    f.querySelectorAll('select').forEach(x => x.value = '');
    issueTypeChoice = issueUrgencyChoice = -1;
    f.querySelectorAll('.issue-type-chips .chip,.urgency-chips .chip').forEach(x => {
      x.classList.remove('on');
      x.setAttribute('aria-checked', 'false')
    });
    const c = f.querySelector('.issue-details-count');
    if (c) c.textContent = '0 / 160'
  }

  function issueCard(r, adminActions = false) {
    const c = el('div', 'card issue-card'),
      top = el('div', 'ct'),
      meta = el('div', 'issue-tags');
    if (adminActions) {
      c.classList.add('admin-queue-card');
      c.dataset.queueStatus = String(r.status);
      c.dataset.queueSearch = (r.name + ' ' + r.details + ' ' + r.area + ' ' + r.street + ' ' + r.landmark + ' ' + (ISSUE_TYPES[r.type] || '') + ' ' + r.phone + ' ' + ISSUE_STATUS[r.status]).toLowerCase()
    }
    const urgencyLabels = adminActions ? ['Normal', 'Urgent', 'Immediate danger'] : ['Low', 'Medium', 'High'];
    meta.append(el('span', 'tag', ISSUE_TYPES[r.type] || 'Issue'), el('span', 'badge urgency-badge ' + (r.urgency === 2 ? 'b0' : r.urgency === 1 ? 'b1' : 'b2'), urgencyLabels[r.urgency] || 'Low'));
    top.append(meta, el('span', 'badge ' + (r.status === 2 ? 'b2' : r.status === 1 ? 'b1' : 'b0'), ISSUE_STATUS[r.status] || 'Open'));
    c.append(top, el('div', 'cd', r.details), el('div', 'cm', r.name + ' · ' + ago(r.t)), el('div', 'note', [r.area, r.street, r.landmark].filter(Boolean).join(' · ')));
    if (r.status === 2 && r.resolutionNote) c.append(el('div', 'issue-resolution', 'Resolution: ' + r.resolutionNote));
    if (r.phone) {
      const a = el('a', 'call', 'Call ' + r.phone);
      a.href = 'tel:' + r.phone.replace(/[^0-9+]/g, '');
      c.append(a)
    }
    if (adminActions && isAdmin) {
      const actions = el('div', 'act');
      [
        ['1', 'Start work'],
        ['2', r.status === 2 ? 'Edit resolution note' : 'Resolve'],
        ['0', 'Reopen']
      ].forEach(([s, label]) => {
        if (+s === r.status && !(+s === 2)) return;
        const b = el('button', 'sm', label);
        b.dataset.s = s;
        if (r.status === 2) actions.classList.add('done');
        b.onclick = () => {
          if (+s === 2) openIssueResolution(r);
          else send('K', 'I', r.id, s, Math.floor(Date.now() / 1000), '')
        };
        actions.append(b)
      });
      if (actions.childElementCount) c.append(actions)
    }
    return c;
  }

  function openIssueResolution(r) {
    const m = el('div');
    m.id = 'modal';
    m.setAttribute('role', 'dialog');
    m.setAttribute('aria-modal', 'true');
    const b = el('div', 'box'),
      ta = el('textarea'),
      counter = el('div', 'cn'),
      error = el('div', 'err');
    ta.maxLength = 120;
    ta.value = r.resolutionNote || '';
    ta.placeholder = 'What was done? (optional)';
    ta.setAttribute('aria-label', 'Resolution note');
    counter.textContent = bytes(ta.value) + ' / 120 bytes';
    ta.oninput = () => counter.textContent = bytes(ta.value) + ' / 120 bytes';
    const yes = el('button', 'btn', 'Mark resolved'),
      no = el('button', 'btn ghost', 'Cancel');
    yes.onclick = () => {
      const note = clean(ta.value);
      if (bytes(note) > 120) {
        error.textContent = 'Keep the resolution note under 120 bytes.';
        return
      }
      if (send('K', 'I', r.id, 2, Math.floor(Date.now() / 1000), note)) m.remove()
    };
    no.onclick = () => m.remove();
    b.append(el('h2', null, r.status === 2 ? 'Edit resolution note' : 'Resolve issue'), el('p', 'note', 'Add a short note for the person who reported it.'), ta, counter, error, yes, no);
    m.onclick = e => {
      if (e.target === m) m.remove()
    };
    m.append(b);
    document.body.append(m);
    ta.focus();
  }

  function renderIssues() {
    const box = $('il');
    if (!box) return;
    document.querySelector('#issueSeg [data-v="list"]').firstChild.nodeValue = isAdmin ? 'All reports' : 'My reports';
    box.textContent = '';
    if (!issues.length) {
      box.append(emptyState('No reports yet.'));
      return
    } [...issues].reverse().forEach(r => box.append(issueCard(r)));
  }

  // ---- notices ----
  function renderNotes() {
    const b = $('al');
    b.textContent = '';
    if (!notes.length) {
      b.append(emptyState('No announcements yet.'));
      return
    }
    [...notes].reverse().forEach(n => {
      const {
        g,
        text
      } = noteOf(n.text), d = el('div', 'card ann' + (g ? ' general' : '')), cm = el('div', 'cm', 'Administrator \u00b7 '), tm = el('span', 'tm', ago(n.t));
      tm.dataset.t = n.t;
      cm.append(tm);
      d.append(el('span', 'tag', g ? 'General' : 'Emergency'), el('div', 'cd', text), cm);
      b.append(d);
    });
  }

  // ---- admin ----
  // Admin sections. Each one also needs a branch in renderAdmin.
  const ADMIN_SECTIONS = [{
      id: 'over',
      label: 'Overview',
      icon: '<path d="M4 4h7v7H4zM13 4h7v7h-7zM4 13h7v7H4zM13 13h7v7h-7z"/>',
      desc: 'What needs attention right now.'
    },
    {
      id: 'requests',
      label: 'Help',
      icon: '<circle cx="12" cy="12" r="9"/><circle cx="12" cy="12" r="4"/>',
      desc: 'Help requests and offers. Unresolved ones are listed first.',
      count: () => [...sos.values(), ...rel.values()].filter(r => r.st !== 2).length
    },
    {
      id: 'issues',
      label: 'Issues',
      icon: '<path d="M12 3 2.5 20h19zM12 9v5M12 17h.01"/>',
      desc: 'Community reports, visible only to admins and the reporter.',
      count: () => issues.filter(r => r.status !== 2).length
    },
    {
      id: 'ann',
      label: 'Announce',
      icon: '<path d="M4 10v4h3l8 4V6l-8 4zM18 9q2 3 0 6"/>',
      desc: 'Send a message to every connected phone.'
    },
    {
      id: 'names',
      label: 'Names',
      icon: '<circle cx="12" cy="8" r="4"/><path d="M4 21q8-9 16 0"/>',
      desc: 'Username change requests.',
      count: () => nameRequests.filter(r => r.status === 0).length
    },
    {
      id: 'reports',
      label: 'Reports',
      icon: '<path d="M5 21V4h13l-3 4 3 4H5"/>',
      desc: 'Messages and people flagged by users.',
      count: () => reports.length
    },
    {
      id: 'messages',
      label: 'Messages',
      icon: '<path d="M4 5h16v11H9l-5 4z"/>',
      desc: 'The chat log, newest first.',
      count: () => un.admin
    },
    {
      id: 'calls',
      label: 'Calls',
      icon: '<path d="M5 4h4l2 5-3 2a11 11 0 0 0 5 5l2-3 5 2v4a2 2 0 0 1-2 2A16 16 0 0 1 3 6a2 2 0 0 1 2-2z"/>',
      desc: 'Monitor Keeper calls and history'
    }
  ];

  function adminCounts() {
    ADMIN_SECTIONS.forEach(x => {
      const b = document.querySelector('#ad [data-s="' + x.id + '"] .n');
      if (!b) return;
      const n = x.count ? x.count() : 0;
      b.hidden = !n;
      b.textContent = n > 99 ? '99+' : n
    })
  }

  function adminPanel(title, ...kids) {
    const p = el('div', 'panel');
    p.append(el('h3', null, title), ...kids);
    return p
  }

  function renderAdmin() {
    const f = document.activeElement,
      typing = !!f && f.classList.contains('queue-search'),
      caret = typing ? f.selectionStart : 0;
    const a = $('ad');
    a.textContent = '';
    if (!isAdmin) {
      const p = el('div', 'panel adm-login'),
        i = el('input'),
        b = el('button', 'btn', 'Unlock');
      i.type = 'password';
      i.maxLength = 16;
      i.autocomplete = 'off';
      const unlock = () => {
        if (i.value) send('A', i.value);
        i.value = ''
      };
      b.onclick = unlock;
      i.onkeydown = e => {
        if (e.key === 'Enter') unlock()
      };
      const nr = el('button', 'btn ghost', 'Request username change');
      nr.onclick = openNameRequest;
      p.append(becko('think'), el('h2', null, 'Administrator'), el('p', 'note', 'Enter the admin PIN to manage the network.'), el('label', null, 'Admin PIN'), i, b, nr);
      a.append(p);
      return;
    }
    const nav = el('div', 'adm-nav');
    nav.setAttribute('role', 'tablist');
    ADMIN_SECTIONS.forEach(x => {
      const b = el('button', at === x.id ? 'on' : null);
      b.type = 'button';
      b.dataset.s = x.id;
      b.setAttribute('role', 'tab');
      b.setAttribute('aria-selected', String(at === x.id));
      b.innerHTML = '<svg viewBox="0 0 24 24" aria-hidden="true">' + x.icon + '</svg>';
      b.append(el('span', null, x.label), el('i', 'n'));
      b.onclick = () => {
        at = x.id;
        if (at === 'messages') un.admin = 0;
        renderAdmin();
        badges()
      };
      nav.append(b);
    });
    const cur = ADMIN_SECTIONS.find(x => x.id === at) || ADMIN_SECTIONS[0],
      head = el('div', 'adm-head');
    head.append(el('h2', null, cur.label), el('p', 'note', cur.desc));
    a.append(nav, head);
    if (at === 'calls') {
      const p = el('div', 'panel');
      [
        ['Monitor calls', 'btn', 'admin'],
        ['I\u2019m a Keeper', 'btn ghost', 'keeper']
      ].forEach(([t, cls, mode]) => {
        const b = el('button', cls, t);
        b.onclick = () => {
          kGo = {
            mode,
            d: '',
            c: 'Medical'
          };
          send('G', Math.floor(Date.now() / 1000))
        };
        p.append(b)
      });
      p.append(el('p', 'note', 'Monitor shows which Keepers are available, plus the full call history.'));
      a.append(p);
    } else if (at === 'over') {
      const g = el('div', 'grid adm-stats');
      [
        ['s-req', 'Open help requests', 'hot', 'requests'],
        ['s-issues', 'Unresolved issues', 'hot', 'issues'],
        ['s-names', 'Pending name requests', 'cool', 'names'],
        ['s-on', 'Online now', 'cool']
      ].forEach(x => {
        const c = el(x[3] ? 'button' : 'div', 'stat ' + x[2]),
          v = el('b', null, '\u2014');
        v.id = x[0];
        c.append(v, el('span', null, x[1]));
        if (x[3]) c.onclick = () => {
          at = x[3];
          renderAdmin()
        };
        g.append(c);
      });
      const uc = el('div', 'meta');
      uc.id = 's-users';
      const health = el('dl', 'adm-kv');
      [
        ['s-up', 'Uptime'],
        ['s-sta', 'Wi-Fi stations'],
        ['s-heap', 'Free memory'],
        ['s-min', 'Lowest free memory'],
        ['s-store', 'Queue recovery'],
        ['s-lastsave', 'Last queue save']
      ].forEach(x => {
        const row = el('div'),
          v = el('dd', null, '\u2014');
        v.id = x[0];
        row.append(el('dt', null, x[1]), v);
        health.append(row);
      });
      const nr = el('button', 'btn ghost', 'Request username change');
      nr.onclick = openNameRequest;
      const o = el('button', 'btn ghost adm-danger', 'Leave admin mode');
      o.onclick = () => send('B');
      const zone = adminPanel('Data management', el('p', 'note', 'Permanently remove records stored on this hub.'));
      zone.classList.add('dz');
      [
        ['Q', 'Requests and reports', 'Help requests, offers and issue reports'],
        ['C', 'Chat history', 'All messages for every user'],
        ['N', 'Announcements', 'All emergency and general notices'],
        ['K', 'Call history', 'Past Keeper calls and their reports']
      ].forEach(([k, t, d]) => {
        const row = el('div', 'dz-row'),
          info = el('div'),
          btn = el('button', 'dz-btn', 'Delete');
        info.append(el('b', null, t), el('span', null, d));
        btn.setAttribute('aria-label', 'Delete ' + t.toLowerCase());
        btn.onclick = () => confirmDelete(t, d, () => send('V', k));
        row.append(info, btn);
        zone.append(row);
      });
      const nRow = el('div', 'dz-row'),
        nInfo = el('div'),
        nBtn = el('button', 'dz-btn', 'Remove');
      nInfo.append(el('b', null, 'Remove all names'), el('span', null, 'Choose what else to delete with them'));
      nBtn.setAttribute('aria-label', 'Remove all names');
      nBtn.onclick = openRemoveNames;
      nRow.append(nInfo, nBtn);
      zone.append(nRow);
      a.append(g, adminPanel('People here', uc), adminPanel('Hub health', health), zone, adminPanel('Your account', nr, o));
    } else if (at === 'requests') {
      a.append(adminQueueTools());
      const all = [...sos.values()].map(r => ({
        k: 'S',
        r
      })).concat([...rel.values()].map(r => ({
        k: 'R',
        r
      }))).sort((x, y) => ((x.r.st === 2) - (y.r.st === 2)) || (y.r.id - x.r.id));
      if (!all.length) a.append(emptyState('No help requests yet.'));
      all.forEach(x => a.append(card(x.k, x.r, true)));
      applyAdminQueueFilters();
    } else if (at === 'issues') {
      a.append(adminQueueTools());
      const sorted = [...issues].sort((x, y) => (x.status === 2) - (y.status === 2) || y.id - x.id);
      if (!sorted.length) a.append(emptyState('No community issues to review.'));
      sorted.forEach(r => a.append(issueCard(r, true)));
      applyAdminQueueFilters();
    } else if (at === 'messages') {
      un.admin = 0;
      if (!chatRecords.length) a.append(emptyState('No messages yet.'));
      const list = el('div', 'admin-msgs');
      chatRecords.filter(r => r.name).reverse().forEach(r => {
        const d = el('div', 'msg ' + (r.name === me ? 'me' : 'ot')),
          h = el('div', 'mh');
        h.append(el('b', null, r.name === me ? 'You' : r.name), el('span', null, clock(r.t)));
        d.append(h);
        if (r.reply) d.append(replyQuoteNode(r.reply));
        d.append(el('div', 'mt', r.deleted ? deletedText(r.deleted) : r.text));
        paintReactions(d, r.counts || []);
        list.append(d)
      });
      if (chatRecords.length) a.append(list);
    } else if (at === 'names') {
      if (!nameRequests.some(r => r.status === 0)) a.append(emptyState('No pending username requests.'));
      [...nameRequests].reverse().forEach(r => {
        const c = el('div', 'card'),
          top = el('div', 'ct'),
          state = ['Pending', 'Approved', 'Declined'][r.status] || 'Pending';
        top.append(el('span', 'tag', r.old + ' → ' + r.next), el('span', 'badge ' + (r.status === 0 ? 'b1' : r.status === 1 ? 'b2' : 'b0'), state));
        c.append(top, el('div', 'cm', r.reason || 'No reason provided'));
        if (r.status === 0) {
          const actions = el('div', 'act'),
            ok = el('button', 'sm', 'Approve'),
            no = el('button', 'sm', 'Decline');
          ok.onclick = () => adminNameDecision(true, r);
          no.onclick = () => adminNameDecision(false, r);
          actions.append(ok, no);
          c.append(actions)
        }
        a.append(c)
      });
    } else if (at === 'reports') {
      const blocked = [...moderation].filter(([n, s]) => s.suspended || s.terminated);
      blocked.forEach(([n, s]) => {
        const c = el('div', 'card'),
          top = el('div', 'ct'),
          actions = el('div', 'act'),
          b = el('button', 'sm', 'Restore');
        top.append(el('span', 'tag', n), el('span', 'badge ' + (s.terminated ? 'b0' : 'b1'), s.terminated ? 'Banned' : 'Suspended'));
        b.onclick = () => adminChatAction('U', n, n);
        actions.append(b);
        c.append(top, actions);
        a.append(c)
      });
      if (!reports.length && !blocked.length) a.append(emptyState('No reports received yet.'));
      [...reports].reverse().forEach(r => {
        const c = el('div', 'card rp'),
          top = el('div', 'ct'),
          info = el('dl'),
          actions = el('div', 'act');
        top.append(el('span', 'tag', r.chat ? 'Message report' : 'Person report'), el('span', 'badge b1', clock(r.t)));
        [
          ['Reported person', r.target],
          ['Reported by', r.by]
        ].concat(r.chat ? [
          ['Message', '#' + r.chat]
        ] : []).forEach(([k, v]) => {
          const row = el('div');
          row.append(el('dt', null, k), el('dd', null, v));
          info.append(row)
        });
        const button = (label, cls, action, value) => {
          const x = el('button', cls, label);
          x.onclick = () => adminChatAction(action, value, r.target);
          actions.append(x)
        };
        if (r.chat) button('Delete message', 'sm wide', 'D', String(r.chat));
        button('Suspend chat', 'sm', 'S', r.target);
        button('Ban', 'sm adm-danger', 'T', r.target);
        button('Restore chat', 'sm', 'U', r.target);
        button('Clear report', 'sm', 'C', r.target);
        c.append(top, info, el('div', 'why', r.reason), actions);
        a.append(c)
      });
    } else {
      const n = el('div', 'panel'),
        t = el('textarea'),
        nb = el('button', 'btn red', 'Send emergency'),
        gb = el('button', 'btn green', 'Send general'),
        c = el('div', 'cn');
      t.maxLength = 200;
      t.setAttribute('aria-label', 'Announcement text');
      t.placeholder = 'Write your announcement\u2026';
      t.style.marginTop = '12px';
      t.oninput = () => {
        const l = 196 - bytes(t.value);
        c.textContent = l <= 40 ? l + ' characters left' : '';
        c.className = 'cn' + (l < 0 ? ' over' : '')
      };
      const sendNote = g => {
        const v = t.value.trim();
        if (!v) return;
        if (bytes(v) > 196) {
          toast('Too long');
          return
        }
        const out = (g ? GEN : '') + v;
        previewAnnouncement(v, g, () => {
          if (send('N', out)) pendingAnnouncementText = out
        })
      };
      nb.onclick = () => sendNote(false);
      gb.onclick = () => sendNote(true);
      const row = el('div', 'adm-send');
      row.append(gb, nb);
      n.append(el('h3', null, 'Write message'), el('p', 'note', 'General is for updates. Use emergency only for danger: it sounds an alarm.'), t, c, row);
      a.append(n);
    }
    const box = typing && a.querySelector('.queue-search');
    if (box) {
      box.focus();
      box.setSelectionRange(caret, caret)
    }
    updStats();
  }

  function updStats() {
    adminCounts();
    const r = $('s-req');
    if (r) {
      let o = 0;
      sos.forEach(x => {
        if (!x.st) o++
      });
      rel.forEach(x => {
        if (!x.st) o++
      });
      r.textContent = o
    }
    const i = $('s-issues');
    if (i) i.textContent = issues.filter(x => x.status !== 2).length;
    const nr = $('s-names');
    if (nr) nr.textContent = nameRequests.filter(x => x.status === 0).length;
    const storage = $('s-store'),
      saved = $('s-lastsave');
    if (storage) storage.textContent = !stt ? 'Checking…' : !stt[5] ? 'Unavailable' : stt[8] === 2 ? 'Recovered from flash' : stt[8] === 3 ? 'Recovery failed · queue is empty' : stt[7] ? 'Saved this run · no earlier backup' : 'Ready · no saved queue';
    if (saved) saved.textContent = !stt ? 'Checking…' : !stt[5] ? 'Unavailable' : stt[6] ? new Date(stt[6] * 1000).toLocaleString() : 'No queue save yet';
    const u = $('s-users');
    if (u) {
      u.textContent = '';
      (usr.length ? usr : ['\u2014']).forEach(n => u.append(el('span', 'mchip', n)))
    }
    if (!stt || !$('s-up')) return;
    $('s-up').textContent = fmtT(stt[0]);
    $('s-sta').textContent = stt[1];
    if ($('s-on')) $('s-on').textContent = stt[4];
    $('s-heap').textContent = Math.round(stt[2] / 1024) + ' KB';
    $('s-min').textContent = Math.round(stt[3] / 1024) + ' KB';
  }

  function previewAnnouncement(text, general, sendAnnouncement) {
    const m = el('div');
    m.id = 'modal';
    m.setAttribute('role', 'dialog');
    m.setAttribute('aria-modal', 'true');
    const b = el('div', 'box');
    const preview = el('div', 'panel', text);
    preview.style.cssText = 'margin:14px 0 4px;white-space:pre-wrap;overflow-wrap:anywhere';
    const yes = el('button', 'btn ' + (general ? 'green' : 'red'), general ? 'Send general notice' : 'Send EMERGENCY alert');
    yes.onclick = () => {
      yes.disabled = true;
      sendAnnouncement();
      m.remove()
    };
    const no = el('button', 'btn ghost', 'Edit message');
    no.onclick = () => {
      m.remove();
      document.querySelector('#ad textarea')?.focus()
    };
    b.append(el('h2', null, 'Preview announcement'), el('p', 'note', general ? 'A general notice will appear on every connected device.' : 'An emergency alert with an alarm will appear on every connected device.'), preview, yes, no);
    m.onclick = e => {
      if (e.target === m) m.remove()
    };
    m.append(b);
    document.body.append(m);
    yes.focus();
  }

  // ---- navigation ----
  function setB(p, n) {
    const b = document.querySelector('nav [data-p="' + p + '"] .bd');
    b.hidden = !n;
    b.textContent = n > 9 ? '9+' : n
  }

  function setC(k, n) {
    const c = $('helpCnt');
    c.hidden = !n;
    c.textContent = n > 9 ? '9+' : n
  }

  function badges() {
    let o = 0,
      q = 0;
    sos.forEach(r => {
      if (!r.st) o++
    });
    rel.forEach(r => {
      if (!r.st) q++
    });
    setB('sos', o + q);
    setB('issue', issues.filter(r => r.status !== 2).length);
    setB('chat', un.chat);
    setB('ann', un.ann);
    setB('adm', un.admin);
    setC('H', o + q);
    updStats();
  }

  function renderAll() {
    renderHelpRequests();
    renderNotes();
    renderAdmin();
    renderIssues();
    badges();
    syncAdminFab()
  }
  const quickTourSteps = [{
      page: 'chat',
      title: 'Hi, I’m Becko!',
      copy: 'I’ll show you around. This is Chat: share updates with everyone connected.'
    },
    {
      page: 'sos',
      title: 'Help',
      copy: 'Tap the + button here to choose Request help or Offer help.'
    },
    {
      page: 'issue',
      title: 'Issues',
      copy: 'Report a local problem here and follow its progress.'
    },
    {
      page: 'ann',
      title: 'Notices',
      copy: 'Find announcements and important updates here.'
    },
    {
      page: 'adm',
      title: 'Admin',
      copy: 'Approved admins can review reports and manage the hub here.'
    }
  ];
  let quickTourStep = 0,
    quickTourPending = false,
    quickTourTimer = 0;

  function paintQuickTour() {
    const s = quickTourSteps[quickTourStep];
    $('tourCount').textContent = 'Step ' + (quickTourStep + 1) + ' of ' + quickTourSteps.length;
    $('tourTitle').textContent = s.title;
    $('tourCopy').textContent = s.copy;
    $('tourBack').disabled = quickTourStep === 0;
    $('tourNext').textContent = quickTourStep === quickTourSteps.length - 1 ? 'Start chatting' : 'Next';
    animateTour();
  }

  function animateTour() {
    const guide = $('tourGuide'),
      body = guide.querySelector('.tour-guide-body'),
      i = quickTourStep;
    const m = becko(['happy', 'care', 'worried', 'panic', 'think'][i % 5]);
    m.setAttribute('class', 'tour-mascot move' + (i % 5));
    guide.querySelector('.tour-mascot').replaceWith(m);
    let dots = body.querySelector('.tour-dots');
    if (!dots) {
      dots = el('div', 'tour-dots');
      body.querySelector('.tour-controls').before(dots)
    }
    dots.replaceChildren(...quickTourSteps.map((x, n) => el('i', n === i ? 'on' : n < i ? 'seen' : null)));
    body.classList.remove('enter');
    void body.offsetWidth;
    body.classList.add('enter');
  }

  function showQuickTourStep() {
    const s = quickTourSteps[quickTourStep];
    go(s.page);
    paintQuickTour();
    $('tour').hidden = false;
    document.body.classList.add('touring');
    $('tourNext').focus();
  }

  function startQuickTour() {
    quickTourPending = true;
    clearTimeout(quickTourTimer);
    const attempt = () => {
      if (!quickTourPending || !joined) return;
      if (document.querySelector('#modal')) {
        quickTourTimer = setTimeout(attempt, 350);
        return
      }
      quickTourPending = false;
      quickTourStep = 0;
      showQuickTourStep();
      $('tourNext').focus()
    };
    quickTourTimer = setTimeout(attempt, 350);
  }

  function closeQuickTour() {
    quickTourPending = false;
    clearTimeout(quickTourTimer);
    $('tour').hidden = true;
    document.body.classList.remove('touring')
  }

  function finishQuickTour() {
    closeQuickTour();
    go('chat');
    log.scrollTop = log.scrollHeight
  }
  $('tourNext').onclick = () => {
    if (quickTourStep >= quickTourSteps.length - 1) {
      finishQuickTour();
      return
    }
    quickTourStep++;
    showQuickTourStep()
  };
  $('tourBack').onclick = () => {
    if (quickTourStep > 0) {
      quickTourStep--;
      showQuickTourStep()
    }
  };
  $('tourSkip').onclick = finishQuickTour;
  $('mi').addEventListener('input', () => {
    $('chatCount').hidden = [...$('mi').value].length < 400
  });
  document.addEventListener('keydown', e => {
    if ($('tour').hidden) return;
    if (e.key === 'Escape') {
      finishQuickTour();
      return
    }
    if (e.key === 'ArrowRight') $('tourNext').click();
    if (e.key === 'ArrowLeft' && quickTourStep > 0) $('tourBack').click()
  });

  // shown on every visit to Help
  function showFabHint(show) {
    const h = document.querySelector('#helpFab .hf-hint');
    clearTimeout(h.timer);
    h.hidden = !show;
    if (show) h.timer = setTimeout(() => {
      h.hidden = true
    }, 6000)
  }

  function go(p) {
    page = p;
    document.querySelectorAll('.page').forEach(x => x.classList.toggle('on', x.id === 'p-' + p));
    $('helpFab').hidden = p !== 'sos';
    showFabHint(p === 'sos');
    document.querySelectorAll('nav button[data-p]').forEach(x => {
      x.classList.toggle('active', x.dataset.p === p);
      x.toggleAttribute('aria-current', x.dataset.p === p)
    });
    if (p === 'chat') {
      un.chat = 0;
      log.scrollTop = log.scrollHeight
    }
    if (p === 'adm' && isAdmin && at === 'messages') un.admin = 0;
    if (p === 'ann') un.ann = 0;
    badges();
  }
  document.querySelectorAll('nav button[data-p]').forEach(b => b.onclick = () => go(b.dataset.p));
  const navBar = document.querySelector('nav'),
    touchNav = window.matchMedia('(hover: none) and (pointer: coarse)');
  let navFocusViewport = 0,
    navBlurTimer = 0;

  function isKeyboardField(e) {
    return e instanceof HTMLTextAreaElement || (e instanceof HTMLInputElement && !['button', 'checkbox', 'radio', 'submit', 'reset', 'range', 'color', 'file', 'hidden'].includes(e.type))
  }

  function restoreNavAfterKeyboard() {
    clearTimeout(navBlurTimer);
    document.body.classList.remove('keyboard-open');
    navBar.inert = false;
    navBar.removeAttribute('aria-hidden');
    navFocusViewport = 0
  }
  document.addEventListener('focusin', e => {
    if (!touchNav.matches || !isKeyboardField(e.target)) return;
    clearTimeout(navBlurTimer);
    navFocusViewport = window.visualViewport ? window.visualViewport.height : innerHeight;
    document.body.classList.add('keyboard-open');
  });
  document.addEventListener('focusout', () => {
    if (!document.body.classList.contains('keyboard-open')) return;
    navBlurTimer = setTimeout(() => {
      if (!isKeyboardField(document.activeElement)) restoreNavAfterKeyboard()
    }, 100);
  });
  if (window.visualViewport) window.visualViewport.addEventListener('resize', () => {
    if (navFocusViewport && window.visualViewport.height >= navFocusViewport - 70) restoreNavAfterKeyboard();
  });

  // Draggable announcement button for admins.
  let fabDrag = null,
    fabSuppressClick = false,
    fabRestored = false;

  function fabClamp(x, y) {
    const f = $('adminAnnounceFab'),
      nav = document.querySelector('nav'),
      w = f.offsetWidth || 56,
      h = f.offsetHeight || 56,
      navTop = nav ? nav.getBoundingClientRect().top : innerHeight - 80;
    return {
      x: Math.max(12, Math.min(innerWidth - w - 12, x)),
      y: Math.max(12, Math.min(navTop - h - 10, y))
    }
  }

  function fabPlace(x, y) {
    const p = fabClamp(x, y),
      f = $('adminAnnounceFab');
    f.style.left = p.x + 'px';
    f.style.top = p.y + 'px';
    f.style.right = 'auto';
    f.style.bottom = 'auto'
  }

  function syncAdminFab() {
    const f = $('adminAnnounceFab');
    f.hidden = !isAdmin;
    if (!isAdmin || fabRestored) return;
    fabRestored = true;
    try {
      const p = JSON.parse(localStorage.getItem('rn_announce_fab') || 'null');
      if (p && Number.isFinite(p.x) && Number.isFinite(p.y)) fabPlace(p.x, p.y)
    } catch (e) {}
  }
  const announceFab = $('adminAnnounceFab');
  announceFab.addEventListener('pointerdown', e => {
    if (!isAdmin || e.button !== 0) return;
    const r = announceFab.getBoundingClientRect();
    fabDrag = {
      id: e.pointerId,
      x: e.clientX,
      y: e.clientY,
      left: r.left,
      top: r.top,
      moved: false
    };
    announceFab.setPointerCapture(e.pointerId)
  });
  announceFab.addEventListener('pointermove', e => {
    if (!fabDrag || e.pointerId !== fabDrag.id) return;
    const dx = e.clientX - fabDrag.x,
      dy = e.clientY - fabDrag.y;
    if (!fabDrag.moved && Math.hypot(dx, dy) < 7) return;
    fabDrag.moved = true;
    fabPlace(fabDrag.left + dx, fabDrag.top + dy)
  });
  announceFab.addEventListener('pointerup', e => {
    if (!fabDrag || e.pointerId !== fabDrag.id) return;
    if (fabDrag.moved) {
      const r = announceFab.getBoundingClientRect();
      try {
        localStorage.setItem('rn_announce_fab', JSON.stringify({
          x: r.left,
          y: r.top
        }))
      } catch (err) {}
      fabSuppressClick = true;
      setTimeout(() => fabSuppressClick = false, 300)
    }
    fabDrag = null
  });
  announceFab.addEventListener('pointercancel', () => {
    fabDrag = null
  });
  announceFab.addEventListener('click', e => {
    e.preventDefault();
    if (fabSuppressClick || !isAdmin) return;
    at = 'ann';
    go('adm');
    renderAdmin()
  });
  window.addEventListener('resize', () => {
    if (isAdmin && !fabDrag) {
      const f = $('adminAnnounceFab'),
        r = f.getBoundingClientRect();
      if (f.style.left) fabPlace(r.left, r.top)
    }
  });

  // ---- built-in logo if the icon file is missing ----
  document.querySelectorAll('.logo .brand-icon').forEach(img => {
    const fail = () => {
      img.hidden = true;
      img.nextElementSibling.removeAttribute('hidden')
    };
    img.addEventListener('error', fail);
    if (img.complete && !img.naturalWidth) fail()
  });

  // ---- join screen ----
  function doJoin() {
    unlock();
    const n = $('nm').value.trim();
    if (nameLocked) {
      me = n;
      send('J', n, deviceId, nameEpoch);
      return
    }
    if (!/^[A-Za-z0-9 _.\-]{1,16}$/.test(n)) {
      $('jerr').textContent = 'Use 1\u201316 letters, numbers, spaces, _ . -';
      return
    }
    $('jerr').textContent = '';
    const m = el('div');
    m.id = 'modal';
    m.setAttribute('role', 'dialog');
    m.setAttribute('aria-modal', 'true');
    const b = el('div', 'box');
    b.append(el('h2', null, 'Confirm your name'), el('p', 'note', 'Use your real name. It locks to this phone after you join.'));
    const label = el('label');
    label.style.display = 'flex';
    label.style.alignItems = 'center';
    label.style.gap = '10px';
    label.style.marginTop = '18px';
    const ck = el('input');
    ck.type = 'checkbox';
    ck.style.width = '20px';
    ck.style.minHeight = '20px';
    ck.style.margin = '0';
    label.append(ck, el('span', null, 'I confirm this is my real name.'));
    b.append(label);
    const yes = el('button', 'btn', 'Confirm and join');
    yes.disabled = true;
    yes.onclick = () => {
      m.remove();
      me = n;
      send('J', n, deviceId, nameEpoch)
    };
    const no = el('button', 'btn ghost', 'Go back');
    no.onclick = () => m.remove();
    ck.onchange = () => yes.disabled = !ck.checked;
    b.append(yes, no);
    m.onclick = e => {
      if (e.target === m) m.remove()
    };
    m.append(b);
    document.body.append(m);
    ck.focus();
  }
  $('jbtn').onclick = doJoin;
  $('nreq-start').onclick = () => {
    if (nameLocked) openNameRequest()
  };
  $('nm').onkeydown = e => {
    if (e.key === 'Enter') doJoin()
  };
  try {
    const saved = localStorage.getItem('rn_name') || '';
    $('nm').value = saved;
    nameLocked = !!saved || localStorage.getItem('rn_name_locked') === '1';
    if (nameLocked) {
      $('nm').readOnly = true;
      $('nm').setAttribute('aria-readonly', 'true')
    }
  } catch (e) {}
  // Returning from the call page: rejoin and skip the join screen.
  // The name and phone id come back in the link.
  if (/^#back&/.test(location.hash)) {
    const h = new URLSearchParams(location.hash.slice(6)),
      n = h.get('n'),
      i = h.get('i'),
      ep = h.get('e');
    if (n) {
      $('nm').value = n;
      nameLocked = true;
      $('nm').readOnly = true;
      $('nm').setAttribute('aria-readonly', 'true')
    }
    if (/^[a-f0-9]{32}$/.test(i || '')) deviceId = i;
    if (/^\d+$/.test(ep || '')) nameEpoch = ep;
    try {
      if (n) {
        localStorage.setItem('rn_name', n);
        localStorage.setItem('rn_name_locked', '1')
      }
      localStorage.setItem('rn_device_id', deviceId);
      localStorage.setItem('rn_epoch', nameEpoch)
    } catch (e) {}
  }
  if (/^#(back|help=)/.test(location.hash) && nameLocked && $('nm').value) {
    me = $('nm').value;
    wasJoined = true;
    $('join').hidden = true;
    $('app').hidden = false;
    if (location.hash.startsWith('#back')) history.replaceState(null, '', location.pathname);
  }
  $('ms').onclick = sendChat;
  $('mi').onkeydown = e => {
    if (e.key === 'Enter') {
      e.preventDefault();
      sendChat()
    }
  };
  updateChatCount();
  renderAll();
  connect();
})();
  </script>
</body>
</html>)RN";

#pragma once
#include <Arduino.h>

const char DASHBOARD_HTML[] PROGMEM = R"DASHBOARD_7F3A(

<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Smart Home Automation System</title>
<style>
:root {
  color-scheme:dark;
  --bg:#09111c;
  --panel:#111e2c;
  --line:#293a4b;
  --text:#edf4fb;
  --muted:#95a9bd;
  --accent:#73edcc;
  --danger:#ff657b;
}
* { box-sizing:border-box }
body {
  margin:0;
  background:var(--bg);
  color:var(--text);
  font-family:system-ui,sans-serif;
}
button,input { font:inherit }
button { cursor:pointer }
button:focus-visible,input:focus-visible {
  outline:3px solid var(--accent);
  outline-offset:4px;
}
header {
  max-width:1400px;
  margin:auto;
  padding:26px 28px;
  display:flex;
  align-items:center;
  justify-content:space-between;
  gap:15px;
}
.brand { font-size:20px; font-weight:750; letter-spacing:3px }
.brand span { color:var(--accent) }
.sub { color:var(--muted); font-size:12px; margin-top:7px }
.badge {
  padding:9px 13px;
  border:1px solid var(--line);
  border-radius:30px;
  font-size:12px;
}
main {
  max-width:1400px;
  margin:auto;
  padding:0 28px 28px;
  display:grid;
  grid-template-columns:minmax(0,1fr) 340px;
  gap:22px;
}
.viewport,.card {
  background:var(--panel);
  border:1px solid var(--line);
  border-radius:22px;
}
.viewport { overflow:hidden; min-width:0 }
.heading { padding:25px 26px 0 }
.eyebrow {
  font-size:11px;
  letter-spacing:2px;
  text-transform:uppercase;
  color:var(--accent);
}
h1 { font-size:29px; margin:8px 0 }
h2 { font-size:17px; margin:0 }
p { color:var(--muted); font-size:13px; line-height:1.6 }
.scene {
  height:490px;
  display:flex;
  align-items:center;
  justify-content:center;
  perspective:1000px;
  background:
    radial-gradient(ellipse at center,#21423c66,transparent 65%),
    linear-gradient(#ffffff04 1px,transparent 1px),
    linear-gradient(90deg,#ffffff04 1px,transparent 1px);
  background-size:auto,28px 28px,28px 28px;
}
.house {
  --scale:1;
  width:400px;
  height:350px;
  flex-shrink:0;
  position:relative;
  transform-style:preserve-3d;
  transform:scale(var(--scale)) rotateX(55deg) rotateZ(var(--angle,-32deg));
}
.foundation {
  position:absolute;
  inset:-12px;
  background:#172637;
  border:2px solid #688394;
  border-radius:5px;
  transform:translateZ(-9px);
  box-shadow:18px 25px 45px #0009;
}
.room {
  --glow:0;
  position:absolute;
  border:2px solid #839aab;
  background:#263746;
  transform-style:preserve-3d;
}
.room::before,.room::after {
  content:"";
  position:absolute;
  background:linear-gradient(#668394ee,#364e60ee);
  border:1px solid #97b2c3;
  pointer-events:none;
}
.room::before {
  width:100%;
  height:65px;
  left:0;
  top:-65px;
  transform-origin:bottom;
  transform:rotateX(-90deg);
}
.room::after {
  height:100%;
  width:65px;
  left:-65px;
  top:0;
  transform-origin:right;
  transform:rotateY(90deg);
}
#room-kitchen { left:0; top:0; width:200px; height:165px }
#room-bed { left:200px; top:0; width:200px; height:165px }
#room-hall { left:0; top:165px; width:400px; height:185px }
.illumination {
  position:absolute;
  inset:0;
  background:radial-gradient(ellipse,#ffeab3cc,#ffd77922);
  opacity:var(--glow);
  pointer-events:none;
  transition:opacity .2s;
}
.room.alarm {
  border-color:var(--danger);
  box-shadow:inset 0 0 45px #ff345477,0 0 25px #ff345455;
}
.room.alarm::before,.room.alarm::after { background:#a43c50bb }
.room.stale { border-style:dashed }
.room-name,.room-state {
  position:absolute;
  bottom:9px;
  transform:translateZ(3px);
}
.room-name { left:11px; font-size:11px; font-weight:750; letter-spacing:1px }
.room-state { right:8px; font-size:9px; color:#d8e6ef }
.furniture {
  position:absolute;
  border:2px solid #aac2ca;
  border-radius:5px;
  transform:translateZ(9px);
  box-shadow:5px 7px 0 #08121e99;
}
.counter { left:12px; top:12px; width:145px; height:37px; background:#b5c8c5 }
.stove {
  position:absolute;
  left:10px; top:5px; width:42px; height:24px;
  border-radius:3px;
  background:
    radial-gradient(circle at 25% 50%,#17232c 5px,transparent 6px),
    radial-gradient(circle at 75% 50%,#17232c 5px,transparent 6px),
    #72858a;
}
.sink {
  position:absolute;
  right:10px; top:5px; width:38px; height:23px;
  background:#526b79;
  border:3px solid #e0e9e7;
  border-radius:5px;
}
.table {
  left:27px; top:83px; width:72px; height:42px;
  background:#b29270; border-color:#dfc6a9;
}
.bed {
  left:52px; top:27px; width:95px; height:102px;
  background:linear-gradient(#e7e9df 30%,#8ba7b9 30%);
  border-color:#d6dedb;
}
.pillow {
  position:absolute; top:5px; width:32px; height:19px;
  background:#fff8e9; border-radius:4px;
}
.pillow:first-child { left:7px }
.pillow:last-child { right:7px }
.rug {
  position:absolute; left:95px; top:45px;
  width:190px; height:103px; border-radius:30px;
  background:repeating-linear-gradient(
    90deg,#46616b,#46616b 6px,#405860 6px,#405860 9px);
}
.sofa {
  left:35px; top:24px; width:145px; height:47px;
  border:7px solid #789490; background:#456b67;
}
.sofa::after {
  content:""; position:absolute; left:-7px; top:28px;
  width:42px; height:46px; border-radius:5px;
  background:#567f77; border:4px solid #789490;
}
.coffee {
  left:160px; top:91px; width:77px; height:37px;
  background:#c4a982; border-color:#e5d2b3;
}
.tv {
  right:24px; top:20px; width:16px; height:100px;
  background:#07101c; border-color:#536c81;
}
.fan {
  position:absolute; right:20px; top:83px;
  width:37px; height:37px;
  border:2px solid #c6d9df; border-radius:50%;
  display:grid; place-items:center;
  transform:translateZ(20px);
  background:#1c3444;
}
.rotor {
  width:27px; height:27px; border-radius:50%;
  background:conic-gradient(
    #7dedce 0deg 50deg,transparent 50deg 120deg,
    #7dedce 120deg 170deg,transparent 170deg 240deg,
    #7dedce 240deg 290deg,transparent 290deg 360deg);
  animation:spin 1s linear infinite;
  animation-play-state:paused;
}
@keyframes spin { to { transform:rotate(360deg) } }
.view-controls {
  padding:0 25px 22px;
  display:flex; gap:12px; align-items:center;
  color:var(--muted); font-size:12px;
}
.view-controls input { flex:1; min-width:0 }
[hidden] { display:none !important }
button {
  background:#213748; color:var(--text);
  border:1px solid #395268; border-radius:9px;
  padding:8px 12px;
}
aside { display:grid; gap:14px; align-content:start }
.card { padding:19px }
.card-title {
  display:flex; align-items:center; justify-content:space-between;
  gap:10px; margin-bottom:15px;
}
.sensor {
  font-size:11px; color:var(--muted);
  padding:5px 8px; border:1px solid var(--line); border-radius:20px;
}
.sensor[data-state="safe"] { color:var(--accent) }
.sensor[data-state="danger"] { color:var(--danger); border-color:#9e4454 }
.control + .control { margin-top:17px }
.control label {
  display:flex; justify-content:space-between;
  font-size:12px; margin-bottom:10px; color:#c1d1df;
}
output { color:var(--accent) }
input[type="range"] { width:100%; accent-color:var(--accent); cursor:pointer }
input:disabled { opacity:.4; cursor:not-allowed }
.gas-heading {
  display:flex; justify-content:space-between;
  font-size:12px; color:var(--muted); margin-top:18px;
}
meter { width:100%; height:15px; margin-top:7px }
.notice {
  margin-top:14px; padding:12px; border-radius:10px;
  background:#0b1723; font-size:12px; line-height:1.5;
  color:var(--muted);
}
.notice.danger { color:#ffc2cb; background:#512131 }
#command { min-height:20px; font-size:11px; color:var(--muted) }
@media(max-width:1000px) {
  main { grid-template-columns:1fr }
  aside { grid-template-columns:repeat(3,minmax(0,1fr)) }
  .status-card { grid-column:1/-1 }
}
@media(max-width:650px) {
  header { padding:20px 16px }
  main { padding:0 12px 20px }
  aside { grid-template-columns:1fr }
  .scene { height:370px }
  .house { --scale:.65 }
  .heading { padding:20px 18px 0 }
  h1 { font-size:24px }
}
@media(prefers-reduced-motion:reduce) {
  *,*::before,*::after { animation:none!important; transition:none!important }
}

/* Cozy, colorful dollhouse. Everything is local to the ESP8266. */
:root { --bg:#101a24; --panel:#192834; --line:#354853; --accent:#9be3bb; --muted:#b1c2cc }
body { background:radial-gradient(ellipse at 15% 0%,#29433d,transparent 55%),var(--bg) }
.viewport,.card { box-shadow:0 14px 40px #0002 }
.brand span { color:#ffcb83 }
.eyebrow { color:#ffcb83 }
.scene { background:radial-gradient(ellipse at center,#739b7355,transparent 68%),linear-gradient(#ffffff03 1px,transparent 1px),linear-gradient(90deg,#ffffff03 1px,transparent 1px); background-size:auto,28px 28px,28px 28px }
.foundation { inset:-20px; background:#eee2c6; border:3px solid #cdb68f; box-shadow:0 7px 0 #bca27c,0 14px 0 #8f795c,24px 35px 45px #0006 }
.room { border-color:#b7ac91; background:repeating-linear-gradient(0deg,#d9ab79 0 22px,#bb895e 22px 23px,#e3ba88 23px 45px,#bb895e 45px 46px) }
.room::before,.room::after { border-color:#e9dcc4; background:linear-gradient(#f4e7cd 0 78%,#d9c5a0 78% 85%,#f8edd8 85%); box-shadow:inset 0 5px 0 #fff5 }
#room-kitchen { background:repeating-conic-gradient(#eae4ca 0% 25%,#acc4ad 0% 50%) 0 0/34px 34px }
#room-kitchen::before,#room-kitchen::after { background:linear-gradient(#d2e4c6 0 80%,#93bba0 80% 88%,#f0efd5 88%) }
#room-bed::before,#room-bed::after { background:linear-gradient(#dfc9e3 0 80%,#ae92bb 80% 88%,#f6e9ee 88%) }
#room-hall::before,#room-hall::after { background:linear-gradient(#f4dfbf 0 80%,#cdac82 80% 88%,#fbedd3 88%) }
.room-name,.room-state { background:#233d3eea; color:#fff7e7; border-radius:5px; padding:4px 6px; bottom:5px; font-size:9px; letter-spacing:.4px; transform:translateZ(25px) }
.room-name { left:5px }
.room-state { right:5px; font-size:8px }
.furniture { border-color:#f2dfbd; box-shadow:4px 6px 0 #725a4555,7px 10px 12px #573e3325 }
.counter { background:linear-gradient(90deg,#fff7df,#e5e3cf); border-color:#fff4d5; box-shadow:0 7px 0 #62998a,4px 10px 0 #3c6b5d; transform:translateZ(15px) }
.sink { background:#8fc4d0; border-color:#b9cad0; box-shadow:inset 2px 3px 0 #527982 }
.table { background:#e7b16d; border-color:#ffdc9d; border-radius:12px; transform:translateZ(15px) }
.table::after { content:''; position:absolute; width:23px; height:23px; top:6px; left:24px; border-radius:50%; border:3px solid #fff5d4; background:radial-gradient(circle at 30% 40%,#ed7051 0 4px,transparent 5px),radial-gradient(circle at 70% 55%,#f7ba3f 0 5px,transparent 6px),#94b45d }
.chair { position:absolute; width:23px; height:19px; background:#e87860; border:3px solid #f8b694; border-radius:6px; transform:translateZ(8px); box-shadow:3px 4px 0 #734e3b55 }
.chair.one { left:49px; top:60px }.chair.two { left:49px; top:130px }
.bed { background:linear-gradient(#fff2db 0 28%,#da7e8b 28% 68%,#dba847 68% 85%,#efbd62 85%); border-color:#f4d6be; box-shadow:0 7px 0 #af795c,6px 11px 12px #65472f44; transform:translateZ(16px) }
.pillow { background:#fff7e6; box-shadow:0 2px 0 #c9b3a2 }
.bed::after { content:''; position:absolute; left:0; right:0; top:35px; height:29px; background:repeating-linear-gradient(90deg,transparent 0 14px,#fff3 14px 16px); border-top:2px solid #f1aab4 }
.bed-mat { position:absolute; left:35px; top:20px; width:128px; height:119px; background:repeating-linear-gradient(90deg,#ebd5b7 0 5px,#cdb2bb 5px 7px); border-radius:13px; transform:translateZ(1px) }
.nightstand { left:161px; top:38px; width:25px; height:31px; background:#bd895e; border-color:#e7be8b }
.lamp { position:absolute; width:18px; height:18px; border-radius:50%; background:#ffe8a6; border:3px solid #fff3cd; box-shadow:0 2px 0 #b59a63; transform:translateZ(8px); left:1px; top:2px }
.rug { left:78px; top:37px; width:221px; height:113px; background:repeating-linear-gradient(90deg,#e4a459 0 11px,#efc78e 11px 15px,#6d9991 15px 20px,#f3dfb5 20px 25px); border:5px solid #f1dcb7; border-radius:19px; transform:translateZ(1px) }
.sofa { background:#248e88; border-color:#60b5a2; box-shadow:0 6px 0 #286b64,5px 10px 12px #473e3a44; transform:translateZ(15px) }
.sofa::after { background:#319b8b; border-color:#60b5a2 }
.cushion { position:absolute; top:3px; width:24px; height:24px; border-radius:5px; box-shadow:2px 3px 0 #174e5544; transform:rotate(10deg); background:#f3bd58 }
.cushion.one { left:10px }.cushion.two { left:55px; background:#f29681; transform:rotate(-9deg) }.cushion.three { right:8px; background:#fff0cb }
.coffee { border-radius:18px; background:#f1c98b; border-color:#ffe1af; transform:translateZ(13px) }
.book { position:absolute; width:23px; height:15px; left:9px; top:8px; background:#db755e; border-left:4px solid #a44443; border-bottom:2px solid #fff2d5; transform:rotate(-12deg) }
.cup { position:absolute; width:10px; height:10px; right:12px; top:8px; border:3px solid #fff7e7; border-radius:50%; background:#835435 }
.tv { background:linear-gradient(135deg,#143956,#62afbd 45%,#b5e0d1 48%,#475693 75%); border-color:#253a49; box-shadow:4px 5px 0 #9f7b56; transform:translateZ(17px) }
.plant { position:absolute; width:21px; height:24px; background:#d5885c; border:3px solid #efb382; border-radius:5px 5px 9px 9px; transform:translateZ(17px); box-shadow:3px 5px 0 #69594344 }
.plant::before { content:''; position:absolute; width:31px; height:31px; left:-8px; top:-15px; background:radial-gradient(ellipse at 25% 45%,#75b879 0 28%,transparent 30%),radial-gradient(ellipse at 70% 30%,#398b61 0 31%,transparent 33%),radial-gradient(ellipse at 65% 75%,#a1c96b 0 29%,transparent 31%); transform:translateZ(8px) }
.kitchen-plant { right:8px; top:18px }.bed-plant { left:12px; top:20px }.hall-plant { right:30px; bottom:31px }
.sideboard { left:17px; top:109px; width:41px; height:33px; background:#c9915a; border-color:#f0c58c }
.sideboard::after { content:''; position:absolute; inset:6px; background:repeating-linear-gradient(90deg,#d9735f 0 5px,#ffe1a3 5px 8px,#6eaca1 8px 13px,#fff0cd 13px 16px) }
.wall-art { position:absolute; width:41px; height:33px; left:120px; top:-39px; border:4px solid #fff3d9; background:radial-gradient(circle at 70% 30%,#ffcc68 0 6px,transparent 7px),linear-gradient(150deg,#83c3bd 45%,#df8b76 46% 65%,#80985f 66%); transform-origin:bottom; transform:rotateX(-90deg); box-shadow:0 0 0 2px #b88d61 }
.window { position:absolute; left:42px; top:-49px; width:60px; height:43px; border:4px solid #fff6dd; background:linear-gradient(90deg,transparent 46%,#fff6dd 46% 54%,transparent 54%),linear-gradient(transparent 46%,#fff6dd 46% 54%,transparent 54%),linear-gradient(#7bb9ca,#d3eece); transform-origin:bottom; transform:rotateX(-90deg); box-shadow:0 0 0 2px #8aa598 }
.window::before,.window::after { content:''; position:absolute; top:-4px; height:45px; width:10px; background:repeating-linear-gradient(90deg,#e8ad71 0 3px,#f6d09a 3px 5px); border-radius:0 0 4px 4px }
.window::before { left:-10px }.window::after { right:-10px }
.fan { background:#f9ead0; border-color:#c4ac89 }.rotor { background:conic-gradient(#438d80 0deg 50deg,transparent 50deg 120deg,#438d80 120deg 170deg,transparent 170deg 240deg,#438d80 240deg 290deg,transparent 290deg 360deg) }
.illumination { transform:translateZ(23px); background:radial-gradient(ellipse,#fff4ac88,#ffd57722); border-radius:3px }
.room.alarm::before,.room.alarm::after { background:#ad4054 }
.room.alarm .room-state { background:#a32540; color:white }
aside .card:nth-child(1) { border-top:3px solid #90c5a2 } aside .card:nth-child(2) { border-top:3px solid #c4a3d4 } aside .card:nth-child(3) { border-top:3px solid #efbd77 }
@media(max-width:380px) { .house { --scale:.55 }.scene { height:330px }.view-controls { padding-left:12px; padding-right:12px; gap:7px } }


/* Integrated dual-board dashboard */
header,main,.dashboard-width{max-width:1440px}
header{padding-top:24px;padding-bottom:22px}
body{background:radial-gradient(ellipse at 0% 0%,#263e38,transparent 45%),#101a24}
main{align-items:start;gap:20px}
.viewport,.card{border-radius:18px}
.heading h1{font-size:32px;letter-spacing:-1px}
.scene{height:440px}
.header-status{display:flex;align-items:center;gap:8px;flex-wrap:wrap;justify-content:flex-end}
.pill{border:1px solid var(--line);border-radius:30px;padding:7px 11px;font-size:11px;color:var(--muted)}
.pill.good{color:#9be3bb}.pill.bad{color:#ff91a2;border-color:#894553}.pill.demo{color:#ffcb83;background:#ffcb8310}
.dashboard-width{margin:auto;padding:0 28px 22px}
.summary-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:14px}
.summary{padding:18px 20px;background:#192834;border:1px solid var(--line);border-radius:14px}
.small-label{font-size:10px;letter-spacing:1.5px;text-transform:uppercase;color:var(--muted)}
.summary strong{display:block;margin-top:9px;font-size:24px;font-weight:600}
.summary small{display:block;color:var(--muted);font-size:11px;margin-top:5px}
#overview-alert{margin-bottom:15px}
.module-grid{display:grid;grid-template-columns:1.25fr 1fr 1fr;gap:18px}
.module-grid .card{min-width:0;padding:23px}
.module-icon{color:#ffcb83;margin-right:8px}
.module-title{display:flex;justify-content:space-between;align-items:start;gap:10px}
.module-title h2{font-size:18px;margin-top:7px}
.metric-row{display:flex;gap:25px;margin:22px 0}
.metric-row strong{display:block;font-size:30px;font-weight:550;letter-spacing:-1px}
.metric-row small{color:var(--muted);font-size:11px}
.perimeter{position:relative;min-height:295px;margin:18px 0;background:radial-gradient(ellipse,#28433c55,transparent 70%);display:grid;grid-template-columns:1fr 1.15fr 1fr;grid-template-rows:1fr 1fr 1fr;gap:8px;align-items:center}
.zone{border:1px solid #3a6050;background:#21382f;border-radius:11px;padding:10px 6px;text-align:center;font-size:11px}
.zone b{display:block;font-size:18px;margin:4px 0}.zone small{font-size:9px}
.zone[data-state="occupied"]{background:#443b26;border-color:#8d7444;color:#ffd393}
.zone[data-state="danger"]{background:#4c2531;border-color:#f77990;color:#ffb9c5}
.zone[data-state="unknown"]{background:#26303b;border:1px dashed #758491;color:#aebac3}
#zone-front{grid-area:3/2}#zone-back{grid-area:1/2}#zone-left{grid-area:2/1}#zone-right{grid-area:2/3}
.perimeter-home{grid-area:2/2;text-align:center;font-size:28px;color:#ffdcad}.perimeter-home small{display:block;font-size:9px;letter-spacing:1px;color:var(--muted)}
.wave{width:100%;height:60px;color:#9be3bb;margin:18px 0 8px}
.wave polyline{fill:none;stroke:currentColor;stroke-width:2}
#quake-card.active .wave{color:var(--danger)}
.rack-scene{height:135px;position:relative;overflow:hidden;background:linear-gradient(90deg,#293d46 0 42%,#36504955 42%);border-radius:12px;margin:18px 0}
.shelter{position:absolute;left:10px;top:10px;font-size:9px;letter-spacing:1px;color:#c3d4db}
.outdoor{position:absolute;right:10px;top:10px;font-size:9px;letter-spacing:1px;color:#c3d4db}
.rail{position:absolute;left:18px;right:18px;top:52px;height:3px;background:#a2b9b3}
.clothes{position:absolute;left:10%;top:48px;display:flex;gap:7px;transition:left 1s ease}
.clothes.out{left:57%}
.clothes span{display:block;width:22px;height:40px;background:#e5b371;border-top:7px solid #344d4d;border-radius:2px 2px 6px 6px}
.clothes span:nth-child(2){background:#b898c5}.clothes span:nth-child(3){background:#80bcb0}
.rack-scene.raining{background:repeating-linear-gradient(110deg,transparent 0 24px,#88d0ed33 25px 26px,transparent 27px 45px),linear-gradient(90deg,#293d46 0 42%,#294e6855 42%)}
.button-row{display:flex;gap:7px;flex-wrap:wrap;margin-top:14px}
button.selected{background:#9be3bb;color:#12281d;border-color:#9be3bb}
button:disabled{cursor:not-allowed;opacity:.4}
select,input[type="number"]{background:#101e29;border:1px solid #415363;color:var(--text);border-radius:7px;padding:8px;width:100%;font:inherit}
.simulation{margin-top:18px;border:1px dashed #6f654d;border-radius:14px;background:#1d292e;padding:18px 22px}
summary{cursor:pointer;font-size:13px;color:#ffcb83}
.sim-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:15px;margin-top:20px}
.sim-grid label{font-size:12px;color:var(--muted);display:block}
.sim-grid label input:not([type="checkbox"]){margin-top:8px}
.sim-checks{display:flex;flex-wrap:wrap;gap:18px;margin-top:20px;font-size:12px}
.sim-checks label{display:flex;align-items:center;gap:5px}
.activity{margin-top:18px;display:grid;grid-template-columns:1fr 1fr;gap:18px}
.event-list{list-style:none;padding:0;margin:16px 0 0;max-height:165px;overflow:auto}
.event-list li{display:flex;gap:13px;padding:8px 0;border-top:1px solid #ffffff0b;font-size:11px}
.event-list time{color:var(--muted);flex-shrink:0}
.network-flow{display:flex;align-items:center;gap:10px;margin:20px 0}
.network-node{flex:1;border:1px solid var(--line);border-radius:10px;padding:13px;font-size:12px}
.network-node small{display:block;font-size:10px;color:var(--muted);margin-top:6px}
.note{font-size:11px;line-height:1.6;color:var(--muted)}
footer{font-size:11px;color:var(--muted);text-align:center;padding:10px 10px 25px}
@media(max-width:1100px){.module-grid{grid-template-columns:1fr 1fr}.security-card{grid-column:1/-1}.perimeter{max-width:450px;margin:10px auto}.scene{height:420px}}
@media(max-width:650px){.dashboard-width{padding:0 12px 16px}.summary-grid{grid-template-columns:1fr 1fr;gap:8px}.summary{padding:13px}.summary strong{font-size:20px}.module-grid,.activity{grid-template-columns:1fr}.sim-grid{grid-template-columns:1fr 1fr}.header-status{justify-content:flex-start}header{align-items:flex-start;flex-direction:column}.scene{height:350px}.heading h1{font-size:27px}.network-flow{gap:5px}.network-node{padding:10px}.summary-grid small{font-size:10px}}


/* Full-width house stage and live scene effects */
main{display:block;padding-bottom:20px}
main>.viewport{width:100%;margin-bottom:18px}
main>aside{grid-template-columns:repeat(4,minmax(0,1fr));align-items:stretch}
main>aside .status-card{grid-column:auto}
main>aside .card{min-width:0}
.scene{position:relative;height:560px;overflow:hidden}
.house-motion{width:400px;height:350px;flex-shrink:0;transform-style:preserve-3d}
.house{--scale:.9;left:-35px}
.house-motion.shaking{animation:house-shake .38s ease-in-out infinite}
@keyframes house-shake{0%,100%{transform:translate(0,0)}20%{transform:translate(-4px,1px)}45%{transform:translate(4px,-2px)}70%{transform:translate(-3px,-1px)}}
.garden{position:absolute;left:-90px;top:-90px;width:680px;height:550px;border:3px solid #63866d;border-radius:24px;background:repeating-linear-gradient(90deg,#4b7058 0 25px,#4f765c 25px 50px);transform:translateZ(-22px);box-shadow:0 10px 0 #35523e,12px 24px 30px #0004}
.garden-path{position:absolute;left:145px;top:360px;width:95px;height:96px;background:repeating-linear-gradient(0deg,#c5bda6 0 20px,#a4a089 21px 23px);transform:translateZ(-19px)}
.side-marker{position:absolute;color:#e3ecd8;font-size:10px;letter-spacing:2px;transform:translateZ(-16px)}
.side-marker.front{left:165px;top:425px}.side-marker.back{left:165px;top:-73px}
.side-marker.left{left:-82px;top:135px;writing-mode:vertical-rl}.side-marker.right{left:562px;top:90px;writing-mode:vertical-rl}
.outside-rack{position:absolute;left:425px;top:185px;width:125px;height:140px;transform-style:preserve-3d;transform:translateZ(-12px)}
.rack-deck{position:absolute;inset:0;background:repeating-linear-gradient(0deg,#ad9372 0 15px,#8e775d 16px 18px);border:3px solid #e0c4a0}
.rack-canopy{position:absolute;left:0;top:0;width:125px;height:60px;transform:translateZ(85px);background:repeating-linear-gradient(90deg,#d7e5ce 0 17px,#70978d 17px 34px);border:3px solid #c4d6b7;opacity:.88}
.rack-post{position:absolute;top:0;width:5px;height:85px;background:#e9d7b5;transform-origin:top;transform:rotateX(90deg)}
.rack-post.first{left:0}.rack-post.last{right:0}
.rack-carriage{position:absolute;top:14px;left:12px;width:100px;height:55px;transform-style:preserve-3d;transform:translateZ(57px);transition:top 1.3s ease}
.outside-rack.extended .rack-carriage{top:85px}
.rack-bar{position:absolute;left:0;right:0;top:0;height:4px;background:#e3e9dc}
.rack-garment{position:absolute;top:3px;width:22px;height:40px;transform-origin:top;transform:rotateX(-80deg);border-radius:2px 2px 6px 6px;background:#efa764;border-top:5px solid #e6e9dc;animation:laundry-sway 3s ease-in-out infinite}
.rack-garment:nth-child(2){left:5px}.rack-garment:nth-child(3){left:38px;background:#af92c4;animation-delay:-1s}.rack-garment:nth-child(4){left:70px;background:#7dcdb6;animation-delay:-2s}
@keyframes laundry-sway{50%{transform:rotateX(-65deg) rotateY(6deg)}}
.rack-world-label{position:absolute;left:-12px;top:153px;white-space:nowrap;padding:5px 7px;background:#182e27;color:#e8edcf;border:1px solid #95b197;border-radius:4px;font-size:9px;transform:translateZ(5px)}
.outside-rack.unknown{opacity:.35}
.scene-fire{position:absolute;left:35%;top:15%;width:70px;height:85px;transform-style:preserve-3d;transform-origin:center bottom;transform:translateZ(20px) rotateX(-70deg);pointer-events:none;display:none}
.room.on-fire .scene-fire{display:block}
.scene-fire i{position:absolute;bottom:0;left:20px;width:34px;height:65px;border-radius:70% 10% 65% 40%;background:linear-gradient(20deg,#fff4a1,#ffae37 45%,#f05732 80%);box-shadow:0 0 23px #ff753c99;transform:rotate(-20deg);transform-origin:bottom;animation:flame-dance .7s ease-in-out infinite alternate}
.scene-fire i:nth-child(2){left:0;width:29px;height:47px;animation-delay:-.3s}
.scene-fire i:nth-child(3){left:43px;width:24px;height:51px;animation-delay:-.5s}
@keyframes flame-dance{to{transform:rotate(5deg) scale(.8,1.16);filter:brightness(1.2)}}
.gas-cloud{position:absolute;inset:15px;transform:translateZ(75px);pointer-events:none;display:none}
.room.gas-leak .gas-cloud{display:block}
.gas-cloud i{position:absolute;width:80px;height:65px;border-radius:50%;background:radial-gradient(ellipse,#d1e57cbb,#99bc5d55 50%,transparent 72%);animation:gas-drift 3s ease-in-out infinite;opacity:.6}
.gas-cloud i:nth-child(2){left:60px;top:22px;animation-delay:-1s}.gas-cloud i:nth-child(3){left:25px;top:55px;animation-delay:-2s}
@keyframes gas-drift{0%,100%{transform:translate(0,0) scale(.75);opacity:.4}50%{transform:translate(-15px,-25px) scale(1.3);opacity:.9}}
.rain-layer{position:absolute;inset:0;pointer-events:none;z-index:5;overflow:hidden;display:none}
.scene.raining .rain-layer{display:block;background:linear-gradient(#5292b418,transparent)}
.rain-layer i{position:absolute;top:-30px;left:var(--x);height:28px;width:1px;background:linear-gradient(transparent,#a1dbf2cc);animation:rain-fall var(--speed) linear infinite;animation-delay:var(--delay)}
@keyframes rain-fall{to{transform:translate(-90px,620px)}}
.detected-object{position:absolute;width:30px;height:30px;transform:translateZ(12px);transform-style:preserve-3d;display:none}
.detected-object.visible{display:block}
.object-cube{position:absolute;inset:0;background:#d7b272;border:1px solid #ffe0a3;transform:translateZ(30px);transform-style:preserve-3d;box-shadow:0 0 22px #fbd59466}
.object-cube::before,.object-cube::after{content:"";position:absolute;background:#a7834c;border:1px solid #dbb778;transform-origin:bottom}
.object-cube::before{width:30px;height:30px;left:-1px;top:29px;transform-origin:top;transform:rotateX(-90deg)}
.object-cube::after{width:30px;height:30px;left:29px;top:-1px;transform-origin:left;transform:rotateY(90deg);background:#bd9758}
.object-ring{position:absolute;inset:-13px;border:2px solid #efc16c;border-radius:50%;transform:translateZ(-15px);animation:security-pulse 2s ease-out infinite}
.detected-object.critical .object-cube{background:#f37687;border-color:#ffd0d6}
.detected-object.critical .object-cube::before,.detected-object.critical .object-cube::after{background:#ad485b;border-color:#fa91a2}
.detected-object.critical .object-ring{border-color:#ff718d}
@keyframes security-pulse{to{scale:1.6;opacity:.15}}
.object-label{position:absolute;top:45px;left:-28px;min-width:88px;text-align:center;font-size:9px;padding:4px;background:#253529;color:#ffe2a3;border-radius:4px;white-space:nowrap;transform:translateZ(35px)}
.detected-object.critical .object-label{background:#542535;color:#ffd1da}
.scene-legend{display:flex;flex-wrap:wrap;gap:10px;align-items:center;padding:0 25px 16px;color:var(--muted);font-size:11px}
.scene-legend span{padding:6px 9px;background:#0e1d27;border-radius:6px}
.scene-legend span.active{color:#ffc6a1;background:#472f2d}
.scene-tools{display:flex;flex-wrap:wrap;gap:8px;padding:0 25px 15px}
.scene-tools button{font-size:11px;padding:7px 10px}
.effects-paused .scene *{animation-play-state:paused!important}
.board-row{display:flex;gap:12px;align-items:center;padding:15px 0;border-bottom:1px solid #ffffff10;font-size:12px}
.board-row:last-of-type{border-bottom:0}
.board-dot{width:8px;height:8px;background:#88939b;border-radius:50%;flex-shrink:0}
.board-row.online .board-dot{background:#9be3bb;box-shadow:0 0 10px #9be3bb44}
.board-row.offline .board-dot{background:#ff718d}
.board-copy{flex:1}.board-copy strong{display:block;font-weight:550}
.board-copy small{display:block;color:var(--muted);font-size:10px;margin-top:5px}
.board-state{font-size:11px;color:#9be3bb}.board-row.offline .board-state{color:#ff91a2}
.camera-card{margin-top:18px;padding:0;overflow:hidden;display:grid;grid-template-columns:minmax(0,1.7fr) minmax(250px,.7fr)}
.camera-frame{position:relative;min-height:360px;background:#191a18;display:grid;place-items:center;overflow:hidden}
.camera-frame img{display:none;width:100%;height:100%;min-height:360px;object-fit:cover;background:#191a18}
.camera-frame.streaming img{display:block}
.camera-placeholder{color:#d9ded3;text-align:center;font:11px 'Courier New',monospace;letter-spacing:1.4px;text-transform:uppercase}
.camera-placeholder::before{content:'◎';display:block;font:54px Georgia,serif;color:#83c9aa;margin-bottom:10px}
.camera-frame.streaming .camera-placeholder{display:none}
.camera-frame::before,.camera-frame::after{content:'';position:absolute;width:38px;height:38px;z-index:2;pointer-events:none}
.camera-frame::before{top:18px;left:18px;border-top:2px solid #9ce3c2;border-left:2px solid #9ce3c2}
.camera-frame::after{right:18px;bottom:18px;border-right:2px solid #9ce3c2;border-bottom:2px solid #9ce3c2}
.camera-live{position:absolute;z-index:3;left:18px;bottom:18px;background:#f5f4f0;color:#315b48;padding:6px 8px;font:9px 'Courier New',monospace;letter-spacing:1px}
.camera-copy{padding:28px;display:flex;flex-direction:column;justify-content:space-between}
.camera-copy h2{font-size:26px;margin:9px 0 12px}.camera-copy p{font-size:11px;line-height:1.7}
.camera-meta{border-top:1px solid #d7d8d2;margin-top:22px;padding-top:15px;font:10px 'Courier New',monospace;color:#657169;line-height:1.8}
.camera-actions{display:flex;gap:8px;flex-wrap:wrap;margin-top:20px}.camera-actions button{flex:1;min-width:120px}
.camera-card.offline{border-color:#d5aaa2}.camera-card.offline .camera-live{background:#fff0eb;color:#9b3029}
@media(max-width:1000px){main>aside{grid-template-columns:repeat(2,minmax(0,1fr))}.scene{height:520px}.house{--scale:.8}}
@media(max-width:650px){main>aside{grid-template-columns:1fr}.scene{height:370px}.house{--scale:.44;left:-15px}.scene-legend,.scene-tools{padding-left:14px;padding-right:14px}.view-controls{flex-wrap:wrap;padding:0 14px 18px}.view-controls input{min-width:100px}.scene-tools button{flex:1}.scene-legend{gap:5px}.scene-legend span{font-size:10px}.camera-card{grid-template-columns:1fr}.camera-frame,.camera-frame img{min-height:230px}.camera-copy{padding:20px}}
@media(prefers-reduced-motion:reduce){.house-motion.shaking{animation:none}.scene-fire i,.gas-cloud i{opacity:.85}.object-ring{opacity:.7}}
@media(min-width:651px) and (max-width:800px){.house{--scale:.65}.scene{height:470px}}
@media(max-width:450px){.house{--scale:.37;left:-12px}}
@media(max-width:360px){.house{--scale:.32;left:-10px}}


/* Editorial theme — house model retains its original palette and geometry. */
:root{color-scheme:light;--bg:#f5f4f0;--panel:#fff;--line:#cfceca;--text:#191a18;--muted:#6b6f6b;--accent:#087e67;--danger:#b83835}
body{background:#f5f4f0;color:#191a18;font-family:Arial,Helvetica,sans-serif}
header{max-width:none;background:#191a18;color:#fafaf5;padding:15px max(28px,calc((100vw - 1384px)/2));border-bottom:1px solid #343733}
header .brand{font-family:Georgia,'Times New Roman',serif;font-size:19px;letter-spacing:2px}
header .brand span{color:#9ce3c2}
header .sub{color:#b5b8b0;font-size:10px;letter-spacing:.4px;margin-top:4px}
.pill{border-radius:0;border-color:#494d47;font:10px 'Courier New',monospace;letter-spacing:.4px}
.pill.good{color:#a5e5c7}.pill.bad{color:#ffaba2}.pill.demo{background:transparent;color:#e7d3a3}
.editorial-intro{padding-top:34px;padding-bottom:23px}
.editorial-intro h1{font-family:Georgia,'Times New Roman',serif;font-size:clamp(30px,4vw,48px);font-weight:500;line-height:1.02;letter-spacing:-1.4px;font-variant:small-caps;margin:12px 0}
.editorial-intro p{max-width:620px;margin:10px 0 0;font-size:12px}
.editorial-intro .eyebrow{display:inline-block;border:1px solid #a8d8c4;padding:5px 7px;background:#eaf6ee;color:#08765c;font-size:9px}
.summary-grid{gap:12px}
.summary{background:#fff;border:1px solid #cfceca;border-radius:0;box-shadow:0 1px 0 #00000008;padding:17px 19px}
.small-label,.eyebrow{font:9px 'Courier New',monospace;letter-spacing:1.6px;color:#087e67;text-transform:uppercase}
.summary strong{font-family:Georgia,'Times New Roman',serif;font-size:25px;font-weight:500;letter-spacing:-.4px}
.summary small{font-size:10px;color:#657169}
.viewport,.card{border:1px solid #cfceca;border-radius:0;background:#fff;box-shadow:none}
.heading{padding:21px 23px 0}
.heading h2{font-family:Georgia,'Times New Roman',serif;font-size:27px;font-weight:500;font-variant:small-caps;letter-spacing:-.5px;margin:8px 0}
h2{font-family:Georgia,'Times New Roman',serif;font-weight:500;font-variant:small-caps}
.heading p{font-size:11px;margin:7px 0 16px}
p,.note{color:#6b6f6b}
.scene{background:radial-gradient(ellipse at center,#e3e7dccc,transparent 68%),linear-gradient(#24282407 1px,transparent 1px),linear-gradient(90deg,#24282407 1px,transparent 1px),#f2f2ed;background-size:auto,28px 28px,28px 28px;border-top:1px solid #e0e0d8;border-bottom:1px solid #e0e0d8}
.house{--bg:#101a24;--panel:#192834;--line:#354853;--text:#edf4fb;--muted:#b1c2cc;--accent:#9be3bb;--danger:#ff657b;font-family:system-ui,sans-serif;color:#edf4fb}
.scene-legend{padding-top:14px;color:#626b63}
.scene-legend span{background:#f0f3ed;color:#526450;border:1px solid #d6ddd1;border-radius:0;font:10px 'Courier New',monospace}
.scene-legend span.active{background:#fff0e4;border-color:#e3bba0;color:#8e3d23}
button{border-radius:0;background:#1b1c19;color:#fff;border:1px solid #1b1c19;font-size:12px;padding:9px 13px}
button:hover:not(:disabled){background:#374139;border-color:#374139}
button.selected{background:#e2f3e8;color:#075e49;border-color:#86bda6}
button:focus-visible,input:focus-visible{outline-color:#087e67}
.scene-tools button{background:#fff;color:#333d33;border:1px solid #c9cdc5}
.scene-tools button:hover:not(:disabled){background:#e7eee5;color:#174d3c}
.view-controls{color:#586057;font-size:11px}
input[type="range"]{accent-color:#16866b}
.control label{color:#49534a}
output{color:#08765c}
.sensor{border-radius:0;background:#f7f8f4;border:1px solid #d9ddd4;color:#647164;font:10px 'Courier New',monospace}
.sensor[data-state="safe"]{background:#eaf7ee;color:#086a51;border-color:#c0dfcd}
.sensor[data-state="danger"]{background:#fff0eb;color:#a12f29;border-color:#e2b9ae}
.notice{background:#f0f2eb;color:#445343;border:1px solid #dce2d5;border-radius:0;font-size:11px;margin-top:12px}
.notice.danger{background:#fff0eb;color:#972e28;border-color:#e0b7ad}
#overview-alert{margin-top:0;margin-bottom:12px}
.module-grid{gap:16px;border-top:1px solid #c9ccc3;padding-top:20px}
.module-grid .card{padding:20px}
.module-title h2{font-size:20px}
.metric-row strong{font-family:Georgia,'Times New Roman',serif;font-weight:400;font-size:31px}
.metric-row small{font-size:10px}
.perimeter{background:radial-gradient(ellipse,#e8efe2,transparent 75%)}
.zone{background:#f3f6ee;border:1px solid #c1d2bc;color:#38543d;border-radius:0}
.zone[data-state="occupied"]{background:#fff4d9;border-color:#d6bd7a;color:#79500b}
.zone[data-state="danger"]{background:#ffebe5;border-color:#d8917e;color:#9b2d26}
.zone[data-state="unknown"]{background:#f3f3f1;border-color:#bfc2b9;color:#72776c}
.perimeter-home{color:#637858}.perimeter-home small{color:#73846b}
.rack-scene{border-radius:0}
.wave{color:#16836b}
.simulation{background:#f0f0e9;border:1px solid #c9ccc1;border-radius:0}
summary{color:#315c4b;font:11px 'Courier New',monospace}
.sim-grid label,.sim-checks{color:#515e52}
select,input[type="number"]{background:#fff;color:#222b23;border:1px solid #c3cbbf;border-radius:0}
.activity{border-top:1px solid #c9ccc3;padding-top:20px}
.event-list li{border-top-color:#e0e4db;color:#3a443b;font-size:11px}
.event-list time{color:#7a8075;font-family:'Courier New',monospace;font-size:10px}
.activity>.card:last-child{background:#191a18;color:#f2f3ed;border-color:#191a18;--muted:#b0b7aa}
.activity>.card:last-child .eyebrow{color:#9ce3c2}
.activity>.card:last-child p{color:#b0b7aa}
.board-row{border-bottom-color:#43473f}
.board-state{font-family:'Courier New',monospace}
footer{font:10px 'Courier New',monospace;border-top:1px solid #d7dad0;padding-top:20px;color:#788071;letter-spacing:.5px}
@media(max-width:650px){header{padding:14px 16px}.editorial-intro{padding-top:25px}.summary strong{font-size:21px}.heading h2{font-size:24px}.module-grid .card{padding:17px}.pill{font-size:9px}.summary{padding:13px}}
/* Layered, tapered flame silhouettes replace the rounded flame blobs. */
.scene-fire .fire-art{width:70px;height:85px;overflow:visible}
.fire-aura{opacity:.32;animation:fire-glow 1.8s ease-in-out infinite alternate}
.fire-smoke{fill:#6f7779;opacity:0;animation:smoke-rise 2.8s ease-out infinite}
.fire-smoke.second{animation-delay:-1.4s}
.fire-shell{transform-origin:36px 86px;animation:fire-flicker 1.1s ease-in-out infinite alternate}
.fire-inner{transform-origin:36px 86px;animation:fire-flicker .8s ease-in-out -.35s infinite alternate-reverse}
.fire-core{transform-origin:36px 86px;animation:fire-glow .6s ease-in-out infinite alternate}
.fire-ember{fill:#ffc260;opacity:0;animation:ember-rise 1.9s linear infinite}
.fire-ember.e2{animation-delay:-.7s}.fire-ember.e3{animation-delay:-1.2s}
@keyframes fire-flicker{0%{transform:scale(.96,1) skewX(-2deg)}50%{transform:scale(1.03,.94) skewX(1deg)}100%{transform:scale(.92,1.06) skewX(3deg)}}
@keyframes fire-glow{to{opacity:.65}}
@keyframes smoke-rise{0%{transform:translate(0,0) scale(.7);opacity:0}30%{opacity:.16}100%{transform:translate(8px,-35px) scale(1.4);opacity:0}}
@keyframes ember-rise{10%{opacity:.85}100%{transform:translate(7px,-45px);opacity:0}}


/* Contextual alert cards. Clothing-rack cards retain their current theme. */
.summary.alert-card,.card.alert-card{background:#fff0ed;border-color:#cf8176;box-shadow:inset 0 3px 0 #b94335}
.summary.alert-card strong,.card.alert-card h2{color:#9e2d23}
.summary.alert-card small,.card.alert-card .note{color:#874a42}
.summary[data-climate="hot"]{background:#fff0ed;border-color:#cf8176;box-shadow:inset 0 3px 0 #b94335}
.summary[data-climate="hot"] strong{color:#9e2d23}
.summary[data-climate="cold"]{background:#eaf3ff;border-color:#8aaed8;box-shadow:inset 0 3px 0 #3d76b6}
.summary[data-climate="cold"] strong{color:#235c9c}
header .brand{font-size:15px;letter-spacing:1px}
@media(max-width:650px){header .brand{font-size:13px;letter-spacing:.5px}}
/* Solid furniture: top surfaces with independently shaded vertical faces. */
.furniture,.pillow,.cushion,.chair,.book,.lamp,.solid-part{transform-style:preserve-3d;overflow:visible}
.furniture{box-shadow:none;border-radius:2px}
.solid-face{position:absolute;pointer-events:none;box-sizing:border-box;border:1px solid #00000012;background:var(--solid-side,#aa8260);backface-visibility:visible}
.solid-face.front,.solid-face.back{left:0;width:100%;height:var(--solid-depth);transform-origin:top;transform:rotateX(-90deg)}
.solid-face.front{top:100%}.solid-face.back{top:0;background:var(--solid-dark,#856246)}
.solid-face.left,.solid-face.right{top:0;height:100%;width:var(--solid-depth);transform-origin:left;transform:rotateY(90deg)}
.solid-face.left{left:0;background:var(--solid-dark,#856246)}.solid-face.right{left:100%}
.counter{transform:translateZ(31px);border-width:2px}
.counter>.solid-face.front{background:repeating-linear-gradient(90deg,#729f91 0 31px,#416e62 32px 34px)}
.counter>.solid-face.front::after{content:'';position:absolute;left:8px;right:8px;top:6px;height:3px;background:repeating-linear-gradient(90deg,#d6dbba 0 12px,transparent 12px 33px)}
.table{transform:translateZ(25px);border-radius:3px}
.coffee{transform:translateZ(19px);border-radius:3px}
.solid-leg{position:absolute;width:5px;height:5px;background:#ba9263;transform:translateZ(-4px);transform-style:preserve-3d}
.bed{transform:translateZ(25px);border-radius:3px}
.bed>.pillow{transform:translateZ(6px);box-shadow:none;border-radius:3px}
.bed>.pillow:nth-child(2){right:7px;left:auto}
.bed::after{transform:translateZ(1px)}
.bed-headboard{position:absolute;left:-3px;right:-3px;top:-6px;height:9px;background:#d2a780;border:2px solid #eccbab;transform:translateZ(23px);transform-style:preserve-3d}
.nightstand{transform:translateZ(22px)}
.nightstand>.solid-face.front{background:linear-gradient(#af8058 0 44%,#765339 45% 49%,#af8058 50%)}
.nightstand>.solid-face.front::after{content:'';position:absolute;left:9px;top:5px;width:5px;height:2px;background:#e8d3ac;box-shadow:0 10px 0 #e8d3ac}
.lamp{transform:translateZ(17px);box-shadow:none;background:#ffe4a1}
.sofa{transform:translateZ(20px);border-width:3px;border-radius:3px;background:repeating-linear-gradient(90deg,#459d8e 0 43px,#2e786d 44px 46px)}
.sofa::after{display:none}
.sofa-back{position:absolute;left:-3px;right:-3px;top:-4px;height:10px;background:#75b6a2;border:2px solid #90c9b6;transform:translateZ(23px);transform-style:preserve-3d}
.sofa-arm{position:absolute;top:0;width:10px;height:41px;background:#79b8a5;border:2px solid #91cab6;transform:translateZ(12px);transform-style:preserve-3d}
.sofa-arm.a{left:-5px}.sofa-arm.b{right:-5px}
.sofa-chaise{position:absolute;left:-3px;top:37px;width:42px;height:38px;background:#459d8e;border:3px solid #77b6a1;transform:translateZ(0);transform-style:preserve-3d}
.cushion{top:13px;width:22px;height:22px;transform:translateZ(7px) rotate(10deg);box-shadow:none;border-radius:3px}
.cushion.two{transform:translateZ(7px) rotate(-9deg)}
.sideboard{transform:translateZ(24px);background:#d6a46e}
.sideboard::after{display:none}
.sideboard>.solid-face.front{background:repeating-linear-gradient(90deg,#d9735f 0 5px,#ffe1a3 5px 8px,#6eaca1 8px 13px,#fff0cd 13px 16px);border:4px solid #a9794d}
.chair{transform:translateZ(14px);border-radius:2px;box-shadow:none}
.chair-back{position:absolute;left:-3px;right:-3px;top:-3px;height:5px;background:#edaa85;border:1px solid #ffd1a5;transform:translateZ(20px);transform-style:preserve-3d}
.book{transform:translateZ(3px) rotate(-12deg)}
.tv{transform:translateZ(12px);background:#c59661;border-color:#e0ba86;box-shadow:none;border-radius:2px}
.tv-screen{position:absolute;left:7px;top:4px;width:43px;height:84px;border:3px solid #243441;border-radius:2px;background:linear-gradient(145deg,#16364e,#63a8bb 45%,#b7dccc 46%,#57658b 76%);transform-origin:left center;transform:translateZ(5px) rotateY(-90deg);transform-style:preserve-3d}
</style>
</head>
<body>
<header>
  <div>
    <div class="brand"><span>⌂</span> SMART HOME AUTOMATION SYSTEM</div>
    <div class="sub">Your home, at a glance</div>
  </div>
  <div class="header-status"><span id="board8266" class="pill">ESP8266</span><span id="board32" class="pill">ESP32</span><span id="boardcam" class="pill">ESP32-CAM</span><span id="connection" class="pill demo">SIMULATION</span></div>
</header>

<section class="dashboard-width editorial-intro"><div class="eyebrow">Residential intelligence / Live dashboard</div><h1>Smart Home<br>Automation System</h1><p>A connected view of your home. Monitor the rooms, watch the perimeter, and stay ahead of the weather.</p></section>
<section class="dashboard-width" aria-label="Home summary"><div id="overview-alert" class="notice" role="status" aria-live="polite"></div><div class="summary-grid"><div class="summary"><span class="small-label">Home status</span><strong id="summary-home">—</strong><small id="summary-home-note">Waiting for readings</small></div><div class="summary"><span class="small-label">Indoor climate</span><strong id="summary-climate">—</strong><small id="summary-climate-note">Waiting for readings</small></div><div class="summary"><span class="small-label">Perimeter security</span><strong id="summary-security">—</strong><small id="summary-security-note">Waiting for readings</small></div><div class="summary"><span class="small-label">Clothing rack</span><strong id="summary-rack">—</strong><small id="summary-rack-note">Waiting for readings</small></div></div></section><main>
<section class="viewport" aria-label="3D house overview">
  <div class="heading">
    <div class="eyebrow">Home overview / Floor 01</div>
    <h2>Your home, in view.</h2>
    <p>Room by room. Inside and out. Your whole home, connected.</p>
  </div>

  <div class="scene" id="world-scene">
    <div class="rain-layer" id="rain-layer" aria-hidden="true"></div>
    <div class="house-motion" id="house-motion"><div id="house" class="house">
      <div class="garden"></div><div class="garden-path"></div>
<span class="side-marker front" aria-hidden="true">FRONT</span><div id="object-front" class="detected-object" aria-hidden="true"><div class="object-ring"></div><div class="object-cube"></div><span class="object-label" id="object-label-front"></span></div>
<span class="side-marker back" aria-hidden="true">BACK</span><div id="object-back" class="detected-object" aria-hidden="true"><div class="object-ring"></div><div class="object-cube"></div><span class="object-label" id="object-label-back"></span></div>
<span class="side-marker left" aria-hidden="true">LEFT</span><div id="object-left" class="detected-object" aria-hidden="true"><div class="object-ring"></div><div class="object-cube"></div><span class="object-label" id="object-label-left"></span></div>
<span class="side-marker right" aria-hidden="true">RIGHT</span><div id="object-right" class="detected-object" aria-hidden="true"><div class="object-ring"></div><div class="object-cube"></div><span class="object-label" id="object-label-right"></span></div>
      <div class="outside-rack" id="outside-rack" aria-hidden="true">
        <div class="rack-deck"></div><div class="rack-post first"></div><div class="rack-post last"></div>
        <div class="rack-carriage"><div class="rack-bar"></div><i class="rack-garment"></i><i class="rack-garment"></i><i class="rack-garment"></i></div>
        <div class="rack-canopy"></div><span class="rack-world-label" id="rack-world-label">CLOTHING RACK</span>
      </div>
      <div class="foundation"></div>

      <div class="room stale" id="room-kitchen"><div class="gas-cloud" aria-hidden="true"><i></i><i></i><i></i></div>
        <div class="illumination"></div><div class="scene-fire" aria-hidden="true"><svg class="fire-art" viewBox="0 0 72 100" xmlns="http://www.w3.org/2000/svg">
<defs><radialGradient id="flame-1-glow"><stop stop-color="#ffb13e" stop-opacity=".8"/><stop offset="1" stop-color="#ff762b" stop-opacity="0"/></radialGradient><linearGradient id="flame-1-outer" x1="0" y1="1" x2=".2" y2="0"><stop stop-color="#ffbc47"/><stop offset=".55" stop-color="#f46d21"/><stop offset="1" stop-color="#cf3921"/></linearGradient><linearGradient id="flame-1-inner" x1="0" y1="1" x2="0" y2="0"><stop stop-color="#fff8c1"/><stop offset=".6" stop-color="#ffd35b"/><stop offset="1" stop-color="#ffa12c"/></linearGradient></defs>
<ellipse class="fire-aura" cx="36" cy="83" rx="39" ry="20" fill="url(#flame-1-glow)"/>
<ellipse class="fire-smoke" cx="32" cy="28" rx="10" ry="13"/><ellipse class="fire-smoke second" cx="41" cy="32" rx="8" ry="10"/>
<path class="fire-shell" fill="url(#flame-1-outer)" d="M36 90 C17 92 8 81 12 65 C14 56 21 51 20 39 C28 45 27 51 30 54 C35 43 28 33 35 22 C39 16 43 12 41 4 C54 17 55 31 48 43 C44 50 48 56 51 58 C55 53 56 49 55 44 C65 54 66 66 61 77 C56 87 47 91 36 90 Z"/>
<path class="fire-inner" fill="url(#flame-1-inner)" d="M36 89 C23 89 18 79 23 68 C26 63 30 61 30 53 C35 58 36 63 35 67 C44 59 41 52 45 45 C49 56 45 66 49 71 C55 80 48 89 36 89 Z"/>
<path class="fire-core" fill="#fff4be" d="M36 89 C29 88 27 83 31 77 C34 73 35 72 35 67 C40 72 39 76 42 80 C45 85 41 90 36 89 Z"/>
<circle class="fire-ember" cx="23" cy="51" r="1.2"/><circle class="fire-ember e2" cx="47" cy="47" r=".9"/><circle class="fire-ember e3" cx="37" cy="40" r="1"/>
</svg></div>
        <div class="furniture counter">
          <div class="stove"></div><div class="sink"></div>
        </div>
        <div class="window" aria-hidden="true"></div>
        <div class="chair one" aria-hidden="true"></div><div class="chair two" aria-hidden="true"></div>
        <div class="furniture table"></div>
        <div class="plant kitchen-plant" aria-hidden="true"></div>
        <div class="fan"><div id="rotor" class="rotor"></div></div>
        <span class="room-name">KITCHEN</span>
        <span class="room-state" id="state-kitchen">UNKNOWN</span>
      </div>

      <div class="room stale" id="room-bed">
        <div class="illumination"></div><div class="scene-fire" aria-hidden="true"><svg class="fire-art" viewBox="0 0 72 100" xmlns="http://www.w3.org/2000/svg">
<defs><radialGradient id="flame-2-glow"><stop stop-color="#ffb13e" stop-opacity=".8"/><stop offset="1" stop-color="#ff762b" stop-opacity="0"/></radialGradient><linearGradient id="flame-2-outer" x1="0" y1="1" x2=".2" y2="0"><stop stop-color="#ffbc47"/><stop offset=".55" stop-color="#f46d21"/><stop offset="1" stop-color="#cf3921"/></linearGradient><linearGradient id="flame-2-inner" x1="0" y1="1" x2="0" y2="0"><stop stop-color="#fff8c1"/><stop offset=".6" stop-color="#ffd35b"/><stop offset="1" stop-color="#ffa12c"/></linearGradient></defs>
<ellipse class="fire-aura" cx="36" cy="83" rx="39" ry="20" fill="url(#flame-2-glow)"/>
<ellipse class="fire-smoke" cx="32" cy="28" rx="10" ry="13"/><ellipse class="fire-smoke second" cx="41" cy="32" rx="8" ry="10"/>
<path class="fire-shell" fill="url(#flame-2-outer)" d="M36 90 C17 92 8 81 12 65 C14 56 21 51 20 39 C28 45 27 51 30 54 C35 43 28 33 35 22 C39 16 43 12 41 4 C54 17 55 31 48 43 C44 50 48 56 51 58 C55 53 56 49 55 44 C65 54 66 66 61 77 C56 87 47 91 36 90 Z"/>
<path class="fire-inner" fill="url(#flame-2-inner)" d="M36 89 C23 89 18 79 23 68 C26 63 30 61 30 53 C35 58 36 63 35 67 C44 59 41 52 45 45 C49 56 45 66 49 71 C55 80 48 89 36 89 Z"/>
<path class="fire-core" fill="#fff4be" d="M36 89 C29 88 27 83 31 77 C34 73 35 72 35 67 C40 72 39 76 42 80 C45 85 41 90 36 89 Z"/>
<circle class="fire-ember" cx="23" cy="51" r="1.2"/><circle class="fire-ember e2" cx="47" cy="47" r=".9"/><circle class="fire-ember e3" cx="37" cy="40" r="1"/>
</svg></div>
        <div class="bed-mat" aria-hidden="true"></div>
        <div class="wall-art" aria-hidden="true"></div>
        <div class="plant bed-plant" aria-hidden="true"></div>
        <div class="furniture nightstand" aria-hidden="true"><div class="lamp"></div></div>
        <div class="furniture bed">
          <div class="pillow"></div><div class="pillow"></div>
        </div>
        <span class="room-name">BEDROOM</span>
        <span class="room-state" id="state-bed">UNKNOWN</span>
      </div>

      <div class="room stale" id="room-hall">
        <div class="illumination"></div><div class="scene-fire" aria-hidden="true"><svg class="fire-art" viewBox="0 0 72 100" xmlns="http://www.w3.org/2000/svg">
<defs><radialGradient id="flame-3-glow"><stop stop-color="#ffb13e" stop-opacity=".8"/><stop offset="1" stop-color="#ff762b" stop-opacity="0"/></radialGradient><linearGradient id="flame-3-outer" x1="0" y1="1" x2=".2" y2="0"><stop stop-color="#ffbc47"/><stop offset=".55" stop-color="#f46d21"/><stop offset="1" stop-color="#cf3921"/></linearGradient><linearGradient id="flame-3-inner" x1="0" y1="1" x2="0" y2="0"><stop stop-color="#fff8c1"/><stop offset=".6" stop-color="#ffd35b"/><stop offset="1" stop-color="#ffa12c"/></linearGradient></defs>
<ellipse class="fire-aura" cx="36" cy="83" rx="39" ry="20" fill="url(#flame-3-glow)"/>
<ellipse class="fire-smoke" cx="32" cy="28" rx="10" ry="13"/><ellipse class="fire-smoke second" cx="41" cy="32" rx="8" ry="10"/>
<path class="fire-shell" fill="url(#flame-3-outer)" d="M36 90 C17 92 8 81 12 65 C14 56 21 51 20 39 C28 45 27 51 30 54 C35 43 28 33 35 22 C39 16 43 12 41 4 C54 17 55 31 48 43 C44 50 48 56 51 58 C55 53 56 49 55 44 C65 54 66 66 61 77 C56 87 47 91 36 90 Z"/>
<path class="fire-inner" fill="url(#flame-3-inner)" d="M36 89 C23 89 18 79 23 68 C26 63 30 61 30 53 C35 58 36 63 35 67 C44 59 41 52 45 45 C49 56 45 66 49 71 C55 80 48 89 36 89 Z"/>
<path class="fire-core" fill="#fff4be" d="M36 89 C29 88 27 83 31 77 C34 73 35 72 35 67 C40 72 39 76 42 80 C45 85 41 90 36 89 Z"/>
<circle class="fire-ember" cx="23" cy="51" r="1.2"/><circle class="fire-ember e2" cx="47" cy="47" r=".9"/><circle class="fire-ember e3" cx="37" cy="40" r="1"/>
</svg></div>
        <div class="rug"></div>
        <div class="furniture sofa"><div class="cushion one"></div><div class="cushion two"></div><div class="cushion three"></div></div>
        <div class="furniture coffee"><div class="book"></div><div class="cup"></div></div>
        <div class="furniture sideboard" aria-hidden="true"></div>
        <div class="plant hall-plant" aria-hidden="true"></div>
        <div class="furniture tv"></div>
        <span class="room-name">MAIN HALL</span>
        <span class="room-state" id="state-hall">UNKNOWN</span>
      </div>
    </div>
  </div>

  </div>
  <div class="scene-legend" aria-label="Live scene effects"><span id="effect-fire">Fire · clear</span><span id="effect-gas">Gas · clear</span><span id="effect-rain">Rain · dry</span><span id="effect-quake">Ground · stable</span><span id="effect-security">Security · clear</span></div>
  <div class="view-controls">
    <label for="rotation">Rotate house</label>
    <input id="rotation" type="range" min="-70" max="35" value="-32">
    <button type="button" id="reset">Reset view</button><button type="button" id="pause-effects" aria-pressed="false">Pause effects</button>
  </div>
</section>

<aside>
  <section class="card">
    <div class="card-title">
      <h2>Kitchen</h2>
      <span class="sensor" id="fireKit">Flame: unknown</span>
    </div>
    <div class="control">
      <label for="kitchen">
        Main light <output id="kitchen-value">Unknown</output>
      </label>
      <input id="kitchen" type="range" min="0" max="1023" value="0" disabled>
    </div>
    <div class="control">
      <label for="fan">
        Exhaust fan <output id="fan-value">Unknown</output>
      </label>
      <input id="fan" type="range" min="0" max="1023" value="0" disabled>
    </div>
    <div class="gas-heading">
      <span>Gas sensor level</span><strong id="gas-value">—</strong>
    </div>
    <meter id="gas-meter" aria-label="Gas sensor level"
      min="0" max="100" low="0" high="40" optimum="0" value="0" hidden></meter>
    <p>Alert above 40%. Percentage is the raw sensor scale.</p>
  </section>

  <section class="card">
    <div class="card-title">
      <h2>Bedroom</h2>
      <span class="sensor" id="fireBed">Flame: unknown</span>
    </div>
    <div class="control">
      <label for="bed">
        Ambient light <output id="bed-value">Unknown</output>
      </label>
      <input id="bed" type="range" min="0" max="1023" value="0" disabled>
    </div>
  </section>

  <section class="card">
    <div class="card-title">
      <h2>Main hall</h2>
      <span class="sensor" id="fireHall">Flame: unknown</span>
    </div>
    <div class="control">
      <label for="hall">
        Overhead light <output id="hall-value">Unknown</output>
      </label>
      <input id="hall" type="range" min="0" max="1023" value="0" disabled>
    </div>
  </section>

  <section class="card status-card">
    <h2>Home status</h2>
    <div class="notice" id="alerts" role="status" aria-live="polite">
      Waiting for sensor readings.
    </div>
    <p id="last-update">No readings received.</p>
    <div id="command" role="status" aria-live="polite"></div>
    <p>Light and fan visuals reflect commanded output levels.</p>
  </section>
</aside>
</main>

<section class="dashboard-width">
<div class="module-grid">
<section class="card security-card">
<div class="module-title"><div><div class="eyebrow">01 / Perimeter</div><h2>All sides covered.</h2></div><span class="sensor" id="security-status">Unknown</span></div>
<div class="metric-row"><div><strong id="occupied">—</strong><small>Sides with activity / 4</small></div><div><strong id="nearest">—</strong><small>Nearest valid reading</small></div></div>
<div class="perimeter" aria-label="Four-side security map"><div class="zone" id="zone-back" data-state="unknown"><span>BACK</span><b id="distance-back">—</b><small id="presence-back">Unknown</small></div><div class="zone" id="zone-left" data-state="unknown"><span>LEFT</span><b id="distance-left">—</b><small id="presence-left">Unknown</small></div><div class="zone" id="zone-right" data-state="unknown"><span>RIGHT</span><b id="distance-right">—</b><small id="presence-right">Unknown</small></div><div class="zone" id="zone-front" data-state="unknown"><span>FRONT</span><b id="distance-front">—</b><small id="presence-front">Unknown</small></div><div class="perimeter-home" aria-hidden="true">⌂<small>YOUR HOME</small></div></div>
<p class="note">Activity is detected at ≤50 cm. Security alert at &lt;5 cm. This counts active sides, not unique objects. No echo means unknown.</p>
</section>
<section class="card">
<div class="module-title"><div><div class="eyebrow">02 / Weather & laundry</div><h2>A little weather-wise.</h2></div><span class="sensor" id="rain-status">Unknown</span></div>
<div class="metric-row"><div><strong id="temperature">—</strong><small>Temperature</small></div><div><strong id="humidity">—</strong><small>Humidity</small></div></div>
<div class="rack-scene" id="rack-scene" aria-label="Clothing rack position"><span class="shelter">SHELTER</span><span class="outdoor">OUTDOORS</span><div class="rail"></div><div class="clothes" id="clothes"><span></span><span></span><span></span></div></div>
<div class="card-title"><h2 id="rack-status">Unknown</h2><span class="sensor" id="rack-angle">—</span></div>
<div class="sensor" style="display:inline-block;margin-top:12px">Fully automatic · rain-responsive</div>
<p class="note" id="rack-note">Automatically retracts in rain and extends when dry. Display shows commanded position, not physical feedback.</p>
<div id="rack-command" class="note" role="status"></div>
</section>
<section class="card" id="quake-card">
<div class="module-title"><div><div class="eyebrow">03 / Ground activity</div><h2>Steady foundations.</h2></div><span class="sensor" id="quake-status">Unknown</span></div>
<svg class="wave" viewBox="0 0 300 60" aria-hidden="true"><polyline id="quake-wave" points="0,30 300,30"/></svg>
<h2 id="quake-heading">Waiting for readings</h2><p id="quake-description">Motion sensor status is unknown.</p>
<p class="note">MPU6050 motion analysis + vibration trigger. An alert indicates unusual movement, not a confirmed earthquake or magnitude reading.</p>


</section>
</div>
<section class="card camera-card" id="camera-card" aria-labelledby="camera-heading">
  <div class="camera-frame" id="camera-frame">
    <img id="camera-stream" alt="Live entrance camera stream" crossorigin="anonymous">
    <div class="camera-placeholder">Entrance camera<br>connect hardware for live video</div>
    <span class="camera-live" id="camera-live">PREVIEW</span>
  </div>
  <div class="camera-copy">
    <div><div class="eyebrow">04 / Entrance camera</div><h2 id="camera-heading">A clear view at the door.</h2><p id="camera-description">The AI-Thinker ESP32-CAM appears here when connected to the home gateway.</p></div>
    <div><div class="camera-meta"><span id="camera-address">CAMERA · 192.168.50.3</span><br><span id="camera-update">Waiting for camera</span></div><div class="camera-actions"><button type="button" id="camera-reconnect">Reconnect</button><button type="button" id="camera-capture" disabled>Capture frame</button></div><p class="note" id="camera-feedback" role="status"></p></div>
  </div>
</section>
<div class="activity">
<section class="card"><div class="eyebrow">Activity</div><h2 style="margin-top:7px">Around the house</h2><ul class="event-list" id="events" aria-label="Recent activity"></ul></section>
<section class="card"><div class="eyebrow">System status</div><h2 style="margin-top:7px">Board connections</h2><div class="board-row" id="board-row8266"><i class="board-dot"></i><div class="board-copy"><strong>ESP8266 · Home gateway</strong><small id="esp8266-update">Waiting for readings</small></div><span class="board-state" id="node8266-state">Unknown</span></div><div class="board-row" id="board-row32"><i class="board-dot"></i><div class="board-copy"><strong>ESP32 · Outdoor sensors</strong><small id="esp32-update">Waiting for readings</small></div><span class="board-state" id="node32-state">Unknown</span></div><div class="board-row" id="board-rowcam"><i class="board-dot"></i><div class="board-copy"><strong>ESP32-CAM · Entrance camera</strong><small id="espcam-update">Waiting for camera</small></div><span class="board-state" id="nodecam-state">Unknown</span></div><p class="note" id="mode-note">Local simulation. No physical boards are connected.</p></section>
</div>
</section><footer>SMART HOME AUTOMATION SYSTEM · Your home, at a glance. <span id="footer-mode">Interactive hardware-free preview</span></footer>


<script>

"use strict";
const SIDES = ["front","back","left","right"];
const DEVICES = ["kitchen","fan","bed","hall"];
const requested = new URLSearchParams(location.search).get("mode");
const MODE = requested === "demo" ? "demo" : "hardware";
const DETECT_CM = 50;
function cameraBaseURL(mode) { return mode === "hardware" ? "http://192.168.50.3" : ""; }
function validDistance(v) { return typeof v === "number" && Number.isFinite(v) && v > 0 && v <= 400; }
function securitySummary(distances) {
  const valid = SIDES.filter(side => validDistance(distances?.[side]));
  const occupied = valid.filter(side => distances[side] <= DETECT_CM);
  const critical = valid.filter(side => distances[side] < 5);
  const nearest = valid.length ? Math.min(...valid.map(side => distances[side])) : null;
  return {valid, occupied, critical, nearest, complete:valid.length === 4};
}
function baseline() {
  return {
    board8266:{gas:18,fireKit:0,fireBed:0,fireHall:0,outputs:{kitchen:300,fan:240,bed:500,hall:700}},
    board32:{temperature:27.4,humidity:58.2,rain:false,earthquake:false,
      rack:{mode:"auto",position:"extended",angle:90},
      security:{frontCm:200,backCm:230,leftCm:185,rightCm:260}},
    offline8266:false,offline32:false
  };
}
function protectRack(node) {
  node.rack.mode = "auto";
  if (node.rain === true) {
    node.rack.position = "retracted"; node.rack.angle = 0;
  } else if (node.rain === false) {
    node.rack.position = "extended"; node.rack.angle = 90;
  }
}
const HOT_C = 30, COLD_C = 18;
function climateState(value) {
  return typeof value !== "number" || !Number.isFinite(value) ? "unknown" :
    value > HOT_C ? "hot" : value < COLD_C ? "cold" : "normal";
}
const $ = id => document.getElementById(id);
const CAMERA_BASE = cameraBaseURL(MODE);
const names = {kitchen:"Kitchen light",fan:"Exhaust fan",bed:"Bedroom light",hall:"Hall light"};
let mock = baseline();
let data8266 = null, data32 = null, cameraOnline = MODE === "demo", lastCam = null;
let last8266 = null, last32 = null;
let generation = 0;
let outputPending = new Set();
let versions = Object.fromEntries(DEVICES.map(d => [d,0]));
let commandTimers = {};
let previousAlerts = null;
const events = [];
function log(message) {
  events.unshift({at:new Date().toLocaleTimeString(),message});
  if(events.length>30) events.pop();
  $("events").replaceChildren(...events.map(event=>{
    const li=document.createElement("li"),time=document.createElement("time"),span=document.createElement("span");
    time.textContent=event.at;span.textContent=event.message;li.append(time,span);return li;
  }));
}
function setText(id,text) { $(id).textContent=text; }
function badge(id,text,state="safe") {setText(id,text);$(id).dataset.state=state;}
function pct(value) {return Math.round(value/1023*100)+"%";}
function showOutput(device,value) {
  $(device).value=value;
  setText(device+"-value",pct(value));
  if(device==="fan") {
    $("rotor").style.animationDuration=(1.8-value/1023*1.6)+"s";
    $("rotor").style.animationPlayState=value>0?"running":"paused";
  } else $("room-"+device).style.setProperty("--glow",value/1023);
}
function valid8266(d) {
  return d && Number.isFinite(d.gas) && d.gas>=0 && d.gas<=100 &&
    ["fireKit","fireBed","fireHall"].every(k=>d[k]===0||d[k]===1) &&
    DEVICES.every(k=>Number.isInteger(d.outputs?.[k])&&d.outputs[k]>=0&&d.outputs[k]<=1023);
}
function normalize32(d) {
  if(!d || typeof d!=="object" || !d.security || !d.rack) throw new Error("Invalid ESP32 payload");
  return {
    temperature:typeof d.temperature==="number"&&Number.isFinite(d.temperature)&&d.temperature>=-40&&d.temperature<=80?d.temperature:null,
    humidity:typeof d.humidity==="number"&&Number.isFinite(d.humidity)&&d.humidity>=0&&d.humidity<=100?d.humidity:null,
    rain:typeof d.rain==="boolean"?d.rain:null,
    earthquake:typeof d.earthquake==="boolean"?d.earthquake:null,
    rack:{
      mode:["auto","manual"].includes(d.rack.mode)?d.rack.mode:null,
      position:["extended","retracted"].includes(d.rack.position)?d.rack.position:null,
      angle:typeof d.rack.angle==="number"&&Number.isFinite(d.rack.angle)&&d.rack.angle>=0&&d.rack.angle<=180?d.rack.angle:null
    },
    security:Object.fromEntries(SIDES.map(side=>[side+"Cm",validDistance(d.security[side+"Cm"])?d.security[side+"Cm"]:null]))
  };
}
let requestChain=Promise.resolve();
function request(url) {
  const task=requestChain.then(()=>rawRequest(url));
  requestChain=task.catch(()=>{});
  return task;
}
async function rawRequest(url) {
  const controller=new AbortController(),timer=setTimeout(()=>controller.abort(),2500);
  try{
    const response=await fetch(url,{cache:"no-store",signal:controller.signal});
    if(!response.ok) throw new Error("HTTP "+response.status);
    return await response.text();
  } finally {clearTimeout(timer);}
}
function refreshDemo() {
  protectRack(mock.board32);
  data8266=mock.offline8266?null:structuredClone(mock.board8266);
  data32=mock.offline8266||mock.offline32?null:normalize32(structuredClone(mock.board32));
  if(data8266)last8266=new Date();
  if(data32)last32=new Date();
  if(cameraOnline)lastCam=new Date();
  render();
}
function boardBadge(id,online,name) {
  $(id).className="pill "+(online?"good":"bad");
  setText(id,name+" · "+(online?(MODE==="demo"?"Simulated":"Online"):"Offline"));
}
function renderCamera() {
  const live=MODE==="hardware"&&cameraOnline;
  $("camera-card").classList.toggle("offline",MODE==="hardware"&&!cameraOnline);
  $("camera-frame").classList.toggle("streaming",live);
  $("camera-capture").disabled=!live;
  setText("camera-live",MODE==="demo"?"PREVIEW":cameraOnline?"LIVE":"OFFLINE");
  setText("camera-description",MODE==="demo"?"The AI-Thinker ESP32-CAM live stream will appear here when the dashboard is running on your hardware network.":cameraOnline?"Live entrance video is being received from the AI-Thinker ESP32-CAM.":"The camera is unavailable. Check its power and connection to Blueprint_Hub.");
  setText("camera-update",MODE==="demo"?"Hardware preview · stream disabled":lastCam?(cameraOnline?"Camera checked ":"Camera last seen ")+lastCam.toLocaleTimeString():"No camera response");
  $("board-rowcam").className="board-row "+(cameraOnline?"online":"offline");
  setText("nodecam-state",MODE==="demo"?"Ready · demo":cameraOnline?"Online":"Offline");
  setText("espcam-update",MODE==="demo"?"ESP32-CAM integration preview":lastCam?(cameraOnline?"ESP32-CAM updated ":"ESP32-CAM last seen ")+lastCam.toLocaleTimeString():"ESP32-CAM · No response");
  boardBadge("boardcam",cameraOnline,"ESP32-CAM");
}
function render() {
  const alerts=[];
  [["8266",data8266],["32",data32]].forEach(([id,data])=>{
    $("board-row"+id).className="board-row "+(data?"online":"offline");
    setText("node"+id+"-state",data?(MODE==="demo"?"Online · demo":"Online"):"Offline");
  });
  boardBadge("board8266",!!data8266,"ESP8266");
  boardBadge("board32",!!data32,"ESP32");
  renderCamera();
  setText("connection",MODE==="demo"?"SIMULATION":"HARDWARE");
  setText("mode-note",MODE==="demo"?"Local preview. Physical boards connect in hardware mode.":"Gateway endpoints: /sensors and /esp32/status. Camera: 192.168.50.3.");
  setText("esp8266-update",last8266?"ESP8266 "+(data8266?"updated ":"last seen ")+last8266.toLocaleTimeString():"ESP8266 · No readings");
  setText("esp32-update",last32?"ESP32 "+(data32?"updated ":"last seen ")+last32.toLocaleTimeString():"ESP32 · No readings");
  if(!data8266) alerts.push("ESP8266 offline — room sensor status unknown.");
  if(!data32) alerts.push("ESP32 offline — perimeter, weather and motion status unknown.");
  if(MODE==="hardware"&&!cameraOnline) alerts.push("ESP32-CAM offline — entrance video unavailable.");

  DEVICES.forEach(device=>{
    $(device).disabled=!data8266;
    if(data8266&&!outputPending.has(device)) showOutput(device,data8266.outputs[device]);
    if(!data8266) {
      setText(device+"-value","Unknown");
      if(device==="fan")$("rotor").style.animationPlayState="paused";
      else $("room-"+device).style.setProperty("--glow",0);
    }
  });
  [["kitchen","fireKit"],["bed","fireBed"],["hall","fireHall"]].forEach(([room,key])=>{
    const fire=data8266?.[key]===1;
    badge(key,data8266?(fire?"Flame detected":"No flame"):"Flame: unknown",data8266?(fire?"danger":"safe"):"unknown");
    const roomAlert=fire||(room==="kitchen"&&data8266?.gas>40);
    $("room-"+room).classList.toggle("alarm",roomAlert);
    $("room-"+room).classList.toggle("stale",!data8266);
    setText("state-"+room,!data8266?"UNKNOWN":fire?"FLAME":roomAlert?"GAS ALERT":"NO ALERT");
    if(fire)alerts.push(names[room].replace(" light","")+": flame detected.");
  });
  setText("gas-value",data8266?data8266.gas+"%":"Unknown");
  $("gas-meter").hidden=!data8266;
  $("gas-meter").value=data8266?.gas||0;
  if(data8266?.gas>40)alerts.push("Kitchen gas level above 40%.");
  const distances=Object.fromEntries(SIDES.map(side=>[side,data32?.security[side+"Cm"]??null]));
  const security=securitySummary(distances);
  SIDES.forEach(side=>{
    const valid=validDistance(distances[side]);
    const status=!valid?"unknown":distances[side]<5?"danger":distances[side]<=DETECT_CM?"occupied":"clear";
    $("zone-"+side).dataset.state=status;
    setText("distance-"+side,valid?distances[side]+" cm":"—");
    setText("presence-"+side,!data32?"Offline":status==="unknown"?"No valid echo":status==="danger"?"CRITICAL · <5 cm":status==="occupied"?"Detected":"Clear");
  });
  security.critical.forEach(side=>alerts.push(side[0].toUpperCase()+side.slice(1)+" side: object below 5 cm ("+distances[side]+" cm)."));
  if(data32&&!security.complete)alerts.push("Perimeter coverage incomplete — missing distance readings.");
  setText("occupied",!data32?"—":security.occupied.length+(security.complete?"":"*"));
  setText("nearest",security.nearest===null?"—":security.nearest+" cm");
  badge("security-status",!data32?"Offline":security.critical.length?"Security alert":!security.complete?"Partial coverage":security.occupied.length?"Activity":"All clear",
    security.critical.length?"danger":!data32||!security.complete?"unknown":"safe");
  setText("summary-security",!data32?"Unknown":security.critical.length?"Security alert":security.occupied.length?security.occupied.length+" side"+(security.occupied.length===1?"":"s")+" active":"All sides clear");
  setText("summary-security-note",!data32?"ESP32 unavailable":security.complete?"Four house-side sensors":"* Count includes valid sensors only");

  const temperature=data32?.temperature, humidity=data32?.humidity;
  const climate=climateState(temperature);
  $("summary-climate").closest(".summary").dataset.climate=climate;
  if(climate==="hot")alerts.push("Indoor temperature is high ("+temperature.toFixed(1)+" °C).");
  if(climate==="cold")alerts.push("Indoor temperature is low ("+temperature.toFixed(1)+" °C).");
  if(data32?.rack.mode && data32.rack.mode!=="auto")alerts.push("Clothing rack controller is not in automatic mode.");
  setText("temperature",temperature==null?"—":temperature.toFixed(1)+"°");
  setText("humidity",humidity==null?"—":humidity.toFixed(0)+"%");
  setText("summary-climate",temperature==null?"Unknown":temperature.toFixed(1)+" °C");
  setText("summary-climate-note",humidity==null?"Humidity unavailable":humidity.toFixed(0)+"% humidity · "+(climate==="hot"?"Too hot":climate==="cold"?"Too cold":"Comfortable"));
  const rain=data32?.rain;
  badge("rain-status",rain==null?"Unknown":rain?"Rain detected":"Dry",rain==null?"unknown":rain?"danger":"safe");
  $("rack-scene").classList.toggle("raining",rain===true);
  const rack=data32?.rack;
  setText("rack-status",!rack?.position?"Position unknown":rack.position==="retracted"?"Sheltered":"Outside · drying");
  setText("rack-angle",rack?.angle==null?"—":rack.angle+"° commanded");
  $("clothes").classList.toggle("out",rack?.position==="extended");
  $("clothes").style.opacity=rack?.position?1:.25;
  setText("summary-rack",!rack?.position?"Unknown":rack.position==="retracted"?"Sheltered":"Drying outside");
  setText("summary-rack-note",!rack?.mode?"ESP32 unavailable":(rack.mode==="auto"?"Fully automatic":"Controller not automatic")+" · "+(rain==null?"Rain unknown":rain?"Rain detected":"Dry weather"));
  setText("rack-note",rain===true?"Rain detected — automatically retracting to shelter.":rain==null?"Rain status unknown. Waiting for a valid reading.":"Dry weather — automatically extended for drying.");
  setText("rack-command","Position shows the controller's command, not physical feedback.");
  if(data32&&(temperature==null||humidity==null))alerts.push("Temperature / humidity reading unavailable.");
  if(data32&&rain==null)alerts.push("Rain sensor status unknown.");
  if(data32&&rain===true)alerts.push("Rain detected — "+(rack?.position==="retracted"?"rack sheltered.":"rack is outside."));
  const quake=data32?.earthquake;
  badge("quake-status",quake==null?"Unknown":quake?"Motion alert":"Stable",quake==null?"unknown":quake?"danger":"safe");
  $("quake-card").classList.toggle("active",quake===true);
  setText("quake-heading",quake==null?"Sensor unavailable":quake?"Vibration detected":"No vibration detected");
  setText("quake-description",quake==null?"Waiting for a fresh reading from ESP32.":quake?"The MPU6050 or vibration trigger detected unusual movement. Inspect the surroundings.":"The MPU6050 and vibration trigger report stable conditions.");
  $("quake-wave").setAttribute("points",quake?"0,30 30,30 42,22 50,40 58,6 67,54 76,15 87,43 99,27 115,30 155,30 163,20 174,42 183,8 194,54 205,24 220,30 300,30":"0,30 40,30 45,27 50,33 55,30 145,30 151,28 157,32 163,30 245,30 250,28 255,31 260,30 300,30");
  if(quake===true)alerts.push("Motion alert — possible earthquake activity detected.");
  if(data32&&quake==null)alerts.push("Motion sensor status unknown.");
  setText("summary-home",alerts.length?alerts.length+" notice"+(alerts.length===1?"":"s"):"All quiet");
  setText("summary-home-note",alerts.length?"Check the status messages":"No active sensor alerts");
  const message=alerts.length?alerts.join(" "):"All reporting sensors are clear. Your home is at a glance.";
  ["alerts","overview-alert"].forEach(id=>{setText(id,message);$(id).classList.toggle("danger",alerts.length>0);});
  setText("last-update",last8266?"Room sensors "+(data8266?"updated: ":"last seen: ")+last8266.toLocaleTimeString():"No readings received.");
  if(previousAlerts!==null) {
    alerts.filter(a=>!previousAlerts.includes(a)).forEach(a=>log(a));
    if(previousAlerts.length&&!alerts.length)log("All notices cleared.");
  }
  $("summary-home").closest(".summary").classList.toggle("alert-card",alerts.length>0);
  document.querySelector(".status-card").classList.toggle("alert-card",alerts.length>0);
  $("summary-security").closest(".summary").classList.toggle("alert-card",security.critical.length>0);
  document.querySelector(".security-card").classList.toggle("alert-card",security.critical.length>0);
  $("quake-card").classList.toggle("alert-card",quake===true);
  [["kitchen","fireKit"],["bed","fireBed"],["hall","fireHall"]].forEach(([room,key])=>{
    $(room).closest(".card").classList.toggle("alert-card",data8266?.[key]===1||(room==="kitchen"&&data8266?.gas>40));
  });
  previousAlerts=alerts;
  renderWorld();
}
async function outputCommand(device) {
  if(!data8266)return;
  const value=Number($(device).value),version=versions[device],epoch=generation;
  outputPending.add(device);
  try {
    if(MODE==="demo") {
      if(mock.offline8266)throw new Error("Offline");
      mock.board8266.outputs[device]=value;
    } else {
      const reply=await request("/api?dev="+device+"&val="+value);
      if(reply.trim()!=="OK")throw new Error("Command not accepted");
    }
    if(epoch!==generation)return;
    if(versions[device]===version) {
      if(data8266)data8266.outputs[device]=value;
      showOutput(device,value);
      outputPending.delete(device);
    }
    setText("command",names[device]+" command accepted.");
  }catch(error) {
    if(epoch!==generation)return;
    if(versions[device]===version){outputPending.delete(device);setText(device+"-value","Unconfirmed");}
    setText("command",names[device]+": command unconfirmed. Checking board state.");
  }
}
DEVICES.forEach(device=>{
  $(device).addEventListener("input",()=>{
    versions[device]++;outputPending.add(device);
    setText(device+"-value",pct(Number($(device).value))+" · pending");
    clearTimeout(commandTimers[device]);
    commandTimers[device]=setTimeout(()=>outputCommand(device),180);
  });
  $(device).addEventListener("change",()=>{
    clearTimeout(commandTimers[device]);outputCommand(device);
  });
});
$("rotation").oninput=()=>$("house").style.setProperty("--angle",$("rotation").value+"deg");
$("reset").onclick=()=>{$("rotation").value=-32;$("house").style.setProperty("--angle","-32deg");};
function renderWorld() {
  let fire=false;
  [["kitchen","fireKit"],["bed","fireBed"],["hall","fireHall"]].forEach(([room,key])=>{
    const active=data8266?.[key]===1;fire=fire||active;
    $("room-"+room).classList.toggle("on-fire",active);
  });
  const gas=!!data8266&&data8266.gas>40,rain=data32?.rain===true,quake=data32?.earthquake===true;
  $("room-kitchen").classList.toggle("gas-leak",gas);
  $("world-scene").classList.toggle("raining",rain);
  $("house-motion").classList.toggle("shaking",quake);
  const rack=data32?.rack;
  $("outside-rack").classList.toggle("extended",rack?.position==="extended");
  $("outside-rack").classList.toggle("unknown",!rack?.position);
  setText("rack-world-label",!rack?.position?"RACK · UNKNOWN":rack.position==="extended"?"RACK · OUTSIDE":"RACK · SHELTERED");
  let count=0,critical=false;
  SIDES.forEach(side=>{
    const distance=data32?.security[side+"Cm"];
    const visible=validDistance(distance)&&distance<=DETECT_CM;
    const object=$("object-"+side);
    object.classList.toggle("visible",visible);
    object.classList.toggle("critical",visible&&distance<5);
    if(visible){count++;critical=critical||distance<5;}
    const gap=18+Math.min(50,validDistance(distance)?distance:50)*.5;
    const xy={front:[170,350+gap],back:[170,-30-gap],left:[-30-gap,140],right:[400+gap,65]}[side];
    object.style.left=xy[0]+"px";object.style.top=xy[1]+"px";
    setText("object-label-"+side,side.toUpperCase()+" · "+(visible?distance+" cm":"—"));
  });
  const effects=[
    ["fire",fire,data8266?(fire?"Fire · detected":"Fire · clear"):"Fire · unknown"],
    ["gas",gas,data8266?(gas?"Gas · alert":"Gas · clear"):"Gas · unknown"],
    ["rain",rain,data32?.rain==null?"Rain · unknown":rain?"Rain · detected":"Rain · dry"],
    ["quake",quake,data32?.earthquake==null?"Ground · unknown":quake?"Ground · vibration":"Ground · stable"],
    ["security",count>0,!data32?"Security · unknown":critical?"Security alert":SIDES.some(s=>!validDistance(data32.security[s+"Cm"]))?"Security · partial coverage":count?count+" active side"+(count===1?"":"s"):"Security · clear"]
  ];
  effects.forEach(([id,active,text])=>{setText("effect-"+id,text);$("effect-"+id).classList.toggle("active",active);});
}
function addSolidFaces(node,depth,side,dark) {
  node.style.setProperty("--solid-depth",depth+"px");
  node.style.setProperty("--solid-side",side);
  node.style.setProperty("--solid-dark",dark);
  for(const direction of ["front","back","left","right"]){
    const face=document.createElement("div");
    face.className="solid-face "+direction;face.setAttribute("aria-hidden","true");node.append(face);
  }
}
function solidPart(parent,className,depth,side,dark) {
  const part=document.createElement("div");part.className=className+" solid-part";part.setAttribute("aria-hidden","true");
  parent.append(part);addSolidFaces(part,depth,side,dark);return part;
}
function tableLegs(node,depth){
  [["7px","7px"],["calc(100% - 12px)","7px"],["7px","calc(100% - 12px)"],["calc(100% - 12px)","calc(100% - 12px)"]].forEach(([left,top])=>{
    const leg=solidPart(node,"solid-leg",depth,"#9e764c","#725637");leg.style.left=left;leg.style.top=top;
  });
}
for(const [selector,depth,side,dark] of [
  [".counter",31,"#729f91","#416e62"],[".table",4,"#be8f54","#916a3b"],
  [".coffee",4,"#c39960","#947042"],[".bed",25,"#c58e73","#926850"],
  [".nightstand",22,"#af8058","#7e5a3d"],[".sofa",20,"#338477","#245e55"],
  [".sideboard",24,"#be8c56","#8e663f"],[".chair",4,"#d38566","#98563f"],
  [".pillow",6,"#e4ddc8","#c3bca9"],[".cushion",7,"#bc9169","#967355"],
  [".book",3,"#fff2d5","#b9ab92"],[".lamp",14,"#e2c77e","#bd9a53"],
  [".tv",12,"#b18a58","#80613e"]
])document.querySelectorAll(".house "+selector).forEach(node=>addSolidFaces(node,depth,side,dark));
document.querySelectorAll(".house .table").forEach(node=>tableLegs(node,21));
document.querySelectorAll(".house .coffee").forEach(node=>tableLegs(node,15));
document.querySelectorAll(".house .chair").forEach(node=>{tableLegs(node,10);solidPart(node,"chair-back",20,"#d48664","#a2674f");});
solidPart(document.querySelector(".house .bed"),"bed-headboard",40,"#b88a68","#8e6349");
const sofaModel=document.querySelector(".house .sofa");
solidPart(sofaModel,"sofa-back",23,"#4d9b89","#316c60");
solidPart(sofaModel,"sofa-arm a",12,"#579f8b","#356e5e");
solidPart(sofaModel,"sofa-arm b",12,"#579f8b","#356e5e");
solidPart(sofaModel,"sofa-chaise",20,"#338477","#245e55");
solidPart(document.querySelector(".house .tv"),"tv-screen",3,"#2c3b48","#162531");
for(let i=0;i<36;i++){
  const drop=document.createElement("i");
  drop.style.setProperty("--x",((i*37)%100)+"%");
  drop.style.setProperty("--speed",(.65+(i%7)*.09)+"s");
  drop.style.setProperty("--delay",(-i*.13)+"s");
  $("rain-layer").append(drop);
}
$("pause-effects").onclick=()=>{
  const paused=document.body.classList.toggle("effects-paused");
  $("pause-effects").setAttribute("aria-pressed",String(paused));
  setText("pause-effects",paused?"Resume effects":"Pause effects");
};
function connectCameraStream() {
  if(MODE!=="hardware"){
    setText("camera-feedback","Live video starts automatically on the hardware network.");
    return;
  }
  $("camera-stream").src=CAMERA_BASE+"/stream?ts="+Date.now();
  setText("camera-feedback","Reconnecting to entrance camera…");
}
$("camera-reconnect").onclick=connectCameraStream;
$("camera-capture").onclick=()=>{
  const image=$("camera-stream"),canvas=document.createElement("canvas");
  canvas.width=image.naturalWidth||320;canvas.height=image.naturalHeight||240;
  try{
    canvas.getContext("2d").drawImage(image,0,0,canvas.width,canvas.height);
    const link=document.createElement("a");link.download="entrance-camera-"+Date.now()+".jpg";link.href=canvas.toDataURL("image/jpeg",.92);link.click();
    setText("camera-feedback","Frame saved.");
  }catch(error){setText("camera-feedback","Capture unavailable. Reconnect the camera stream and try again.");}
};
if(MODE==="demo"){
  refreshDemo();setInterval(refreshDemo,1000);
  log("Preview ready. Both boards use simulated readings.");
} else {
  setText("footer-mode","Hardware mode · Three-board smart-home network");
  render();
  let serial=Promise.resolve();
  function serialized(url){const result=serial.then(()=>request(url));serial=result.catch(()=>{});return result;}
  async function poll8266() {
    try {
      const d=JSON.parse(await serialized("/sensors"));
      if(!valid8266(d))throw new Error("Invalid room data");
      data8266=d;last8266=new Date();
    }catch(error){data8266=null;outputPending.clear();}
    render();setTimeout(poll8266,1000);
  }
  async function poll32() {
    try {data32=normalize32(JSON.parse(await serialized("/esp32/status")));last32=new Date();}
    catch(error){data32=null;}
    render();setTimeout(poll32,1000);
  }
  async function pollCamera() {
    const wasOnline=cameraOnline;
    try{
      const status=JSON.parse(await rawRequest(CAMERA_BASE+"/status"));
      cameraOnline=status?.camera===true;lastCam=new Date();
      if(cameraOnline&&!$("camera-stream").src)connectCameraStream();
      if(cameraOnline)setText("camera-feedback","Live stream connected.");
    }catch(error){cameraOnline=false;setText("camera-feedback","Camera unavailable. Check power, Wi-Fi and address 192.168.50.3.");}
    if(wasOnline!==cameraOnline)log(cameraOnline?"Entrance camera connected.":"Entrance camera offline.");
    render();setTimeout(pollCamera,3000);
  }
  connectCameraStream();poll8266();poll32();pollCamera();
}

</script>
</body>
</html>

)DASHBOARD_7F3A";

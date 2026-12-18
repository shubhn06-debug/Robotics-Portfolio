#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;
ESP8266WebServer server(80);
DNSServer dnsServer;

const byte DNS_PORT = 53;
const int BUZZER_PIN = 14; // D5 pin

bool isEarthquake = false;
bool mpuConnected = false;
unsigned long lastShakeTime = 0;
const float SHAKE_THRESHOLD = 2.0;       
const unsigned long ALARM_DURATION = 3000; 

// ---------------------------------------------------------
// HIGH-TECH UI STORED IN PROGMEM
// ---------------------------------------------------------
const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Seismic Monitor Pro</title>
<style>
  :root {
    --bg: #030712; --panel: rgba(17, 24, 39, 0.7); 
    --safe: #10b981; --danger: #ef4444; --error: #f59e0b;
    --text: #f8fafc; --text-muted: #94a3b8;
    --grid: rgba(255,255,255,0.05);
  }
  * { box-sizing: border-box; }
  body { 
    font-family: 'Segoe UI', system-ui, sans-serif; 
    background: radial-gradient(circle at 50% 0%, #1e1b4b 0%, var(--bg) 70%);
    color: var(--text); margin: 0; min-height: 100vh;
    display: flex; flex-direction: column; align-items: center; padding: 20px 10px;
  }
  
  /* Glassmorphism Header */
  header { 
    width: 100%; max-width: 800px; display: flex; justify-content: space-between; align-items: center;
    background: var(--panel); backdrop-filter: blur(12px); -webkit-backdrop-filter: blur(12px);
    padding: 15px 25px; border-radius: 16px; border: 1px solid rgba(255,255,255,0.1);
    box-shadow: 0 10px 30px rgba(0,0,0,0.5); margin-bottom: 20px;
  }
  h1 { margin: 0; font-size: 1.4rem; font-weight: 800; letter-spacing: 1px; color: #38bdf8; text-transform: uppercase; }
  
  /* Live Indicator */
  .live-indicator { display: flex; align-items: center; gap: 8px; font-size: 0.85rem; font-weight: 600; color: var(--text-muted); }
  .dot { width: 10px; height: 10px; background: var(--safe); border-radius: 50%; box-shadow: 0 0 10px var(--safe); animation: blink 1.5s infinite ease-in-out; }
  @keyframes blink { 0%, 100% { opacity: 0.3; } 50% { opacity: 1; } }

  /* Main Status Display */
  .status-wrapper {
    width: 100%; max-width: 800px; background: var(--panel); backdrop-filter: blur(12px);
    padding: 30px 20px; border-radius: 20px; text-align: center; border: 1px solid rgba(255,255,255,0.1);
    transition: all 0.4s cubic-bezier(0.4, 0, 0.2, 1); position: relative; overflow: hidden;
  }
  .status-wrapper::before { content: ''; position: absolute; top: 0; left: 0; width: 100%; height: 4px; }
  
  .safe-mode { box-shadow: 0 20px 40px rgba(0,0,0,0.4), inset 0 0 60px rgba(16,185,129,0.05); }
  .safe-mode::before { background: var(--safe); box-shadow: 0 0 20px var(--safe); }
  
  .danger-mode { 
    box-shadow: 0 20px 50px rgba(239,68,68,0.3), inset 0 0 80px rgba(239,68,68,0.2); 
    border-color: rgba(239,68,68,0.5);
    animation: extremeShake 0.3s infinite; 
  }
  .danger-mode::before { background: var(--danger); box-shadow: 0 0 30px var(--danger); animation: strobe 0.5s infinite alternate; }

  @keyframes extremeShake { 
    0%,100% {transform: translate(0, 0) rotate(0deg);} 
    25% {transform: translate(-3px, -2px) rotate(-1deg);} 
    50% {transform: translate(3px, 2px) rotate(1deg);} 
    75% {transform: translate(-3px, 2px) rotate(0deg);} 
  }
  @keyframes strobe { from { opacity: 0.5; } to { opacity: 1; } }

  .status-title { font-size: 2.5rem; font-weight: 900; letter-spacing: 2px; margin-bottom: 5px; text-shadow: 0 0 20px rgba(255,255,255,0.2); }
  .safe-text { color: var(--safe); } .danger-text { color: var(--danger); } .error-text { color: var(--error); }
  .status-sub { color: var(--text-muted); font-size: 1rem; text-transform: uppercase; letter-spacing: 1px; }

  /* Data Dashboard */
  .dashboard { width: 100%; max-width: 800px; display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 15px; margin-top: 20px; }
  .data-card { 
    background: var(--panel); border: 1px solid rgba(255,255,255,0.08); border-radius: 16px; padding: 20px; 
    display: flex; flex-direction: column; justify-content: center; backdrop-filter: blur(10px);
    box-shadow: 0 4px 6px rgba(0,0,0,0.3); position: relative; overflow: hidden;
  }
  .data-card::after { content: ''; position: absolute; right: -20px; bottom: -20px; width: 60px; height: 60px; border-radius: 50%; opacity: 0.15; filter: blur(20px); }
  .card-x::after { background: #f87171; } .card-y::after { background: #4ade80; } .card-z::after { background: #60a5fa; }
  
  .data-label { font-size: 0.85rem; color: var(--text-muted); font-weight: 700; text-transform: uppercase; letter-spacing: 1px; }
  .data-value { font-size: 2.2rem; font-weight: 800; margin-top: 5px; font-variant-numeric: tabular-nums; }
  .val-x { color: #f87171; } .val-y { color: #4ade80; } .val-z { color: #60a5fa; }
  .unit { font-size: 1rem; color: var(--text-muted); font-weight: 500; }

  /* Graph Section */
  .chart-container { 
    width: 100%; max-width: 800px; background: var(--panel); border: 1px solid rgba(255,255,255,0.08);
    border-radius: 16px; padding: 20px; margin-top: 20px; backdrop-filter: blur(10px);
    box-shadow: 0 10px 30px rgba(0,0,0,0.5);
  }
  .chart-header { display: flex; justify-content: space-between; margin-bottom: 15px; }
  .chart-title { font-weight: 700; color: var(--text-muted); text-transform: uppercase; letter-spacing: 1px; font-size: 0.9rem; }
  canvas { width: 100%; height: 280px; background: #050b14; border-radius: 10px; border: 1px solid rgba(255,255,255,0.05); }
</style>
</head>
<body>

<header>
  <h1>Seismic Pro</h1>
  <div class="live-indicator"><div class="dot" id="connDot"></div> <span id="connText">LIVE</span></div>
</header>

<div id="statusCard" class="status-wrapper safe-mode">
  <div id="statusTitle" class="status-title safe-text">SYSTEM SAFE</div>
  <div class="status-sub" id="statusSub">Monitoring structural integrity</div>
</div>

<div class="dashboard">
  <div class="data-card card-x">
    <div class="data-label">Lateral Axis (X)</div>
    <div class="data-value val-x"><span id="valX">0.00</span><span class="unit"> m/s²</span></div>
  </div>
  <div class="data-card card-y">
    <div class="data-label">Longitudinal Axis (Y)</div>
    <div class="data-value val-y"><span id="valY">0.00</span><span class="unit"> m/s²</span></div>
  </div>
  <div class="data-card card-z">
    <div class="data-label">Vertical Axis (Z)</div>
    <div class="data-value val-z"><span id="valZ">0.00</span><span class="unit"> m/s²</span></div>
  </div>
</div>

<div class="chart-container">
  <div class="chart-header">
    <div class="chart-title">Real-Time Waveform (m/s²)</div>
  </div>
  <canvas id="seismicChart"></canvas>
</div>

<script>
  const canvas = document.getElementById('seismicChart');
  const ctx = canvas.getContext('2d');
  
  function resize() { 
    canvas.width = canvas.clientWidth * window.devicePixelRatio; 
    canvas.height = canvas.clientHeight * window.devicePixelRatio; 
    ctx.scale(window.devicePixelRatio, window.devicePixelRatio);
  }
  window.addEventListener('resize', resize); resize();

  const MAX = 80;
  let hX = Array(MAX).fill(0), hY = Array(MAX).fill(0), hZ = Array(MAX).fill(0);

  function drawGrid(w, h) {
    ctx.strokeStyle = 'rgba(255,255,255,0.05)'; ctx.lineWidth = 1;
    ctx.beginPath();
    for(let i=0; i<w; i+=40) { ctx.moveTo(i, 0); ctx.lineTo(i, h); }
    for(let i=0; i<h; i+=40) { ctx.moveTo(0, i); ctx.lineTo(w, i); }
    ctx.stroke();
    
    // Center zero line
    ctx.strokeStyle = 'rgba(255,255,255,0.2)'; ctx.lineWidth = 2;
    ctx.beginPath(); ctx.moveTo(0, h/2); ctx.lineTo(w, h/2); ctx.stroke();
  }

  function draw() {
    const w = canvas.clientWidth; const h = canvas.clientHeight;
    ctx.clearRect(0, 0, w, h);
    drawGrid(w, h);

    const drawLine = (data, color, glow) => {
      ctx.strokeStyle = color; ctx.lineWidth = 3; ctx.lineJoin = 'round'; ctx.lineCap = 'round';
      ctx.shadowBlur = 10; ctx.shadowColor = glow;
      ctx.beginPath();
      for (let i=0; i<MAX; i++) {
        let x = (i / (MAX - 1)) * w;
        let y = h/2 - (data[i] * (h/40)); // Scale factor
        if (i===0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
      }
      ctx.stroke();
      ctx.shadowBlur = 0; // Reset for next line
    };
    drawLine(hX, '#f87171', 'rgba(248,113,113,0.5)'); 
    drawLine(hY, '#4ade80', 'rgba(74,222,128,0.5)'); 
    drawLine(hZ, '#60a5fa', 'rgba(96,165,250,0.5)');
  }

  // Smooth number transitions
  function animateValue(id, start, end, duration) {
    const obj = document.getElementById(id);
    let startTimestamp = null;
    const step = (timestamp) => {
      if (!startTimestamp) startTimestamp = timestamp;
      const progress = Math.min((timestamp - startTimestamp) / duration, 1);
      obj.innerText = (start + progress * (end - start)).toFixed(2);
      if (progress < 1) window.requestAnimationFrame(step);
    };
    window.requestAnimationFrame(step);
  }

  let lastX = 0, lastY = 0, lastZ = 0;

  async function update() {
    try {
      const res = await fetch('/data');
      if(!res.ok) throw new Error("Network");
      const d = await res.json();
      
      const card = document.getElementById('statusCard');
      const title = document.getElementById('statusTitle');
      const sub = document.getElementById('statusSub');
      const dot = document.getElementById('connDot');

      if (d.err === 1) {
        card.className = 'status-wrapper error-mode';
        title.className = 'status-title error-text';
        title.innerText = 'SENSOR OFFLINE'; sub.innerText = 'Check MPU6050 wiring (D1/D2)';
        dot.style.background = 'var(--error)'; dot.style.boxShadow = '0 0 10px var(--error)';
        return;
      }

      dot.style.background = 'var(--safe)'; dot.style.boxShadow = '0 0 10px var(--safe)';

      // Animate numbers smoothly
      animateValue('valX', lastX, d.x, 150); lastX = d.x;
      animateValue('valY', lastY, d.y, 150); lastY = d.y;
      animateValue('valZ', lastZ, d.z, 150); lastZ = d.z;
      
      hX.push(d.x); hX.shift();
      hY.push(d.y); hY.shift();
      hZ.push(d.z - 9.81); hZ.shift(); // Offset gravity
      draw();

      if (d.eq === 1) {
        card.className = 'status-wrapper danger-mode';
        title.className = 'status-title danger-text';
        title.innerText = 'SEISMIC EVENT!'; sub.innerText = 'Critical movement detected';
      } else {
        card.className = 'status-wrapper safe-mode';
        title.className = 'status-title safe-text';
        title.innerText = 'SYSTEM SAFE'; sub.innerText = 'Monitoring structural integrity';
      }
    } catch(e) {
      document.getElementById('connDot').style.background = 'var(--danger)';
      document.getElementById('connText').innerText = 'OFFLINE';
    }
    setTimeout(update, 150); 
  }

  draw(); update();
</script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send_P(200, "text/html", HTML_PAGE); 
}

void handleData() {
  if (!mpuConnected) {
    server.send(200, "application/json", "{\"err\":1}");
    return;
  }

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float magnitude = sqrt(pow(a.acceleration.x, 2) + pow(a.acceleration.y, 2) + pow(a.acceleration.z, 2));
  
  if (abs(magnitude - 9.81) > SHAKE_THRESHOLD) {
    isEarthquake = true;
    lastShakeTime = millis();
  }

  if (isEarthquake && (millis() - lastShakeTime > ALARM_DURATION)) {
    isEarthquake = false;
  }

  digitalWrite(BUZZER_PIN, isEarthquake ? HIGH : LOW);

  char jsonBuffer[150];
  snprintf(jsonBuffer, sizeof(jsonBuffer), 
    "{\"x\":%.2f,\"y\":%.2f,\"z\":%.2f,\"eq\":%d,\"err\":0}", 
    a.acceleration.x, a.acceleration.y, a.acceleration.z, isEarthquake ? 1 : 0);
  
  server.send(200, "application/json", jsonBuffer);
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  WiFi.softAP("Seismic_Monitor", "REPLACE_WITH_YOUR_OWN_PASSWORD"); // Set a unique password locally before flashing; do not commit it.
  dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());
  
  Wire.begin();
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip. Check wiring.");
    mpuConnected = false;
  } else {
    mpuConnected = true;
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  }

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.onNotFound(handleRoot);
  server.begin();
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
  
  static unsigned long lastCheck = 0;
  if (!mpuConnected && millis() - lastCheck > 5000) {
    lastCheck = millis();
    if (mpu.begin()) {
      mpuConnected = true;
      mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
      mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    }
  }
}
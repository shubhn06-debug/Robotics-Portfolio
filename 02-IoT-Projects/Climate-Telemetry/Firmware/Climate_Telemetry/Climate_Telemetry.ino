#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>

// 1. ESP8266 Hotspot Credentials
const char* ap_ssid = "DHT11_ESP";
const char* ap_password = "YOUR_AP_PASSWORD";

// 2. DHT11 Pin (GPIO 4 = D2, GPIO 14 = D5)
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
ESP8266WebServer server(80);

const char MAIN_page[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
<title>Climate Telemetry</title>
<style>
  :root {
    --bg: #060913;
    --card: rgba(17, 25, 45, 0.72);
    --border: rgba(148, 163, 184, 0.14);
    --cyan: #38bdf8;
    --emerald: #34d399;
    --amber: #fbbf24;
    --rose: #fb7185;
    --text: #f1f5f9;
    --muted: #64748b;
  }
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body {
    font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
    background: var(--bg);
    background-image:
      radial-gradient(circle at 15% 15%, rgba(56, 189, 248, 0.14), transparent 40%),
      radial-gradient(circle at 85% 80%, rgba(52, 211, 153, 0.12), transparent 40%);
    color: var(--text);
    min-height: 100vh;
    padding: 18px 14px 30px;
    display: flex;
    justify-content: center;
  }
  .wrap { width: 100%; max-width: 520px; }

  /* Header */
  .topbar {
    display: flex;
    justify-content: space-between;
    align-items: center;
    margin-bottom: 16px;
    padding: 4px 2px;
  }
  .brand h1 { font-size: 18px; font-weight: 700; letter-spacing: 0.4px; }
  .live-badge {
    display: inline-flex;
    align-items: center;
    gap: 6px;
    font-size: 11px;
    color: var(--emerald);
    letter-spacing: 1px;
    text-transform: uppercase;
    margin-top: 3px;
  }
  .dot {
    width: 7px; height: 7px;
    border-radius: 50%;
    background: var(--emerald);
    box-shadow: 0 0 8px var(--emerald);
    animation: pulse 1.8s infinite;
  }
  .dot.err { background: var(--rose); box-shadow: 0 0 8px var(--rose); animation: none; }
  @keyframes pulse { 0%, 100% { opacity: 1; transform: scale(1); } 50% { opacity: 0.4; transform: scale(0.8); } }

  .unit-btn {
    background: var(--card);
    border: 1px solid var(--border);
    color: var(--text);
    padding: 7px 14px;
    border-radius: 999px;
    font-size: 13px;
    font-weight: 600;
    cursor: pointer;
    backdrop-filter: blur(12px);
    transition: border-color 0.2s, transform 0.1s;
  }
  .unit-btn:active { transform: scale(0.95); }

  /* Glass Card */
  .card {
    background: var(--card);
    border: 1px solid var(--border);
    border-radius: 20px;
    padding: 18px;
    backdrop-filter: blur(14px);
    box-shadow: 0 12px 32px rgba(0, 0, 0, 0.35);
    margin-bottom: 14px;
  }

  /* Gauges Grid */
  .grid {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 14px;
    margin-bottom: 14px;
  }
  .gauge-card {
    display: flex;
    flex-direction: column;
    align-items: center;
    padding: 18px 10px 14px;
    margin-bottom: 0;
  }
  .gauge-title {
    font-size: 11px;
    text-transform: uppercase;
    letter-spacing: 1.4px;
    color: var(--muted);
    margin-bottom: 10px;
  }
  .svg-wrap { position: relative; width: 130px; height: 130px; }
  svg { width: 100%; height: 100%; transform: rotate(-90deg); }
  .track { fill: none; stroke: rgba(148, 163, 184, 0.12); stroke-width: 10; }
  .prog {
    fill: none;
    stroke-width: 10;
    stroke-linecap: round;
    stroke-dasharray: 326.7;
    stroke-dashoffset: 326.7;
    transition: stroke-dashoffset 0.7s cubic-bezier(0.22, 1, 0.36, 1);
  }
  .prog-t { stroke: var(--cyan); filter: drop-shadow(0 0 6px rgba(56, 189, 248, 0.55)); }
  .prog-h { stroke: var(--emerald); filter: drop-shadow(0 0 6px rgba(52, 211, 153, 0.55)); }

  .gauge-center {
    position: absolute;
    inset: 0;
    display: flex;
    flex-direction: column;
    align-items: center;
    justify-content: center;
  }
  .gauge-val { font-size: 28px; font-weight: 700; letter-spacing: -0.5px; }
  .gauge-unit { font-size: 12px; color: var(--muted); margin-top: 2px; }
  .minmax {
    display: flex;
    gap: 12px;
    margin-top: 10px;
    font-size: 11px;
    color: #94a3b8;
  }

  /* Metrics Row */
  .stats-row {
    display: grid;
    grid-template-columns: 1fr 1fr;
    gap: 12px;
  }
  .stat-box {
    background: rgba(6, 9, 19, 0.55);
    border: 1px solid var(--border);
    border-radius: 14px;
    padding: 12px 14px;
  }
  .stat-label { font-size: 11px; color: var(--muted); text-transform: uppercase; letter-spacing: 1px; }
  .stat-val { font-size: 19px; font-weight: 700; margin-top: 4px; color: var(--amber); }
  .comfort-pill {
    display: inline-block;
    margin-top: 5px;
    padding: 3px 10px;
    border-radius: 999px;
    font-size: 12px;
    font-weight: 600;
    background: rgba(52, 211, 153, 0.16);
    color: var(--emerald);
  }

  /* Chart */
  .chart-head {
    display: flex;
    justify-content: space-between;
    align-items: center;
    margin-bottom: 10px;
  }
  .chart-title { font-size: 12px; text-transform: uppercase; letter-spacing: 1.2px; color: var(--muted); }
  .legend { display: flex; gap: 12px; font-size: 11px; color: #94a3b8; }
  .legend span { display: inline-flex; align-items: center; gap: 5px; }
  .sw { width: 8px; height: 8px; border-radius: 50%; }
  canvas { width: 100%; height: 150px; display: block; }

  .footer {
    text-align: center;
    font-size: 11px;
    color: var(--muted);
    margin-top: 6px;
  }
</style>
</head>
<body>
<div class="wrap">
  <div class="topbar">
    <div class="brand">
      <h1>CLIMATE TELEMETRY</h1>
      <div class="live-badge" id="liveBadge">
        <span class="dot" id="liveDot"></span>
        <span id="liveText">Connecting...</span>
      </div>
    </div>
    <button class="unit-btn" id="unitBtn" onclick="toggleUnit()">&deg;C / &deg;F</button>
  </div>

  <div class="grid">
    <div class="card gauge-card">
      <div class="gauge-title">Temperature</div>
      <div class="svg-wrap">
        <svg viewBox="0 0 120 120">
          <circle class="track" cx="60" cy="60" r="52"></circle>
          <circle class="prog prog-t" id="arcT" cx="60" cy="60" r="52"></circle>
        </svg>
        <div class="gauge-center">
          <div class="gauge-val" id="valT">--.-</div>
          <div class="gauge-unit" id="unitT">&deg;C</div>
        </div>
      </div>
      <div class="minmax">
        <span>Min: <b id="minT">--</b></span>
        <span>Max: <b id="maxT">--</b></span>
      </div>
    </div>

    <div class="card gauge-card">
      <div class="gauge-title">Humidity</div>
      <div class="svg-wrap">
        <svg viewBox="0 0 120 120">
          <circle class="track" cx="60" cy="60" r="52"></circle>
          <circle class="prog prog-h" id="arcH" cx="60" cy="60" r="52"></circle>
        </svg>
        <div class="gauge-center">
          <div class="gauge-val" id="valH">--</div>
          <div class="gauge-unit">% RH</div>
        </div>
      </div>
      <div class="minmax">
        <span>Min: <b id="minH">--</b></span>
        <span>Max: <b id="maxH">--</b></span>
      </div>
    </div>
  </div>

  <div class="card">
    <div class="stats-row">
      <div class="stat-box">
        <div class="stat-label">Feels Like</div>
        <div class="stat-val" id="feelsVal">--.- &deg;C</div>
      </div>
      <div class="stat-box">
        <div class="stat-label">Comfort Status</div>
        <div class="comfort-pill" id="comfortVal">Waiting...</div>
      </div>
    </div>
  </div>

  <div class="card">
    <div class="chart-head">
      <div class="chart-title">Live History</div>
      <div class="legend">
        <span><i class="sw" style="background:#38bdf8"></i>Temp</span>
        <span><i class="sw" style="background:#34d399"></i>Hum %</span>
      </div>
    </div>
    <canvas id="chart"></canvas>
  </div>

  <div class="footer" id="footer">ESP8266 AP Mode &bull; 192.168.4.1</div>
</div>

<script>
  const CIRC = 2 * Math.PI * 52;
  let useF = false;
  let lastData = null;
  let minT = Infinity, maxT = -Infinity;
  let minH = Infinity, maxH = -Infinity;
  const histT = [];
  const histH = [];
  const MAX_PTS = 30;

  function toDispT(c) { return useF ? (c * 9 / 5 + 32) : c; }

  function toggleUnit() {
    useF = !useF;
    document.getElementById('unitT').innerHTML = useF ? '&deg;F' : '&deg;C';
    if (lastData) renderUI(lastData, false);
  }

  function setArc(id, pct) {
    const clamped = Math.max(0, Math.min(1, pct));
    document.getElementById(id).style.strokeDashoffset = CIRC * (1 - clamped);
  }

  function getComfort(t, h) {
    if (t > 32) return { text: 'Hot', bg: 'rgba(251,113,133,0.18)', col: '#fb7185' };
    if (h > 70) return { text: 'Humid', bg: 'rgba(251,191,36,0.18)', col: '#fbbf24' };
    if (h < 30) return { text: 'Dry Air', bg: 'rgba(251,191,36,0.18)', col: '#fbbf24' };
    if (t < 18) return { text: 'Cool', bg: 'rgba(56,189,248,0.18)', col: '#38bdf8' };
    return { text: 'Comfortable', bg: 'rgba(52,211,153,0.18)', col: '#34d399' };
  }

  function renderUI(d, pushHist) {
    const tDisp = toDispT(d.celsius);
    const hiDisp = toDispT(d.heatIndex);
    const uStr = useF ? '&deg;F' : '&deg;C';

    document.getElementById('valT').innerText = tDisp.toFixed(1);
    document.getElementById('valH').innerText = Math.round(d.humidity);
    document.getElementById('feelsVal').innerHTML = hiDisp.toFixed(1) + ' ' + uStr;

    setArc('arcT', d.celsius / 50.0);
    setArc('arcH', d.humidity / 100.0);

    if (pushHist) {
      if (d.celsius < minT) minT = d.celsius;
      if (d.celsius > maxT) maxT = d.celsius;
      if (d.humidity < minH) minH = d.humidity;
      if (d.humidity > maxH) maxH = d.humidity;

      histT.push(d.celsius);
      histH.push(d.humidity);
      if (histT.length > MAX_PTS) { histT.shift(); histH.shift(); }
    }

    if (minT !== Infinity) {
      document.getElementById('minT').innerText = toDispT(minT).toFixed(1);
      document.getElementById('maxT').innerText = toDispT(maxT).toFixed(1);
      document.getElementById('minH').innerText = Math.round(minH) + '%';
      document.getElementById('maxH').innerText = Math.round(maxH) + '%';
    }

    const c = getComfort(d.celsius, d.humidity);
    const cp = document.getElementById('comfortVal');
    cp.innerText = c.text;
    cp.style.background = c.bg;
    cp.style.color = c.col;

    drawChart();
  }

  function drawChart() {
    const canvas = document.getElementById('chart');
    const dpr = window.devicePixelRatio || 1;
    const w = canvas.clientWidth;
    const h = canvas.clientHeight;
    canvas.width = w * dpr;
    canvas.height = h * dpr;
    const ctx = canvas.getContext('2d');
    ctx.scale(dpr, dpr);
    ctx.clearRect(0, 0, w, h);

    // Subtle grid lines
    ctx.strokeStyle = 'rgba(148, 163, 184, 0.1)';
    ctx.lineWidth = 1;
    for (let i = 1; i <= 3; i++) {
      const y = (h / 4) * i;
      ctx.beginPath(); ctx.moveTo(0, y); ctx.lineTo(w, y); ctx.stroke();
    }

    if (histT.length < 2) return;

    function plot(arr, minVal, maxVal, color, fill) {
      ctx.beginPath();
      arr.forEach((v, i) => {
        const x = (i / (MAX_PTS - 1)) * w;
        const norm = (v - minVal) / (maxVal - minVal);
        const y = h - 10 - Math.max(0, Math.min(1, norm)) * (h - 20);
        if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
      });
      ctx.strokeStyle = color;
      ctx.lineWidth = 2.5;
      ctx.stroke();

      // Gradient fill under line
      const lastX = ((arr.length - 1) / (MAX_PTS - 1)) * w;
      ctx.lineTo(lastX, h);
      ctx.lineTo(0, h);
      ctx.closePath();
      const grad = ctx.createLinearGradient(0, 0, 0, h);
      grad.addColorStop(0, fill);
      grad.addColorStop(1, 'rgba(0,0,0,0)');
      ctx.fillStyle = grad;
      ctx.fill();
    }

    plot(histH, 0, 100, '#34d399', 'rgba(52, 211, 153, 0.16)');
    plot(histT, 0, 50, '#38bdf8', 'rgba(56, 189, 248, 0.22)');
  }

  async function fetchData() {
    const dot = document.getElementById('liveDot');
    const txt = document.getElementById('liveText');
    try {
      const res = await fetch('/data');
      const d = await res.json();
      if (!d.valid) {
        dot.classList.add('err');
        txt.innerText = 'Sensor Error';
        txt.style.color = '#fb7185';
        return;
      }
      dot.classList.remove('err');
      txt.innerText = 'Live Telemetry';
      txt.style.color = '#34d399';
      lastData = d;
      renderUI(d, true);
      document.getElementById('footer').innerText = 'Last update: ' + new Date().toLocaleTimeString();
    } catch (e) {
      dot.classList.add('err');
      txt.innerText = 'Reconnecting...';
      txt.style.color = '#fb7185';
    }
  }

  fetchData();
  setInterval(fetchData, 2000);
  window.addEventListener('resize', drawChart);
</script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send_P(200, "text/html", MAIN_page);
}

void handleData() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    server.send(200, "application/json", "{\"valid\":false}");
    return;
  }

  float hi = dht.computeHeatIndex(t, h, false);
  String json = "{\"valid\":true,\"celsius\":" + String(t, 1) +
                ",\"humidity\":" + String(h, 1) +
                ",\"heatIndex\":" + String(hi, 1) + "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ap_ssid, ap_password);

  Serial.println("\nHotspot Started: " + String(ap_ssid));
  Serial.print("Dashboard URL: http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();
}

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ==========================================
// CONFIGURATION
// ==========================================
const char* ssid = "ESP_Dashboard";     
const char* password = "YOUR_AP_PASSWORD";   

// If IR is still backwards, change HIGH to LOW here:
const int IR_TRIGGER_STATE = HIGH; 

// Pin Definitions
const int trigPin = 5; // D1
const int echoPin = 4; // D2
const int irPin = 0;   // D3
const int buzPin = 2;  // D4

ESP8266WebServer server(80);

// ==========================================
// THE DASHBOARD UI 
// ==========================================
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP8266 Sensor Dashboard</title>
  <style>
    :root {
      --bg-color: #0f172a;
      --card-bg: rgba(30, 41, 59, 0.5);
      --glass-border: rgba(255, 255, 255, 0.1);
      --accent-cyan: #06b6d4;
      --accent-red: #ef4444;
      --text-main: #f8fafc;
      --text-muted: #94a3b8;
    }
    
    body {
      margin: 0;
      padding: 0;
      min-height: 100vh;
      background: radial-gradient(circle at top right, #1e1b4b, var(--bg-color));
      font-family: system-ui, -apple-system, sans-serif;
      color: var(--text-main);
      display: flex;
      justify-content: center;
      align-items: center;
    }

    .dashboard {
      background: var(--card-bg);
      backdrop-filter: blur(16px);
      -webkit-backdrop-filter: blur(16px);
      border: 1px solid var(--glass-border);
      border-radius: 24px;
      padding: 2rem;
      width: 90%;
      max-width: 400px;
      box-shadow: 0 25px 50px -12px rgba(0, 0, 0, 0.5);
      display: flex;
      flex-direction: column;
      gap: 2rem;
    }

    .header { text-align: center; }
    .header h1 { margin: 0; font-size: 1.5rem; letter-spacing: 1px; font-weight: 600;}
    .header p { margin: 5px 0 0 0; font-size: 0.9rem; color: var(--text-muted); }

    /* Circular Gauge */
    .gauge-container {
      position: relative;
      width: 200px;
      height: 200px;
      margin: 0 auto;
    }
    .gauge-svg { transform: rotate(-90deg); width: 100%; height: 100%; }
    .gauge-bg { fill: none; stroke: rgba(255,255,255,0.05); stroke-width: 12; }
    .gauge-fill {
      fill: none; stroke: var(--accent-cyan); stroke-width: 12; stroke-linecap: round;
      stroke-dasharray: 440; stroke-dashoffset: 440;
      transition: stroke-dashoffset 0.4s cubic-bezier(0.4, 0, 0.2, 1), stroke 0.4s ease;
    }
    .gauge-text {
      position: absolute; top: 50%; left: 50%; transform: translate(-50%, -50%); text-align: center;
    }
    .dist-value {
      font-size: 3rem; font-weight: bold; margin: 0; line-height: 1;
      text-shadow: 0 0 20px rgba(6, 182, 212, 0.5);
      transition: color 0.4s ease, text-shadow 0.4s ease;
    }
    .dist-unit { font-size: 1rem; color: var(--text-muted); }

    /* Status Grid */
    .status-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 1rem; }
    .status-card {
      background: rgba(0,0,0,0.2); border: 1px solid var(--glass-border);
      border-radius: 16px; padding: 1rem; text-align: center; transition: all 0.3s ease;
    }
    .status-label { font-size: 0.8rem; color: var(--text-muted); text-transform: uppercase; letter-spacing: 1px; margin-bottom: 0.5rem; }
    .indicator {
      display: inline-block; width: 12px; height: 12px; border-radius: 50%;
      background: var(--text-muted); box-shadow: 0 0 0 rgba(0,0,0,0); transition: all 0.3s ease;
    }

    /* Active States */
    .indicator.active-red {
      background: var(--accent-red);
      box-shadow: 0 0 15px var(--accent-red), 0 0 30px var(--accent-red);
      animation: pulse 1s infinite;
    }
    .card-danger {
      border-color: rgba(239, 68, 68, 0.5); background: rgba(239, 68, 68, 0.1);
      animation: wiggle 0.5s ease-in-out infinite alternate;
    }

    @keyframes pulse {
      0% { transform: scale(1); opacity: 1; }
      50% { transform: scale(1.2); opacity: 0.8; }
      100% { transform: scale(1); opacity: 1; }
    }
    @keyframes wiggle {
      0% { transform: translateX(-2px); }
      100% { transform: translateX(2px); }
    }
  </style>
</head>
<body>

  <div class="dashboard">
    <div class="header">
      <h1>SYSTEM MONITOR</h1>
      <p>ESP8266 Live Telemetry</p>
    </div>

    <div class="gauge-container">
      <svg class="gauge-svg" viewBox="0 0 160 160">
        <circle class="gauge-bg" cx="80" cy="80" r="70"></circle>
        <circle class="gauge-fill" id="gaugeCircle" cx="80" cy="80" r="70"></circle>
      </svg>
      <div class="gauge-text">
        <div class="dist-value" id="distValue">--</div>
        <div class="dist-unit">cm</div>
      </div>
    </div>

    <div class="status-grid">
      <div class="status-card" id="irCard">
        <div class="status-label">IR Sensor</div>
        <div class="indicator" id="irIndicator"></div>
      </div>
      <div class="status-card" id="buzzerCard">
        <div class="status-label">Buzzer</div>
        <div class="indicator" id="buzzerIndicator"></div>
      </div>
    </div>
  </div>

  <script>
    const gaugeCircle = document.getElementById('gaugeCircle');
    const distValue = document.getElementById('distValue');
    const irCard = document.getElementById('irCard');
    const irIndicator = document.getElementById('irIndicator');
    const buzzerCard = document.getElementById('buzzerCard');
    const buzzerIndicator = document.getElementById('buzzerIndicator');

    const circumference = 440; 
    const maxDist = 50; 

    async function fetchData() {
      try {
        const response = await fetch('/data');
        const data = await response.json();
        updateUI(data);
      } catch (error) {
        console.error("Error fetching data:", error);
      }
    }

    function updateUI(data) {
      let dist = data.distance;
      distValue.innerText = (dist === 999) ? "MAX" : dist;
      
      let fillPct = Math.min(dist / maxDist, 1);
      let offset = circumference - (fillPct * circumference);
      gaugeCircle.style.strokeDashoffset = offset;

      // Ensure 0 glitches don't trigger the red UI state
      if (dist > 0 && dist < 5) {
        gaugeCircle.style.stroke = 'var(--accent-red)';
        distValue.style.color = 'var(--accent-red)';
        distValue.style.textShadow = '0 0 20px rgba(239, 68, 68, 0.5)';
      } else {
        gaugeCircle.style.stroke = 'var(--accent-cyan)';
        distValue.style.color = 'var(--text-main)';
        distValue.style.textShadow = '0 0 20px rgba(6, 182, 212, 0.5)';
      }

      if (data.ir == 1) {
        irIndicator.classList.add('active-red');
        irCard.classList.add('card-danger');
      } else {
        irIndicator.classList.remove('active-red');
        irCard.classList.remove('card-danger');
      }

      if (data.buzzer == 1) {
        buzzerIndicator.classList.add('active-red');
        buzzerCard.classList.add('card-danger');
      } else {
        buzzerIndicator.classList.remove('active-red');
        buzzerCard.classList.remove('card-danger');
      }
    }

    setInterval(fetchData, 200);
  </script>
</body>
</html>
)rawliteral";

// ==========================================
// SENSOR LOGIC
// ==========================================
long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH, 30000); 
  if (duration == 0) return 999; 
  
  long distance = duration * 0.034 / 2;
  return distance;
}

void setup() {
  Serial.begin(115200);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(irPin, INPUT);
  pinMode(buzPin, OUTPUT);
  
  digitalWrite(buzPin, LOW);

  WiFi.softAP(ssid, password);
  
  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", index_html);
  });

  server.on("/data", HTTP_GET, []() {
    long distance = getDistance();
    
    // Uses the master config variable at the top of the file
    int irState = (digitalRead(irPin) == IR_TRIGGER_STATE) ? 1 : 0; 
    
    int buzzerState = 0;
    
    // Filter out 0cm glitches from ultrasonic sensor
    bool distanceTrigger = (distance > 0 && distance < 5);

    if (distanceTrigger || irState == 1) {
      digitalWrite(buzPin, HIGH);
      buzzerState = 1;
    } else {
      digitalWrite(buzPin, LOW);
      buzzerState = 0;
    }

    String json = "{";
    json += "\"distance\":" + String(distance) + ",";
    json += "\"ir\":" + String(irState) + ",";
    json += "\"buzzer\":" + String(buzzerState);
    json += "}";
    
    server.send(200, "application/json", json);
  });

  server.begin();
}

void loop() {
  server.handleClient();
}

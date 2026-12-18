// ============================================================
//       IoT SMART BUILDING MANAGEMENT SYSTEM 
//       MULTI-ZONE ENTERPRISE AUDIT CONSOLE (ESP32)
//       ** FINAL VERSION: WATER LEAK PERCENTAGE FIX **
// ============================================================

#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// ============================================================
//                  ESP32 Wi-Fi SETTINGS
// ============================================================

const char* apSSID = "Smart_Building_Audit";
const char* apPassword = "REPLACE_WITH_YOUR_OWN_PASSWORD"; // Set a unique password locally before flashing; do not commit it.

WebServer server(80);

// ============================================================
//                     SENSORS & PINS
// ============================================================

#define DHT_PIN 4      // Temp/Hum
#define DHT_TYPE DHT22
DHT dht(DHT_PIN, DHT_TYPE);

#define RAIN_PIN 34    // Weather / Water Leak
#define FLAME1_PIN 32  // Safety
#define FLAME2_PIN 33  // Safety
#define FIRE_PIN 35    // Safety

// --- MULTI-ZONE IR SENSORS ---
#define IR_HALL_PIN 27
#define IR_KITCHEN_PIN 13
#define IR_BEDROOM_PIN 14

#define IR_TRIGGER_STATE LOW 

// ============================================================
//               L298N MOTOR DRIVERS (x2)
// ============================================================

// --- L298N #1 (HALL ZONE) ---
#define L298N_1_ENA 25  // Hall Light Speed/PWM
#define L298N_1_IN1 16  // Hall Light DIR A
#define L298N_1_IN2 17  // Hall Light DIR B

#define L298N_1_ENB 26  // Hall Fan Speed/PWM
#define L298N_1_IN3 18  // Hall Fan DIR A
#define L298N_1_IN4 19  // Hall Fan DIR B

// --- L298N #2 (KITCHEN & BEDROOM ZONE) ---
#define L298N_2_ENA 21  // Kitchen Light Speed/PWM
#define L298N_2_IN1 22  // Kitchen Light DIR A
#define L298N_2_IN2 23  // Kitchen Light DIR B

#define L298N_2_ENB 5   // Bedroom Light Speed/PWM
#define L298N_2_IN3 12  // Bedroom Light DIR A
#define L298N_2_IN4 15  // Bedroom Light DIR B

// ============================================================
//                    VARIABLES & STATES
// ============================================================

float temperature = 0, humidity = 0;
int rainValue = 0;
bool flame1Detected = false, flame2Detected = false, fireDetected = false;
bool autoMode = true;

// Zone Occupancy States
bool personHall = false;
bool personKitchen = false;
bool personBedroom = false;

// Device Power States
bool hallLightState = false;
bool hallFanState = false;
bool kitchenLightState = false;
bool bedroomLightState = false;

// ============================================================
//               VIRTUAL ENERGY MONITOR (VEM)
// ============================================================

const float WATT_LIGHT = 20.0; // 20W LED Room Light
const float WATT_FAN = 70.0;   // 70W Ceiling Fan

unsigned long systemStartTime = 0;

// Tracking Timestamps
unsigned long timeHallLightOn = 0, stampHallLight = 0;
unsigned long timeHallFanOn = 0, stampHallFan = 0;
unsigned long timeKitLightOn = 0, stampKitLight = 0;
unsigned long timeBedLightOn = 0, stampBedLight = 0;

// ============================================================
//       ENTERPRISE AUDIT HTML/CSS/JS (IN FLASH MEMORY)
// ============================================================

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Facility Audit Console</title>
    <style>
        :root {
            --bg: #f4f5f7; --panel: #ffffff; --text-main: #172b4d; --text-muted: #5e6c84;
            --border: #dfe1e6; --primary: #0052cc; --success: #00875a; 
            --warning: #ff991f; --danger: #de350b; --mono: 'Courier New', Courier, monospace;
        }
        body { font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif; background: var(--bg); color: var(--text-main); margin: 0; padding: 20px; }
        .header { border-bottom: 2px solid var(--border); padding-bottom: 15px; margin-bottom: 20px; display: flex; justify-content: space-between; align-items: flex-end; }
        .header h1 { margin: 0; font-size: 22px; color: var(--text-main); text-transform: uppercase; }
        .header .meta { font-size: 12px; color: var(--text-muted); font-family: var(--mono); }
        .dashboard { display: grid; grid-template-columns: repeat(auto-fit, minmax(340px, 1fr)); gap: 20px; }
        .panel { background: var(--panel); border: 1px solid var(--border); border-radius: 4px; padding: 20px; box-shadow: 0 1px 3px rgba(0,0,0,0.05); }
        .panel h2 { margin-top: 0; font-size: 13px; text-transform: uppercase; color: var(--text-muted); border-bottom: 1px solid var(--border); padding-bottom: 8px; margin-bottom: 15px; display: flex; justify-content: space-between;}
        
        .data-table { width: 100%; border-collapse: collapse; margin-bottom: 15px; }
        .data-table th, .data-table td { padding: 8px 5px; border-bottom: 1px solid #f0f0f0; text-align: left; font-size: 13px; }
        .data-table th { font-weight: normal; color: var(--text-muted); width: 50%; }
        .data-table .val { font-family: var(--mono); font-weight: bold; text-align: right; }
        .val-success { color: var(--success); }
        
        .badge { padding: 3px 6px; border-radius: 3px; font-size: 11px; font-weight: bold; text-transform: uppercase; float: right;}
        .badge.ok { background: #e3fcef; color: var(--success); }
        .badge.err { background: #ffebe6; color: var(--danger); animation: blink 1s infinite; }
        .badge.warn { background: #fff0b3; color: var(--warning); }
        .badge.info { background: #deebff; color: var(--primary); }
        .badge.off { background: #ebecf0; color: var(--text-muted); }
        
        .controls { display: flex; gap: 10px; margin-bottom: 8px; }
        .controls button { flex: 1; background: var(--panel); border: 1px solid var(--border); padding: 8px 10px; border-radius: 4px; cursor: pointer; font-size: 11px; font-weight: bold; color: var(--text-main); transition: all 0.2s; }
        .controls button:hover { background: #ebecf0; }
        .controls button.active { background: var(--primary); color: #fff; border-color: var(--primary); }
        .controls button.danger { color: var(--danger); border-color: #ffbdad; }
        
        .log-box { background: #172b4d; color: #36b37e; font-family: var(--mono); padding: 12px; font-size: 12px; height: 120px; overflow-y: auto; border-radius: 4px; border: 1px solid #091e42; margin-top: 20px; }
        .log-entry { margin-bottom: 4px; border-bottom: 1px dashed #2c3e5d; padding-bottom: 2px;}
        .log-time { color: #8777d9; }
        .log-crit { color: #ff5630; font-weight: bold; }
        
        @keyframes blink { 50% { opacity: 0.6; } }
    </style>
</head>
<body>

    <div class="header">
        <div>
            <h1>Multi-Zone Audit Console</h1>
            <div style="font-size: 12px; color: var(--text-muted); margin-top: 5px;">NODE: ESP32-MZ-02 | REGION: INTERNAL</div>
        </div>
        <div class="meta">
            LAST SYNC: <span id="last-sync">--:--:--</span><br>
            STATUS: <span style="color:var(--success); font-weight:bold;">ONLINE</span>
        </div>
    </div>
    
    <div class="dashboard">

        <!-- Zone Occupancy & Environment -->
        <div class="panel">
            <h2>Building Telemetry</h2>
            <table class="data-table">
                <tr><th>ENV_TEMP</th><td class="val"><span id="temp">0.0</span> °C</td></tr>
                <tr><th>ENV_HUMIDITY</th><td class="val"><span id="hum">0.0</span> %</td></tr>
                <tr style="background:#f4f5f7;"><th>OCC_HALL</th><td><span id="ir-hall" class="badge off">IDLE</span></td></tr>
                <tr style="background:#f4f5f7;"><th>OCC_KITCHEN</th><td><span id="ir-kit" class="badge off">IDLE</span></td></tr>
                <tr style="background:#f4f5f7;"><th>OCC_BEDROOM</th><td><span id="ir-bed" class="badge off">IDLE</span></td></tr>
            </table>
        </div>

        <!-- Energy Audit -->
        <div class="panel" style="border-left: 4px solid var(--success);">
            <h2><span>⚡ Energy Monitor</span> <span id="efficiency-badge" class="badge ok">100% EFFICIENT</span></h2>
            <table class="data-table">
                <tr><th>PWR_HALL_LIGHT (20W)</th><td class="val"><span id="wh-hl">0.000</span> Wh</td></tr>
                <tr><th>PWR_HALL_FAN (70W)</th><td class="val"><span id="wh-hf">0.000</span> Wh</td></tr>
                <tr><th>PWR_KIT_LIGHT (20W)</th><td class="val"><span id="wh-kl">0.000</span> Wh</td></tr>
                <tr><th>PWR_BED_LIGHT (20W)</th><td class="val"><span id="wh-bl">0.000</span> Wh</td></tr>
                <tr style="background:#f4f5f7;"><th>TOTAL_ACTUAL_USE</th><td class="val"><span id="wh-total">0.000</span> Wh</td></tr>
                <tr><th>⚡ ENERGY SAVED</th><td class="val val-success"><span id="wh-saved">0.000</span> Wh</td></tr>
            </table>
        </div>

        <!-- System Override & Controls -->
        <div class="panel">
            <h2>System Override</h2>
            
            <div style="font-size: 11px; margin-bottom: 5px; color: var(--text-muted);">SYS_MODE_SELECT</div>
            <div class="controls">
                <button id="btn-auto" onclick="sendCommand('/auto')" class="active">AUTO MODE</button>
                <button id="btn-manual" onclick="sendCommand('/manual')">MANUAL MODE</button>
            </div>

            <div style="font-size: 11px; margin-bottom: 5px; margin-top: 10px; color: var(--text-muted);">HALL (LIGHT & FAN)</div>
            <div class="controls">
                <button onclick="sendCommand('/hall_l/on')">L-ON</button>
                <button onclick="sendCommand('/hall_l/off')" class="danger">L-OFF</button>
                <button onclick="sendCommand('/hall_f/on')">F-ON</button>
                <button onclick="sendCommand('/hall_f/off')" class="danger">F-OFF</button>
            </div>

            <div style="font-size: 11px; margin-bottom: 5px; margin-top: 10px; color: var(--text-muted);">KITCHEN (LIGHT)</div>
            <div class="controls">
                <button onclick="sendCommand('/kit/on')">FORCE ON</button>
                <button onclick="sendCommand('/kit/off')" class="danger">FORCE OFF</button>
            </div>

            <div style="font-size: 11px; margin-bottom: 5px; margin-top: 10px; color: var(--text-muted);">BEDROOM (LIGHT)</div>
            <div class="controls">
                <button onclick="sendCommand('/bed/on')">FORCE ON</button>
                <button onclick="sendCommand('/bed/off')" class="danger">FORCE OFF</button>
            </div>
        </div>

        <!-- Security & Safety Audit -->
        <div class="panel">
            <h2>Safety Subsystems</h2>
            <table class="data-table">
                <!-- UPDATED: Replaced WATER_INGRESS badge with LEAK_DETECTED Percentage -->
                <tr><th>SNS_WATER_ADC</th><td class="val"><span id="rain-val">0000</span></td></tr>
                <tr><th>WATER_LEAK</th><td class="val"><span id="leak-pct">0.0</span> %</td></tr>
                <tr><th>SNS_FLAME_01</th><td><span id="f1-badge" class="badge ok">NOMINAL</span></td></tr>
                <tr><th>SNS_FLAME_02</th><td><span id="f2-badge" class="badge ok">NOMINAL</span></td></tr>
                <tr><th>SNS_SMOKE_FIRE</th><td><span id="fire-badge" class="badge ok">NOMINAL</span></td></tr>
            </table>
        </div>
    </div>

    <!-- Live Event Log -->
    <div class="panel" style="margin-top: 20px;">
        <h2>Live Event Audit Log</h2>
        <div id="terminal" class="log-box">
            <div class="log-entry"><span class="log-time">[SYSTEM]</span> Multi-Zone initialized.</div>
        </div>
    </div>

    <script>
        let lastState = {};

        function addLog(message, isCritical = false) {
            const term = document.getElementById("terminal");
            const time = new Date().toLocaleTimeString('en-US', { hour12: false });
            const critClass = isCritical ? 'log-crit' : '';
            const msgHtml = `<div class="log-entry"><span class="log-time">[${time}]</span> <span class="${critClass}">${message}</span></div>`;
            term.insertAdjacentHTML('beforeend', msgHtml);
            term.scrollTop = term.scrollHeight;
        }

        function sendCommand(url) {
            fetch(url);
            addLog(`USER_OVERRIDE: Executed ${url}`);
            setTimeout(fetchData, 300);
        }

        function updateBadge(id, isAlert, alertText, okText, alertClass = "err") {
            const el = document.getElementById(id);
            el.innerText = isAlert ? alertText : okText;
            el.className = "badge " + (isAlert ? alertClass : "ok");
        }

        function updateOccBadge(id, isActive) {
            const el = document.getElementById(id);
            el.innerText = isActive ? "ACTIVE" : "IDLE";
            el.className = isActive ? "badge info" : "badge off";
        }

        function fetchData() {
            fetch('/data')
                .then(response => response.json())
                .then(data => {
                    document.getElementById("last-sync").innerText = new Date().toLocaleTimeString('en-US', { hour12: false });

                    // Environmental Values
                    document.getElementById("temp").innerText = data.temp.toFixed(1);
                    document.getElementById("hum").innerText = data.hum.toFixed(1);
                    document.getElementById("rain-val").innerText = data.rain.toString().padStart(4, '0');

                    // NEW LOGIC: Convert ADC to Water Leak Percentage (0-4095 inverted)
                    let leakPercentage = ((4095 - data.rain) / 4095.0) * 100.0;
                    if(leakPercentage < 0) leakPercentage = 0;
                    if(leakPercentage > 100) leakPercentage = 100;
                    
                    let leakEl = document.getElementById("leak-pct");
                    leakEl.innerText = leakPercentage.toFixed(1);
                    
                    // Turn percentage text red if leak is over 15%
                    if(leakPercentage > 15) {
                        leakEl.style.color = "var(--danger)";
                    } else {
                        leakEl.style.color = "var(--success)";
                    }

                    // Energy Metrics (Wh)
                    document.getElementById("wh-hl").innerText = data.wh_hl.toFixed(4);
                    document.getElementById("wh-hf").innerText = data.wh_hf.toFixed(4);
                    document.getElementById("wh-kl").innerText = data.wh_kl.toFixed(4);
                    document.getElementById("wh-bl").innerText = data.wh_bl.toFixed(4);
                    document.getElementById("wh-total").innerText = data.wh_total.toFixed(4);
                    document.getElementById("wh-saved").innerText = data.wh_saved.toFixed(4);
                    
                    let eff = ((data.wh_saved / data.wh_max) * 100);
                    if(isNaN(eff)) eff = 100;
                    document.getElementById("efficiency-badge").innerText = eff.toFixed(1) + "% EFFICIENT";
                    document.getElementById("efficiency-badge").className = eff > 50 ? "badge ok" : "badge warn";

                    // Check for changes to log them
                    if(lastState.pHall !== undefined) {
                        if(data.pHall && !lastState.pHall) addLog("ZONE_HALL: Motion detected.");
                        if(data.pKit && !lastState.pKit) addLog("ZONE_KITCHEN: Motion detected.");
                        if(data.pBed && !lastState.pBed) addLog("ZONE_BEDROOM: Motion detected.");
                        
                        if(data.rain < 2000 && lastState.rain >= 2000) addLog("WATER_LEAK: Moisture threshold exceeded (>50%).", true);
                        if(data.fire && !lastState.fire) addLog("CRITICAL ALARM: Smoke/Fire detected!", true);
                        if(data.auto !== lastState.auto) addLog(`SYS_MODE: Changed to ${data.auto ? 'AUTO' : 'MANUAL'}`);
                    }
                    lastState = data;

                    // Badges
                    updateBadge("f1-badge", data.f1, "ALARM", "NOMINAL");
                    updateBadge("f2-badge", data.f2, "ALARM", "NOMINAL");
                    updateBadge("fire-badge", data.fire, "ALARM", "NOMINAL");

                    updateOccBadge("ir-hall", data.pHall);
                    updateOccBadge("ir-kit", data.pKit);
                    updateOccBadge("ir-bed", data.pBed);

                    // Controls state
                    document.getElementById("btn-auto").className = data.auto ? "active" : "";
                    document.getElementById("btn-manual").className = !data.auto ? "active" : "";
                })
                .catch(err => console.log(err));
        }

        setInterval(fetchData, 2000);
        fetchData();
    </script>
</body>
</html>
)rawliteral";


// ============================================================
//                       SETUP
// ============================================================

void setup() {
  Serial.begin(115200);
  systemStartTime = millis();

  // Sensors
  dht.begin();
  
  pinMode(IR_HALL_PIN, INPUT_PULLUP);
  pinMode(IR_KITCHEN_PIN, INPUT_PULLUP);
  pinMode(IR_BEDROOM_PIN, INPUT_PULLUP);
  
  pinMode(RAIN_PIN, INPUT);
  
  pinMode(FLAME1_PIN, INPUT_PULLUP);
  pinMode(FLAME2_PIN, INPUT_PULLUP);
  pinMode(FIRE_PIN, INPUT_PULLUP);

  // L298N #1 (Hall)
  pinMode(L298N_1_IN1, OUTPUT); pinMode(L298N_1_IN2, OUTPUT); pinMode(L298N_1_ENA, OUTPUT);
  pinMode(L298N_1_IN3, OUTPUT); pinMode(L298N_1_IN4, OUTPUT); pinMode(L298N_1_ENB, OUTPUT);

  // L298N #2 (Kitchen & Bed)
  pinMode(L298N_2_IN1, OUTPUT); pinMode(L298N_2_IN2, OUTPUT); pinMode(L298N_2_ENA, OUTPUT);
  pinMode(L298N_2_IN3, OUTPUT); pinMode(L298N_2_IN4, OUTPUT); pinMode(L298N_2_ENB, OUTPUT);

  // Ensure all off at start
  turnOffHallLight(); turnOffHallFan();
  turnOffKitchenLight(); turnOffBedroomLight();

  // START WI-FI
  WiFi.mode(WIFI_AP);
  WiFi.softAP(apSSID, apPassword);

  Serial.println("\nESP32 MULTI-ZONE AUDIT CONSOLE IS LIVE");
  Serial.print("IP: "); Serial.println(WiFi.softAPIP());

  // ==========================================================
  //                 WEB SERVER ROUTES
  // ==========================================================

  server.on("/", []() { server.send(200, "text/html", INDEX_HTML); });

  server.on("/data", []() {
    unsigned long curHL = timeHallLightOn + (hallLightState ? (millis() - stampHallLight) : 0);
    unsigned long curHF = timeHallFanOn + (hallFanState ? (millis() - stampHallFan) : 0);
    unsigned long curKL = timeKitLightOn + (kitchenLightState ? (millis() - stampKitLight) : 0);
    unsigned long curBL = timeBedLightOn + (bedroomLightState ? (millis() - stampBedLight) : 0);
    unsigned long uptime = millis() - systemStartTime;

    float wh_hl = (curHL / 3600000.0) * WATT_LIGHT;
    float wh_hf = (curHF / 3600000.0) * WATT_FAN;
    float wh_kl = (curKL / 3600000.0) * WATT_LIGHT;
    float wh_bl = (curBL / 3600000.0) * WATT_LIGHT;
    
    float whTotal = wh_hl + wh_hf + wh_kl + wh_bl;
    float whMax = (uptime / 3600000.0) * ((WATT_LIGHT*3) + WATT_FAN);
    float whSaved = whMax - whTotal;

    String json = "{";
    json += "\"temp\":" + String(temperature, 1) + ",";
    json += "\"hum\":" + String(humidity, 1) + ",";
    json += "\"pHall\":" + String(personHall ? "true" : "false") + ",";
    json += "\"pKit\":" + String(personKitchen ? "true" : "false") + ",";
    json += "\"pBed\":" + String(personBedroom ? "true" : "false") + ",";
    json += "\"rain\":" + String(rainValue) + ",";
    json += "\"f1\":" + String(flame1Detected ? "true" : "false") + ",";
    json += "\"f2\":" + String(flame2Detected ? "true" : "false") + ",";
    json += "\"fire\":" + String(fireDetected ? "true" : "false") + ",";
    json += "\"auto\":" + String(autoMode ? "true" : "false") + ",";
    
    json += "\"wh_hl\":" + String(wh_hl, 5) + ",";
    json += "\"wh_hf\":" + String(wh_hf, 5) + ",";
    json += "\"wh_kl\":" + String(wh_kl, 5) + ",";
    json += "\"wh_bl\":" + String(wh_bl, 5) + ",";
    json += "\"wh_total\":" + String(whTotal, 5) + ",";
    json += "\"wh_max\":" + String(whMax, 5) + ",";
    json += "\"wh_saved\":" + String(whSaved, 5) + "}";
    
    server.send(200, "application/json", json);
  });

  // SMART OVERRIDE ROUTES
  server.on("/hall_l/on", []() { autoMode = false; turnOnHallLight(); server.send(200, "text/plain", "OK"); });
  server.on("/hall_l/off", []() { autoMode = false; turnOffHallLight(); server.send(200, "text/plain", "OK"); });
  server.on("/hall_f/on", []() { autoMode = false; turnOnHallFan(); server.send(200, "text/plain", "OK"); });
  server.on("/hall_f/off", []() { autoMode = false; turnOffHallFan(); server.send(200, "text/plain", "OK"); });
  
  server.on("/kit/on", []() { autoMode = false; turnOnKitchenLight(); server.send(200, "text/plain", "OK"); });
  server.on("/kit/off", []() { autoMode = false; turnOffKitchenLight(); server.send(200, "text/plain", "OK"); });
  
  server.on("/bed/on", []() { autoMode = false; turnOnBedroomLight(); server.send(200, "text/plain", "OK"); });
  server.on("/bed/off", []() { autoMode = false; turnOffBedroomLight(); server.send(200, "text/plain", "OK"); });

  server.on("/auto", []() { autoMode = true; server.send(200, "text/plain", "OK"); });
  server.on("/manual", []() { autoMode = false; server.send(200, "text/plain", "OK"); });

  server.begin();
}

// ============================================================
//                         LOOP
// ============================================================

void loop() {
  server.handleClient();
  readSensors();
  if (autoMode) { automaticControl(); }
  delay(100); 
}

// ============================================================
//                     READ SENSORS
// ============================================================

void readSensors() {
  personHall = (digitalRead(IR_HALL_PIN) == IR_TRIGGER_STATE);
  personKitchen = (digitalRead(IR_KITCHEN_PIN) == IR_TRIGGER_STATE);
  personBedroom = (digitalRead(IR_BEDROOM_PIN) == IR_TRIGGER_STATE);

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) temperature = t;
  if (!isnan(h)) humidity = h;

  rainValue = analogRead(RAIN_PIN);
  flame1Detected = (digitalRead(FLAME1_PIN) == LOW);
  flame2Detected = (digitalRead(FLAME2_PIN) == LOW);
  fireDetected = (digitalRead(FIRE_PIN) == LOW);
}

// ============================================================
//                 AUTOMATIC CONTROL LOGIC
// ============================================================

void automaticControl() {
  // 1. SAFETY OVERRIDE: Fire shuts down the entire house
  if (flame1Detected || flame2Detected || fireDetected) {
    turnOffHallLight(); turnOffHallFan();
    turnOffKitchenLight(); turnOffBedroomLight();
    return;
  }

  // 2. HALL ZONE 
  if (personHall) { turnOnHallLight(); turnOnHallFan(); } 
  else { turnOffHallLight(); turnOffHallFan(); }

  // 3. KITCHEN ZONE 
  if (personKitchen) { turnOnKitchenLight(); } 
  else { turnOffKitchenLight(); }

  // 4. BEDROOM ZONE 
  if (personBedroom) { turnOnBedroomLight(); } 
  else { turnOffBedroomLight(); }
}

// ============================================================
//          SMART POWER CONTROL FUNCTIONS
// ============================================================

// --- HALL LIGHT ---
void turnOnHallLight() { 
  if (!hallLightState) { hallLightState = true; stampHallLight = millis(); }
  digitalWrite(L298N_1_IN1, HIGH); digitalWrite(L298N_1_IN2, LOW); analogWrite(L298N_1_ENA, 255); 
}
void turnOffHallLight() { 
  if (hallLightState) { hallLightState = false; timeHallLightOn += (millis() - stampHallLight); }
  digitalWrite(L298N_1_IN1, LOW); digitalWrite(L298N_1_IN2, LOW); analogWrite(L298N_1_ENA, 0); 
}

// --- HALL FAN ---
void turnOnHallFan() { 
  if (!hallFanState) { hallFanState = true; stampHallFan = millis(); }
  digitalWrite(L298N_1_IN3, HIGH); digitalWrite(L298N_1_IN4, LOW); analogWrite(L298N_1_ENB, 255); 
}
void turnOffHallFan() { 
  if (hallFanState) { hallFanState = false; timeHallFanOn += (millis() - stampHallFan); }
  digitalWrite(L298N_1_IN3, LOW); digitalWrite(L298N_1_IN4, LOW); analogWrite(L298N_1_ENB, 0); 
}

// --- KITCHEN LIGHT ---
void turnOnKitchenLight() { 
  if (!kitchenLightState) { kitchenLightState = true; stampKitLight = millis(); }
  digitalWrite(L298N_2_IN1, HIGH); digitalWrite(L298N_2_IN2, LOW); analogWrite(L298N_2_ENA, 255); 
}
void turnOffKitchenLight() { 
  if (kitchenLightState) { kitchenLightState = false; timeKitLightOn += (millis() - stampKitLight); }
  digitalWrite(L298N_2_IN1, LOW); digitalWrite(L298N_2_IN2, LOW); analogWrite(L298N_2_ENA, 0); 
}

// --- BEDROOM LIGHT ---
void turnOnBedroomLight() { 
  if (!bedroomLightState) { bedroomLightState = true; stampBedLight = millis(); }
  digitalWrite(L298N_2_IN3, HIGH); digitalWrite(L298N_2_IN4, LOW); analogWrite(L298N_2_ENB, 255); 
}
void turnOffBedroomLight() { 
  if (bedroomLightState) { bedroomLightState = false; timeBedLightOn += (millis() - stampBedLight); }
  digitalWrite(L298N_2_IN3, LOW); digitalWrite(L298N_2_IN4, LOW); analogWrite(L298N_2_ENB, 0); 
}
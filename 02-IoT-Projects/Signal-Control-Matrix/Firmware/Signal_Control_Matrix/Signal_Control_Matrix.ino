#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>

// Replace with your actual network credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Signal Light Pins
const int pinRed = 4;
const int pinYellow = 5;
const int pinGreen = 6;

WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);

// State tracking
int activeLight = 0; 
int currentBrightness = 255; 

// Traffic Sequencer Variables
bool autoMode = false;
unsigned long lastSequenceTime = 0;
// Traffic light timings (in milliseconds)
const unsigned long greenDuration = 5000;
const unsigned long yellowDuration = 2000;
const unsigned long redDuration = 5000;

const char* htmlDashboard = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>Signal Control Matrix</title>
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
  <style>
    :root {
      --bg: #090a0f;
      --glass: rgba(255, 255, 255, 0.03);
      --border: rgba(255, 255, 255, 0.08);
      --red: #ff2a2a;
      --yellow: #ffcc00;
      --green: #00e676;
      --intensity: 1;
    }
    
    body {
      background-color: var(--bg);
      background-image: radial-gradient(circle at 50% 0%, rgba(20, 30, 50, 1) 0%, var(--bg) 70%);
      color: #fff;
      font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
      margin: 0;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      min-height: 100vh;
      overflow: hidden;
      user-select: none;
    }

    /* CSS Screen Shake for Haptic Illusion */
    @keyframes shake {
      0% { transform: translate(1px, 1px) rotate(0deg); }
      20% { transform: translate(-2px, -1px) rotate(-1deg); }
      40% { transform: translate(1px, 2px) rotate(1deg); }
      60% { transform: translate(-2px, 1px) rotate(0deg); }
      80% { transform: translate(1px, -1px) rotate(1deg); }
      100% { transform: translate(0px, 0px) rotate(0deg); }
    }
    .shake-active { animation: shake 0.15s cubic-bezier(.36,.07,.19,.97) both; }

    .header { text-align: center; margin-bottom: 25px; z-index: 10; }
    h1 { font-size: 24px; font-weight: 300; letter-spacing: 4px; margin: 0 0 10px 0; text-transform: uppercase; }
    #ws-status { font-size: 12px; letter-spacing: 2px; color: #8892b0; }

    .signal-housing {
      background: var(--glass);
      backdrop-filter: blur(10px);
      -webkit-backdrop-filter: blur(10px);
      border: 1px solid var(--border);
      border-radius: 40px;
      padding: 30px;
      display: flex;
      flex-direction: column;
      align-items: center;
      gap: 25px;
      box-shadow: 0 25px 50px rgba(0,0,0,0.5), inset 0 0 0 1px rgba(255,255,255,0.05);
      z-index: 10;
      position: relative;
    }

    /* Auto Button */
    .auto-btn {
      padding: 12px 25px;
      background: rgba(255, 255, 255, 0.05);
      border: 1px solid rgba(255,255,255,0.2);
      border-radius: 20px;
      color: #fff;
      font-size: 12px;
      letter-spacing: 3px;
      text-transform: uppercase;
      cursor: pointer;
      transition: all 0.3s ease;
      box-shadow: 0 5px 15px rgba(0,0,0,0.3);
    }
    .auto-btn.active {
      background: #fff;
      color: #000;
      box-shadow: 0 0 20px rgba(255,255,255,0.5);
    }

    .light-btn {
      width: 80px; height: 80px; border-radius: 50%;
      border: 2px solid rgba(255,255,255,0.1); cursor: pointer;
      position: relative; background: #111; opacity: 0.4;
      transition: all 0.2s cubic-bezier(0.175, 0.885, 0.32, 1.275);
      box-shadow: inset 0 0 20px rgba(0,0,0,1);
      -webkit-tap-highlight-color: transparent;
    }
    .light-btn::after {
      content: ''; position: absolute; top: 15%; left: 15%; width: 30%; height: 30%;
      background: rgba(255,255,255,0.2); border-radius: 50%; filter: blur(2px);
    }
    .light-btn:active { transform: scale(0.95); } /* Physical press down effect */

    .light-btn.active-1 { background: var(--red); opacity: var(--intensity); border-color: var(--red); transform: scale(1.1); box-shadow: 0 0 calc(50px * var(--intensity)) var(--red), 0 0 calc(80px * var(--intensity)) rgba(255, 42, 42, 0.4); }
    .light-btn.active-2 { background: var(--yellow); opacity: var(--intensity); border-color: var(--yellow); transform: scale(1.1); box-shadow: 0 0 calc(50px * var(--intensity)) var(--yellow), 0 0 calc(80px * var(--intensity)) rgba(255, 204, 0, 0.4); }
    .light-btn.active-3 { background: var(--green); opacity: var(--intensity); border-color: var(--green); transform: scale(1.1); box-shadow: 0 0 calc(50px * var(--intensity)) var(--green), 0 0 calc(80px * var(--intensity)) rgba(0, 230, 118, 0.4); }

    .slider-container { width: 100%; margin-top: 5px; display: flex; flex-direction: column; align-items: center; gap: 10px; }
    .slider-label { font-size: 10px; letter-spacing: 2px; color: #8892b0; text-transform: uppercase; }
    input[type=range] { -webkit-appearance: none; width: 100%; background: transparent; }
    input[type=range]:focus { outline: none; }
    input[type=range]::-webkit-slider-runnable-track { width: 100%; height: 6px; cursor: pointer; background: rgba(255, 255, 255, 0.1); border-radius: 3px; }
    input[type=range]::-webkit-slider-thumb { height: 20px; width: 20px; border-radius: 50%; background: #fff; cursor: pointer; -webkit-appearance: none; margin-top: -7px; box-shadow: 0 0 10px rgba(255,255,255,0.5); }

    .bg-glow {
      position: absolute; top: 50%; left: 50%; transform: translate(-50%, -50%);
      width: 400px; height: 400px; border-radius: 50%; filter: blur(100px);
      opacity: calc(0.15 * var(--intensity)); 
      transition: background 0.8s ease; z-index: 0; pointer-events: none;
    }
  </style>
  <script>
    const gateway = `ws://${window.location.hostname}:81/`;
    let websocket;
    let autoActive = false;

    // Initialize Web Audio API context
    const AudioContext = window.AudioContext || window.webkitAudioContext;
    const audioCtx = new AudioContext();

    function triggerHapticFeedback() {
      // 1. CSS Screen Shake
      document.body.classList.remove('shake-active');
      void document.body.offsetWidth; // Trigger CSS reflow
      document.body.classList.add('shake-active');

      // 2. Synthesize deep mechanical "thump"
      if(audioCtx.state === 'suspended') audioCtx.resume();
      const osc = audioCtx.createOscillator();
      const gainNode = audioCtx.createGain();
      
      osc.type = 'square';
      osc.frequency.setValueAtTime(100, audioCtx.currentTime); // Low frequency
      osc.frequency.exponentialRampToValueAtTime(20, audioCtx.currentTime + 0.1); // Drop off quickly
      
      gainNode.gain.setValueAtTime(0.3, audioCtx.currentTime);
      gainNode.gain.exponentialRampToValueAtTime(0.01, audioCtx.currentTime + 0.1);
      
      osc.connect(gainNode);
      gainNode.connect(audioCtx.destination);
      osc.start();
      osc.stop(audioCtx.currentTime + 0.1);
    }

    function initWebSocket() {
      websocket = new WebSocket(gateway);
      websocket.onopen = () => {
        document.getElementById('ws-status').innerHTML = '● UPLINK ACTIVE';
        document.getElementById('ws-status').style.color = '#00e676';
      };
      websocket.onclose = () => {
        document.getElementById('ws-status').innerHTML = '● CONNECTION LOST';
        document.getElementById('ws-status').style.color = '#ff2a2a';
        setTimeout(initWebSocket, 2000);
      };
      websocket.onmessage = (event) => {
        const msg = event.data;
        if (msg.startsWith("B:")) {
          const val = parseInt(msg.substring(2));
          document.getElementById('brightness-slider').value = val;
          document.documentElement.style.setProperty('--intensity', val / 255);
        } else if (msg.startsWith("A:")) {
          autoActive = (msg.substring(2) === "1");
          document.getElementById('btn-auto').className = autoActive ? "auto-btn active" : "auto-btn";
        } else {
          updateUI(parseInt(msg));
        }
      };
    }

    function sendCommand(cmd) {
      triggerHapticFeedback();
      if(websocket.readyState === WebSocket.OPEN) {
        websocket.send(cmd.toString());
      }
    }

    function toggleAuto() {
      triggerHapticFeedback();
      autoActive = !autoActive;
      if(websocket.readyState === WebSocket.OPEN) {
        websocket.send("A:" + (autoActive ? "1" : "0"));
      }
    }

    function sendBrightness(val) {
      document.documentElement.style.setProperty('--intensity', val / 255);
      if(websocket.readyState === WebSocket.OPEN) {
        websocket.send("B:" + val);
      }
    }

    function updateUI(state) {
      const redBtn = document.getElementById('btn-red');
      const yellowBtn = document.getElementById('btn-yellow');
      const greenBtn = document.getElementById('btn-green');
      const glow = document.getElementById('bg-glow');

      redBtn.className = 'light-btn';
      yellowBtn.className = 'light-btn';
      greenBtn.className = 'light-btn';
      glow.style.background = 'transparent';

      if (state === 1) { redBtn.classList.add('active-1'); glow.style.background = 'var(--red)'; }
      else if (state === 2) { yellowBtn.classList.add('active-2'); glow.style.background = 'var(--yellow)'; }
      else if (state === 3) { greenBtn.classList.add('active-3'); glow.style.background = 'var(--green)'; }
    }

    // Ensure audio context starts on first touch
    document.addEventListener('touchstart', () => {
      if(audioCtx.state === 'suspended') audioCtx.resume();
    }, {once: true});

    window.addEventListener('load', initWebSocket);
  </script>
</head>
<body>
  
  <div class="bg-glow" id="bg-glow"></div>

  <div class="header">
    <h1>Signal Matrix</h1>
    <div id="ws-status">● CONNECTING...</div>
  </div>

  <div class="signal-housing">
    <div class="auto-btn" id="btn-auto" onclick="toggleAuto()">Auto-Sequence</div>
    
    <div id="btn-red" class="light-btn" onclick="sendCommand(1)"></div>
    <div id="btn-yellow" class="light-btn" onclick="sendCommand(2)"></div>
    <div id="btn-green" class="light-btn" onclick="sendCommand(3)"></div>
    
    <div class="slider-container">
      <div class="slider-label">Intensity Level</div>
      <!-- Added onchange for haptic feedback when dragging stops -->
      <input type="range" id="brightness-slider" min="0" max="255" value="255" oninput="sendBrightness(this.value)" onchange="triggerHapticFeedback()">
    </div>
  </div>

</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", htmlDashboard);
}

void updateHardware() {
  analogWrite(pinRed, (activeLight == 1) ? currentBrightness : 0);
  analogWrite(pinYellow, (activeLight == 2) ? currentBrightness : 0);
  analogWrite(pinGreen, (activeLight == 3) ? currentBrightness : 0);
}

void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if (type == WStype_TEXT) {
    String msg = String((char*)payload);
    
    if (msg.startsWith("B:")) {
      currentBrightness = msg.substring(2).toInt();
      updateHardware();
      webSocket.broadcastTXT(msg);
    } 
    else if (msg.startsWith("A:")) {
      autoMode = (msg.substring(2) == "1");
      if (autoMode) {
        // Start sequence at Green
        activeLight = 3;
        lastSequenceTime = millis();
        updateHardware();
        webSocket.broadcastTXT("3");
      } else {
        // Turn off when disabling auto
        activeLight = 0;
        updateHardware();
        webSocket.broadcastTXT("0");
      }
      webSocket.broadcastTXT(msg); // Echo auto mode state
    }
    else {
      // Manual color override turns off Auto Mode
      if (autoMode) {
        autoMode = false;
        webSocket.broadcastTXT("A:0");
      }
      
      int cmd = msg.toInt();
      if (activeLight == cmd) {
        activeLight = 0; 
      } else {
        activeLight = cmd;
      }
      
      updateHardware();
      String stateStr = String(activeLight);
      webSocket.broadcastTXT(stateStr);
    }
  }
}

void setup() {
  Serial.begin(115200);
  
  pinMode(pinRed, OUTPUT);
  pinMode(pinYellow, OUTPUT);
  pinMode(pinGreen, OUTPUT);
  
  updateHardware();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nReady!");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();

  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
}

void loop() {
  server.handleClient();
  webSocket.loop(); 
  
  // --- Non-Blocking Traffic Sequencer ---
  if (autoMode) {
    unsigned long currentMillis = millis();
    
    // State 3 (Green) -> State 2 (Yellow)
    if (activeLight == 3 && (currentMillis - lastSequenceTime >= greenDuration)) {
      activeLight = 2;
      lastSequenceTime = currentMillis;
      updateHardware();
      webSocket.broadcastTXT("2");
    }
    // State 2 (Yellow) -> State 1 (Red)
    else if (activeLight == 2 && (currentMillis - lastSequenceTime >= yellowDuration)) {
      activeLight = 1;
      lastSequenceTime = currentMillis;
      updateHardware();
      webSocket.broadcastTXT("1");
    }
    // State 1 (Red) -> State 3 (Green)
    else if (activeLight == 1 && (currentMillis - lastSequenceTime >= redDuration)) {
      activeLight = 3;
      lastSequenceTime = currentMillis;
      updateHardware();
      webSocket.broadcastTXT("3");
    }
  }
}
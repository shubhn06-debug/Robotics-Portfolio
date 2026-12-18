#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <WebSocketsServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <DHT.h>
#include <time.h>
#include <sys/time.h>

// --- INCLUDE CUSTOM FONTS ---
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSerif9pt7b.h>
#include <Fonts/FreeMono9pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>

// ==============================
// 1. CONFIGURATION
// ==============================
const char* ap_ssid = "ESP8266_Matrix";
const char* ap_password = "REPLACE_WITH_YOUR_OWN_PASSWORD"; // Set locally before flashing; do not commit your private password.

#define i2c_Address 0x3c
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define DHTPIN 14 
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ==============================
// 2. SYSTEM VARIABLES
// ==============================
ESP8266WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);
bool isDisplayInverted = false;

bool screenNeedsUpdate = false;
unsigned long lastFrameTime = 0;
const int frameRateDelay = 30; // ~33 FPS

enum AppMode { APP_STATIC, APP_CLOCK, APP_TEMP, APP_EMOTION };
AppMode currentApp = APP_STATIC;
unsigned long lastClockUpdate = 0;
unsigned long lastTempUpdate = 0;
bool timeSynced = false;

// --- ANIMATED ROBO EMOTION VARIABLES ---
enum EmotionState { EMO_NORMAL, EMO_HAPPY, EMO_ANGRY, EMO_SAD };
EmotionState currentEmotion = EMO_NORMAL;
unsigned long lastEmotionUpdate = 0;

// Easing variables for smooth animations
float animHappy = 0.0;
float animAngry = 0.0;
float animSad = 0.0;
float animBlink = 0.0;

unsigned long lastBlinkTime = 0;
bool isBlinking = false;
const int blinkDuration = 150;

// ==============================
// 3. WEB INTERFACE (HTML/JS/CSS)
// ==============================
const char* htmlDashboard = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <title>OLED Matrix Interface</title>
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no, viewport-fit=cover">
  <style>
    :root { --bg: #03050a; --cyan: #00f3ff; --magenta: #ff00ea; --glass: rgba(10, 20, 35, 0.65); --glass-border: rgba(0, 243, 255, 0.25); }
    body { background-color: var(--bg); color: #fff; font-family: -apple-system, sans-serif; margin: 0; display: flex; flex-direction: column; align-items: center; min-height: 100vh; overflow-x: hidden; user-select: none; touch-action: none; }
    .header { text-align: center; margin: 20px 0 15px 0; z-index: 10; width: 100%; }
    h1 { font-size: 20px; font-weight: 500; letter-spacing: 4px; margin: 0 0 5px 0; text-transform: uppercase; text-shadow: 0 0 15px var(--cyan); }
    #ws-status { font-size: 10px; letter-spacing: 2px; color: var(--cyan); text-transform: uppercase; transition: color 0.3s ease; }
    .canvas-wrapper { position: relative; background: var(--glass); border: 1px solid var(--glass-border); border-radius: 16px; padding: 15px; box-shadow: 0 15px 35px rgba(0,243,255,0.1); z-index: 10; transition: transform 0.3s ease; }
    canvas { background-color: #000; border-radius: 8px; border: 1px solid rgba(255, 255, 255, 0.1); cursor: crosshair; display: block; }
    .dock-container { display: flex; flex-direction: column; gap: 12px; margin-top: 20px; margin-bottom: 25px; z-index: 10; width: 90%; max-width: 400px; }
    .control-dock { display: flex; justify-content: center; gap: 10px; flex-wrap: wrap; background: var(--glass); padding: 10px 15px; border-radius: 20px; border: 1px solid var(--glass-border); backdrop-filter: blur(10px); }
    
    .tool-btn { background: transparent; border: 1px solid rgba(255,255,255,0.2); border-radius: 12px; color: #fff; padding: 12px; font-size: 11px; letter-spacing: 1px; text-transform: uppercase; font-weight: 600; cursor: pointer; flex: 1; text-align: center; transition: all 0.2s cubic-bezier(0.4, 0, 0.2, 1); }
    .tool-btn:active { transform: scale(0.92); }
    .tool-btn.active { background: var(--cyan); color: #000; border-color: var(--cyan); box-shadow: 0 0 15px rgba(0,243,255,0.4); }
    .btn-danger { border-color: var(--magenta); color: var(--magenta); }
    
    .text-input-wrapper { display: flex; gap: 8px; width: 100%; }
    input[type="text"] { flex: 1; background: rgba(0,0,0,0.5); border: 1px solid var(--glass-border); border-radius: 12px; color: var(--cyan); padding: 10px 15px; font-size: 14px; outline: none; transition: box-shadow 0.3s ease; }
    input[type="text"]:focus { box-shadow: 0 0 15px rgba(0,243,255,0.2); }
    
    select.tool-btn { appearance: none; -webkit-appearance: none; background: rgba(0,0,0,0.5); padding: 0 10px; flex: 0.3; }
    select option { background: var(--bg); color: #fff; }
    input[type="file"] { display: none; }

    /* Animated Robo Button CSS */
    .robo-btn { color: #000; background: var(--cyan); border: none; font-weight: bold; animation: pulse 2s infinite; letter-spacing: 2px;}
    @keyframes pulse { 
      0% { box-shadow: 0 0 10px rgba(0,243,255,0.4); } 
      50% { box-shadow: 0 0 25px rgba(0,243,255,0.9); } 
      100% { box-shadow: 0 0 10px rgba(0,243,255,0.4); } 
    }
  </style>
  <script>
    const gateway = `ws://${window.location.hostname}:81/`;
    let websocket;
    let canvas, ctx;
    let isDrawing = false;
    let startX = 0, startY = 0, lastX = 0, lastY = 0;
    let currentMode = 'DRAW'; 
    let savedImageData;

    function initWebSocket() {
      websocket = new WebSocket(gateway);
      websocket.onopen = () => { 
        document.getElementById('ws-status').innerHTML = '● UPLINK ACTIVE'; 
        document.getElementById('ws-status').style.color = 'var(--cyan)'; 
        websocket.send('TIME:' + Math.floor(Date.now() / 1000));
      };
      websocket.onclose = () => { 
        document.getElementById('ws-status').innerHTML = '● UPLINK LOST'; 
        document.getElementById('ws-status').style.color = 'var(--magenta)'; 
        setTimeout(initWebSocket, 2000); 
      };
    }

    function initCanvas() {
      canvas = document.getElementById('drawCanvas');
      ctx = canvas.getContext('2d');
      ctx.strokeStyle = '#00f3ff'; ctx.lineWidth = 3; ctx.lineCap = 'round'; ctx.lineJoin = 'round';

      canvas.addEventListener('mousedown', handleStart);
      canvas.addEventListener('mousemove', handleMove);
      canvas.addEventListener('mouseup', handleEnd);
      canvas.addEventListener('touchstart', handleStart, {passive: false});
      canvas.addEventListener('touchmove', handleMove, {passive: false});
      canvas.addEventListener('touchend', handleEnd, {passive: false});
    }

    function getPos(evt) {
      const rect = canvas.getBoundingClientRect();
      if(evt.touches && evt.touches.length > 0) return { x: evt.touches[0].clientX - rect.left, y: evt.touches[0].clientY - rect.top };
      else if (evt.changedTouches && evt.changedTouches.length > 0) return { x: evt.changedTouches[0].clientX - rect.left, y: evt.changedTouches[0].clientY - rect.top };
      return { x: evt.clientX - rect.left, y: evt.clientY - rect.top };
    }

    function handleStart(e) {
      e.preventDefault();
      isDrawing = true; 
      const pos = getPos(e);
      startX = pos.x; startY = pos.y; lastX = pos.x; lastY = pos.y;
      savedImageData = ctx.getImageData(0, 0, canvas.width, canvas.height);
    }

    function handleMove(e) {
      e.preventDefault();
      if (!isDrawing) return;
      const pos = getPos(e);
      
      if (currentMode === 'DRAW') {
        ctx.beginPath(); ctx.moveTo(lastX, lastY); ctx.lineTo(pos.x, pos.y); ctx.stroke();
        if(websocket.readyState === WebSocket.OPEN) websocket.send(`L:${Math.round(lastX/2)},${Math.round(lastY/2)},${Math.round(pos.x/2)},${Math.round(pos.y/2)}`); 
        lastX = pos.x; lastY = pos.y;
      } else {
        ctx.putImageData(savedImageData, 0, 0);
        ctx.beginPath();
        if (currentMode === 'RECT') ctx.rect(startX, startY, pos.x - startX, pos.y - startY);
        else if (currentMode === 'CIRCLE') {
          const r = Math.sqrt(Math.pow(pos.x - startX, 2) + Math.pow(pos.y - startY, 2));
          ctx.arc(startX, startY, r, 0, 2 * Math.PI);
        }
        ctx.stroke();
      }
    }

    function handleEnd(e) {
      e.preventDefault();
      if (!isDrawing) return;
      isDrawing = false;
      if (currentMode !== 'DRAW') {
        const pos = getPos(e);
        const x1 = Math.round(startX/2), y1 = Math.round(startY/2), x2 = Math.round(pos.x/2), y2 = Math.round(pos.y/2);
        if (currentMode === 'RECT') { if(websocket.readyState === WebSocket.OPEN) websocket.send(`R:${x1},${y1},${x2-x1},${y2-y1}`); }
        else if (currentMode === 'CIRCLE') {
          let r = Math.round(Math.sqrt(Math.pow(x2 - x1, 2) + Math.pow(y2 - y1, 2)));
          if(websocket.readyState === WebSocket.OPEN) websocket.send(`C:${x1},${y1},${r}`);
        }
      }
    }

    function setMode(mode) {
      currentMode = mode;
      document.querySelectorAll('.draw-btn').forEach(b => b.classList.remove('active'));
      document.getElementById('btn-' + mode.toLowerCase()).classList.add('active');
    }

    function sendCommand(cmd) {
      if (cmd === 'C') ctx.clearRect(0, 0, canvas.width, canvas.height);
      if(websocket.readyState === WebSocket.OPEN) websocket.send(cmd);
    }
    
    function sendText() {
      const input = document.getElementById('textMsg');
      const font = document.getElementById('fontSelect').value;
      if(input.value.trim() !== '' && websocket.readyState === WebSocket.OPEN) {
        websocket.send('TXT:' + font + ':' + input.value);
        ctx.clearRect(0, 0, canvas.width, canvas.height);
        input.value = ''; 
      }
    }

    function uploadImage(e) {
      const file = e.target.files[0];
      if(!file) return;
      const reader = new FileReader();
      reader.onload = (event) => {
        const img = new Image();
        img.onload = () => {
          const offCanvas = document.createElement('canvas');
          offCanvas.width = 128; offCanvas.height = 64;
          const offCtx = offCanvas.getContext('2d');
          
          offCtx.fillStyle = 'black'; offCtx.fillRect(0,0,128,64);
          const scale = Math.min(128/img.width, 64/img.height);
          const w = img.width * scale, h = img.height * scale;
          offCtx.drawImage(img, (128 - w)/2, (64 - h)/2, w, h);
          
          ctx.clearRect(0, 0, canvas.width, canvas.height);
          ctx.drawImage(offCanvas, 0, 0, 128, 64, 0, 0, 256, 128);

          const imgData = offCtx.getImageData(0,0,128,64).data;
          let hexString = "IMG:";
          for(let p = 0; p < 8192; p += 8) {
             let byteVal = 0;
             for(let bit = 0; bit < 8; bit++) {
                const i = (p + bit) * 4;
                const brightness = (imgData[i] + imgData[i+1] + imgData[i+2]) / 3;
                if(brightness > 127) byteVal |= (1 << (7 - bit));
             }
             let hex = byteVal.toString(16);
             if(hex.length === 1) hex = "0" + hex;
             hexString += hex;
          }
          if(websocket.readyState === WebSocket.OPEN) websocket.send(hexString);
        };
        img.src = event.target.result;
      };
      reader.readAsDataURL(file);
    }

    window.addEventListener('load', () => { 
        initWebSocket(); 
        initCanvas(); 
        document.getElementById('img-upload').addEventListener('change', uploadImage); 
    });
  </script>
</head>
<body>
  <div class="header">
    <h1>Matrix Interface</h1>
    <div id="ws-status">● CONNECTING...</div>
  </div>
  <div class="canvas-wrapper">
    <canvas id="drawCanvas" width="256" height="128"></canvas>
  </div>
  <div class="dock-container">
    
    <!-- Drawing Tools -->
    <div class="control-dock">
      <button id="btn-draw" class="tool-btn draw-btn active" onclick="setMode('DRAW')">Pen</button>
      <button id="btn-rect" class="tool-btn draw-btn" onclick="setMode('RECT')">Box</button>
      <button id="btn-circle" class="tool-btn draw-btn" onclick="setMode('CIRCLE')">Orb</button>
      <label class="tool-btn" style="display: flex; align-items: center; justify-content: center; margin: 0;">
        IMG <input type="file" id="img-upload" accept="image/*">
      </label>
    </div>

    <!-- Enhanced Text Input App -->
    <div class="text-input-wrapper">
      <select id="fontSelect" class="tool-btn">
        <option value="0">Term</option>
        <option value="1">Sans</option>
        <option value="2">Serif</option>
        <option value="3">Mono</option>
        <option value="4">Bold</option>
      </select>
      <input type="text" id="textMsg" placeholder="Cast message..." onkeydown="if(event.key === 'Enter') sendText()">
      <button class="tool-btn" style="flex: 0.3;" onclick="sendText()">Send</button>
    </div>

    <!-- Smart Apps & System -->
    <div class="control-dock">
      <button class="tool-btn robo-btn" onclick="sendCommand('APP:EMOTION')">🤖 ROBO</button>
      <button class="tool-btn" onclick="sendCommand('APP:CLOCK')">Clock</button>
      <button class="tool-btn" onclick="sendCommand('APP:TEMP')">DHT11</button> 
      <button class="tool-btn" onclick="sendCommand('I')">Invert</button>
      <button class="tool-btn btn-danger" onclick="sendCommand('C')">Clear</button>
    </div>

  </div>
</body>
</html>
)rawliteral";

// ==============================
// 4. BACKEND LOGIC
// ==============================

void handleRoot() {
  server.send(200, "text/html", htmlDashboard);
}

void resetToStaticApp() {
  currentApp = APP_STATIC;
  display.setFont(NULL);
}

void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  if (type == WStype_TEXT) {
    String msg = String((char*)payload);
    
    if (msg.startsWith("TIME:")) {
      long epochUTC = msg.substring(5).toInt();
      setenv("TZ", "IST-5:30", 1); 
      tzset();
      struct timeval tv;
      tv.tv_sec = epochUTC;
      tv.tv_usec = 0;
      settimeofday(&tv, NULL);
      timeSynced = true;
      return;
    }

    if (msg == "APP:CLOCK") {
      resetToStaticApp();
      currentApp = APP_CLOCK;
      display.clearDisplay();
      screenNeedsUpdate = true;
      return;
    }
    if (msg == "APP:TEMP") {
      resetToStaticApp();
      currentApp = APP_TEMP;
      display.clearDisplay();
      screenNeedsUpdate = true;
      return;
    }
    
    // --- APP: ROBO EMOTIONS ---
    if (msg == "APP:EMOTION") {
      if (currentApp != APP_EMOTION) {
        resetToStaticApp();
        currentApp = APP_EMOTION;
        currentEmotion = EMO_NORMAL;
      } else {
        currentEmotion = (EmotionState)((currentEmotion + 1) % 4); 
      }
      screenNeedsUpdate = true;
      return;
    }

    if (msg.startsWith("TXT:")) {
      resetToStaticApp();
      int firstColon = msg.indexOf(':');
      int secondColon = msg.indexOf(':', firstColon + 1);
      
      if (secondColon > 0) {
        int fontId = msg.substring(firstColon + 1, secondColon).toInt();
        String textStr = msg.substring(secondColon + 1);
        
        display.clearDisplay();
        
        if (fontId == 1) { display.setFont(&FreeSans9pt7b); display.setTextSize(1); display.setCursor(0, 32); }
        else if (fontId == 2) { display.setFont(&FreeSerif9pt7b); display.setTextSize(1); display.setCursor(0, 32); }
        else if (fontId == 3) { display.setFont(&FreeMono9pt7b); display.setTextSize(1); display.setCursor(0, 32); }
        else if (fontId == 4) { display.setFont(&FreeSansBold12pt7b); display.setTextSize(1); display.setCursor(0, 38); }
        else { display.setFont(NULL); display.setTextSize(2); display.setCursor(0, 20); }
        
        display.println(textStr);
        display.setFont(NULL); display.setTextSize(1); 
        screenNeedsUpdate = true;
      }
      return;
    }

    if (msg.startsWith("IMG:")) {
      resetToStaticApp();
      uint8_t bmp[1024];
      for(int i = 0; i < 1024; i++) {
        String hexByte = msg.substring(4 + (i * 2), 4 + (i * 2) + 2);
        bmp[i] = (uint8_t) strtol(hexByte.c_str(), NULL, 16);
      }
      display.clearDisplay();
      display.drawBitmap(0, 0, bmp, 128, 64, SH110X_WHITE);
      screenNeedsUpdate = true;
    }
    else if (msg == "C") { resetToStaticApp(); display.clearDisplay(); screenNeedsUpdate = true; } 
    else if (msg == "I") { isDisplayInverted = !isDisplayInverted; display.invertDisplay(isDisplayInverted); }
    else if (msg.startsWith("L:")) {
      resetToStaticApp();
      msg = msg.substring(2);
      int c1 = msg.indexOf(','); int c2 = msg.indexOf(',', c1 + 1); int c3 = msg.indexOf(',', c2 + 1);
      if(c1 > 0 && c2 > 0 && c3 > 0) { display.drawLine(msg.substring(0, c1).toInt(), msg.substring(c1 + 1, c2).toInt(), msg.substring(c2 + 1, c3).toInt(), msg.substring(c3 + 1).toInt(), SH110X_WHITE); screenNeedsUpdate = true; }
    }
    else if (msg.startsWith("R:")) {
      resetToStaticApp();
      msg = msg.substring(2);
      int c1 = msg.indexOf(','); int c2 = msg.indexOf(',', c1 + 1); int c3 = msg.indexOf(',', c2 + 1);
      if(c1 > 0 && c2 > 0 && c3 > 0) { display.drawRect(msg.substring(0, c1).toInt(), msg.substring(c1 + 1, c2).toInt(), msg.substring(c2 + 1, c3).toInt(), msg.substring(c3 + 1).toInt(), SH110X_WHITE); screenNeedsUpdate = true; }
    }
    else if (msg.startsWith("C:")) {
      resetToStaticApp();
      msg = msg.substring(2);
      int c1 = msg.indexOf(','); int c2 = msg.indexOf(',', c1 + 1);
      if(c1 > 0 && c2 > 0) { display.drawCircle(msg.substring(0, c1).toInt(), msg.substring(c1 + 1, c2).toInt(), msg.substring(c2 + 1).toInt(), SH110X_WHITE); screenNeedsUpdate = true; }
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  Wire.begin(4, 5); 
  delay(250); 
  
  if(!display.begin(i2c_Address, true)) {
    Serial.println(F("SH1106 allocation failed"));
    for(;;);
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(10, 25);
  display.print("BOOTING AP MODE...");
  display.display();

  WiFi.softAP(ap_ssid, ap_password);
  IPAddress IP = WiFi.softAPIP();

  display.clearDisplay();
  display.setCursor(0, 0);  display.print("WiFi AP Active!");
  display.setCursor(0, 15); display.print("SSID: "); display.print(ap_ssid);
  display.setCursor(0, 40); display.print("Visit: "); display.print(IP);
  display.display();

  server.on("/", handleRoot);
  server.begin();
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
}

void loop() {
  server.handleClient();
  webSocket.loop(); 
  
  if (currentApp == APP_CLOCK) {
    if (millis() - lastClockUpdate > 1000) {
      display.clearDisplay();
      if (!timeSynced) {
        display.setCursor(15, 28); display.print("Open WebApp");
        display.setCursor(15, 38); display.print("to sync time");
      } else {
        struct tm timeinfo;
        time_t now = time(nullptr);
        localtime_r(&now, &timeinfo);
        
        display.fillRect(0, 0, 128, 16, SH110X_WHITE);
        display.setTextColor(SH110X_BLACK, SH110X_WHITE); 
        display.setTextSize(1);
        
        char dateStr[20];
        strftime(dateStr, sizeof(dateStr), "%a, %d %b", &timeinfo); 
        int dateWidth = strlen(dateStr) * 6;
        display.setCursor((128 - dateWidth) / 2, 4);
        display.print(dateStr);
        display.setTextColor(SH110X_WHITE, SH110X_BLACK); 

        display.setTextSize(3); 
        char timeStr[6];
        strftime(timeStr, sizeof(timeStr), "%H:%M", &timeinfo);
        display.setCursor(14, 26); 
        display.print(timeStr);
        
        display.setTextSize(1);
        char secStr[3];
        strftime(secStr, sizeof(secStr), "%S", &timeinfo);
        display.setCursor(104, 40); display.print(secStr);
        
        display.drawLine(14, 55, 114, 55, SH110X_WHITE);
      }
      screenNeedsUpdate = true;
      lastClockUpdate = millis();
    }
  } 
  else if (currentApp == APP_TEMP) {
    if (millis() - lastTempUpdate > 2000) {
      float t = dht.readTemperature();
      float h = dht.readHumidity();
      display.clearDisplay();
      if(isnan(t) || isnan(h)){ display.setCursor(30, 28); display.println("DHT11 Error"); } 
      else {
        display.drawRoundRect(0, 0, 128, 64, 4, SH110X_WHITE);
        display.drawLine(64, 0, 64, 64, SH110X_WHITE);
        
        display.fillRect(0, 0, 64, 14, SH110X_WHITE);
        display.setTextColor(SH110X_BLACK, SH110X_WHITE);
        display.setTextSize(1); display.setCursor(20, 3); display.print("TEMP");
        display.setTextColor(SH110X_WHITE, SH110X_BLACK); 
        display.setTextSize(2); display.setCursor(8, 25); display.print(t, 1);
        display.setTextSize(1); display.setCursor(24, 48); display.print(char(247)); display.print("C");

        display.fillRect(65, 0, 63, 14, SH110X_WHITE);
        display.setTextColor(SH110X_BLACK, SH110X_WHITE);
        display.setTextSize(1); display.setCursor(77, 3); display.print("HUMID");
        display.setTextColor(SH110X_WHITE, SH110X_BLACK); 
        display.setTextSize(2); display.setCursor(72, 25); display.print(h, 1);
        display.setTextSize(1); display.setCursor(94, 48); display.print("%");
      }
      screenNeedsUpdate = true;
      lastTempUpdate = millis();
    }
  }
  else if (currentApp == APP_EMOTION) {
    if (millis() - lastEmotionUpdate > 20) { // Fast loop for smooth animation
      display.clearDisplay();
      
      // Autonomous Random Blinking
      if (!isBlinking && (millis() - lastBlinkTime > random(2000, 6000))) {
        isBlinking = true;
        lastBlinkTime = millis();
      } else if (isBlinking && (millis() - lastBlinkTime > blinkDuration)) {
        isBlinking = false;
        lastBlinkTime = millis();
      }

      // Base Coordinates
      int eyeW = 28, eyeH = 32, radius = 8;
      int leftX = 25, rightX = 75, eyeY = 16;

      // 1. Calculate Target Positions based on Current Emotion
      float targetHappy = (currentEmotion == EMO_HAPPY) ? 14.0 : 0.0;
      float targetAngry = (currentEmotion == EMO_ANGRY) ? 18.0 : 0.0;
      float targetSad   = (currentEmotion == EMO_SAD)   ? 18.0 : 0.0;
      float targetBlink = (isBlinking) ? 17.0 : 0.0;

      // 2. Linear Interpolation (Lerp) for buttery smooth geometric morphing
      animHappy += (targetHappy - animHappy) * 0.2;
      animAngry += (targetAngry - animAngry) * 0.2;
      animSad   += (targetSad   - animSad)   * 0.2;
      animBlink += (targetBlink - animBlink) * 0.4; // Blinking snaps slightly faster

      // 3. Draw Base Wide Open Eyes
      display.fillRoundRect(leftX, eyeY, eyeW, eyeH, radius, SH110X_WHITE);
      display.fillRoundRect(rightX, eyeY, eyeW, eyeH, radius, SH110X_WHITE);

      // 4. Apply Animated Subtractive Black Masks
      
      // Happy Mask (Bottom Up Crescent)
      if (animHappy > 0.5) {
        display.fillRect(leftX-2, (eyeY + eyeH) - animHappy, eyeW+4, animHappy+2, SH110X_BLACK);
        display.fillRect(rightX-2, (eyeY + eyeH) - animHappy, eyeW+4, animHappy+2, SH110X_BLACK);
      }
      
      // Angry Mask (Top Inner Slant)
      if (animAngry > 0.5) {
        display.fillTriangle(leftX-4, eyeY-4, leftX + eyeW + 4, eyeY-4, leftX + eyeW + 4, (eyeY - 4) + animAngry, SH110X_BLACK);
        display.fillTriangle(rightX-4, eyeY-4, rightX + eyeW + 4, eyeY-4, rightX - 4, (eyeY - 4) + animAngry, SH110X_BLACK);
      }
      
      // Sad Mask (Top Outer Slant)
      if (animSad > 0.5) {
        display.fillTriangle(leftX-4, eyeY-4, leftX + eyeW + 4, eyeY-4, leftX - 4, (eyeY - 4) + animSad, SH110X_BLACK);
        display.fillTriangle(rightX-4, eyeY-4, rightX + eyeW + 4, eyeY-4, rightX + eyeW + 4, (eyeY - 4) + animSad, SH110X_BLACK);
      }
      
      // Mechanical Eyelid Blinking Masks (Top and Bottom Closing)
      if (animBlink > 0.5) {
        display.fillRect(leftX-2, eyeY-2, eyeW+4, animBlink, SH110X_BLACK); // Left Top Lid
        display.fillRect(rightX-2, eyeY-2, eyeW+4, animBlink, SH110X_BLACK); // Right Top Lid
        
        display.fillRect(leftX-2, (eyeY + eyeH) - animBlink, eyeW+4, animBlink+2, SH110X_BLACK); // Left Bottom Lid
        display.fillRect(rightX-2, (eyeY + eyeH) - animBlink, eyeW+4, animBlink+2, SH110X_BLACK); // Right Bottom Lid
      }

      screenNeedsUpdate = true;
      lastEmotionUpdate = millis();
    }
  }

  if (screenNeedsUpdate) {
    if (millis() - lastFrameTime > frameRateDelay) {
      display.display();
      lastFrameTime = millis();
      screenNeedsUpdate = false;
    }
  }
}
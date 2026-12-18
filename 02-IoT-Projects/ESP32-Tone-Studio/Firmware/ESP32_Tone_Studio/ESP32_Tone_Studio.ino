#include <WiFi.h>
#include <WebServer.h>

// --- Wi-Fi AP Credentials ---
const char* AP_SSID = "ESP32_Music_Hub";
const char* AP_PASS = "YOUR_AP_PASSWORD";

// --- Hardware Pin ---
const int BUZZER_PIN = 25;

WebServer server(80);

// --- Note Frequencies (Hz) ---
#define REST     0
#define NOTE_E4  330
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_D5  587
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_FS5 740
#define NOTE_G5  784
#define NOTE_A5  880
#define NOTE_B5  988
#define NOTE_C6  1047

// --- Melody 1: Happy Birthday ---
const int bdayNotes[] = {
  NOTE_G4, NOTE_G4, NOTE_A4, NOTE_G4, NOTE_C5, NOTE_B4,
  NOTE_G4, NOTE_G4, NOTE_A4, NOTE_G4, NOTE_D5, NOTE_C5,
  NOTE_G4, NOTE_G4, NOTE_G5, NOTE_E5, NOTE_C5, NOTE_B4, NOTE_A4,
  NOTE_F5, NOTE_F5, NOTE_E5, NOTE_C5, NOTE_D5, NOTE_C5
};
const int bdayDurations[] = {
  250, 250, 500, 500, 500, 900,
  250, 250, 500, 500, 500, 900,
  250, 250, 500, 500, 500, 500, 800,
  250, 250, 500, 500, 500, 950
};
const int bdayLength = sizeof(bdayNotes) / sizeof(bdayNotes[0]);

// --- Melody 2: Saat Soor (Sa Re Ga Ma Pa Dha Ni Sa' & Back) ---
const int sargamNotes[] = {
  NOTE_C5, NOTE_D5, NOTE_E5, NOTE_F5, NOTE_G5, NOTE_A5, NOTE_B5, NOTE_C6,
  NOTE_C6, NOTE_B5, NOTE_A5, NOTE_G5, NOTE_F5, NOTE_E5, NOTE_D5, NOTE_C5
};
const int sargamDurations[] = {
  380, 380, 380, 380, 380, 380, 380, 650,
  380, 380, 380, 380, 380, 380, 380, 700
};
const int sargamLength = sizeof(sargamNotes) / sizeof(sargamNotes[0]);

// --- Melody 3: Jana Gana Mana (Opening Stanza) ---
const int anthemNotes[] = {
  NOTE_C5, NOTE_D5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_D5, NOTE_E5, NOTE_F5, REST,
  NOTE_E5, NOTE_E5, NOTE_E5, NOTE_D5, NOTE_D5, NOTE_D5, NOTE_B4, NOTE_D5, NOTE_C5, REST,
  NOTE_C5, NOTE_G5, NOTE_G5, NOTE_G5, NOTE_G5, NOTE_G5, NOTE_G5, NOTE_G5, NOTE_G5, NOTE_FS5, NOTE_A5, NOTE_G5, REST,
  NOTE_F5, NOTE_F5, NOTE_F5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_D5, NOTE_F5, NOTE_E5
};
const int anthemDurations[] = {
  320, 320, 320, 320, 320, 320, 320, 320, 320, 320, 320, 320, 600, 150,
  340, 340, 340, 340, 340, 340, 340, 340, 650, 200,
  320, 320, 320, 320, 320, 320, 320, 320, 320, 320, 320, 600, 150,
  340, 340, 340, 340, 340, 340, 340, 340, 700
};
const int anthemLength = sizeof(anthemNotes) / sizeof(anthemNotes[0]);

// --- Melody 4: Super Mario Theme (Classic Intro) ---
const int marioNotes[] = {
  NOTE_E5, NOTE_E5, REST, NOTE_E5, REST, NOTE_C5, NOTE_E5, REST,
  NOTE_G5, REST, NOTE_G4, REST,
  NOTE_C5, REST, NOTE_G4, REST, NOTE_E4, REST,
  NOTE_A4, NOTE_B4, NOTE_AS4, NOTE_A4,
  NOTE_G4, NOTE_E5, NOTE_G5, NOTE_A5, NOTE_F5, NOTE_G5,
  REST, NOTE_E5, NOTE_C5, NOTE_D5, NOTE_B4
};
const int marioDurations[] = {
  150, 150, 150, 150, 150, 150, 150, 150,
  300, 300, 300, 300,
  220, 220, 220, 220, 220, 220,
  200, 200, 150, 250,
  200, 200, 200, 250, 150, 200,
  150, 200, 150, 150, 350
};
const int marioLength = sizeof(marioNotes) / sizeof(marioNotes[0]);

// --- Non-Blocking Player State ---
int activeMelody = 0; // 0=Idle, 1=Bday, 2=Sargam, 3=Anthem, 4=Mario
int noteIndex = 0;
unsigned long noteStartTime = 0;
int currentStepDuration = 0;
float tempoMultiplier = 1.0; // 0.5x (slower) to 2.0x (faster)
String statusText = "IDLE";

void stopPlayback() {
  activeMelody = 0;
  noteIndex = 0;
  noTone(BUZZER_PIN);
  statusText = "IDLE";
}

void triggerNote(int freq, int duration) {
  int scaledDuration = (int)(duration / tempoMultiplier);
  if (scaledDuration < 40) scaledDuration = 40;

  if (freq == REST) {
    noTone(BUZZER_PIN);
  } else {
    int playTime = (int)(scaledDuration * 0.85);
    tone(BUZZER_PIN, freq, playTime);
  }
  noteStartTime = millis();
  currentStepDuration = scaledDuration;
}

void startMelody(int melodyId) {
  stopPlayback();
  activeMelody = melodyId;
  noteIndex = 0;

  if (melodyId == 1) {
    statusText = "HAPPY BIRTHDAY";
    triggerNote(bdayNotes[0], bdayDurations[0]);
  } else if (melodyId == 2) {
    statusText = "SAAT SOOR (SARGAM)";
    triggerNote(sargamNotes[0], sargamDurations[0]);
  } else if (melodyId == 3) {
    statusText = "JANA GANA MANA";
    triggerNote(anthemNotes[0], anthemDurations[0]);
  } else if (melodyId == 4) {
    statusText = "SUPER MARIO THEME";
    triggerNote(marioNotes[0], marioDurations[0]);
  }
}

void updatePlayer() {
  if (activeMelody == 0) return;

  if (millis() - noteStartTime >= (unsigned long)currentStepDuration) {
    noteIndex++;
    if (activeMelody == 1) {
      if (noteIndex < bdayLength) triggerNote(bdayNotes[noteIndex], bdayDurations[noteIndex]);
      else stopPlayback();
    } else if (activeMelody == 2) {
      if (noteIndex < sargamLength) triggerNote(sargamNotes[noteIndex], sargamDurations[noteIndex]);
      else stopPlayback();
    } else if (activeMelody == 3) {
      if (noteIndex < anthemLength) triggerNote(anthemNotes[noteIndex], anthemDurations[noteIndex]);
      else stopPlayback();
    } else if (activeMelody == 4) {
      if (noteIndex < marioLength) triggerNote(marioNotes[noteIndex], marioDurations[noteIndex]);
      else stopPlayback();
    }
  }
}

// --- Web Dashboard HTML ---
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>ESP32 Music Hub</title>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; font-family: 'Segoe UI', system-ui, sans-serif; }
  body {
    background: radial-gradient(circle at top, #121829 0%, #070a12 100%);
    color: #e2e8f0;
    min-height: 100vh;
    display: flex;
    justify-content: center;
    align-items: center;
    padding: 20px;
  }
  .card {
    width: 100%;
    max-width: 420px;
    background: rgba(20, 27, 45, 0.85);
    border: 1px solid rgba(56, 189, 248, 0.25);
    border-radius: 22px;
    padding: 26px 22px;
    box-shadow: 0 0 35px rgba(14, 165, 233, 0.15);
    backdrop-filter: blur(12px);
  }
  .header { text-align: center; margin-bottom: 18px; }
  .header h1 {
    font-size: 1.45rem;
    letter-spacing: 1px;
    color: #38bdf8;
    text-transform: uppercase;
  }
  .status-box {
    margin-top: 12px;
    background: #0b1120;
    border: 1px solid rgba(255,255,255,0.08);
    border-radius: 12px;
    padding: 12px 14px;
    display: flex;
    justify-content: space-between;
    align-items: center;
  }
  .status-label { font-size: 0.78rem; color: #94a3b8; letter-spacing: 1px; }
  #statusVal { font-size: 0.9rem; font-weight: 700; color: #4ade80; }
  .eq { display: flex; gap: 4px; align-items: flex-end; height: 18px; opacity: 0.25; }
  .eq.active { opacity: 1; }
  .bar { width: 4px; background: #38bdf8; border-radius: 2px; height: 6px; }
  .eq.active .bar { animation: bounce 0.6s infinite alternate; }
  .eq.active .bar:nth-child(2) { animation-delay: 0.15s; background: #a855f7; }
  .eq.active .bar:nth-child(3) { animation-delay: 0.3s; background: #4ade80; }
  .eq.active .bar:nth-child(4) { animation-delay: 0.45s; background: #f43f5e; }
  @keyframes bounce { from { height: 4px; } to { height: 18px; } }

  .tempo-box {
    background: #0b1120;
    border: 1px solid rgba(56, 189, 248, 0.2);
    border-radius: 14px;
    padding: 14px 16px;
    margin-bottom: 18px;
  }
  .tempo-header {
    display: flex;
    justify-content: space-between;
    align-items: center;
    margin-bottom: 10px;
  }
  .tempo-title { font-size: 0.8rem; color: #94a3b8; letter-spacing: 1px; text-transform: uppercase; }
  #tempoVal { font-size: 0.95rem; font-weight: 700; color: #38bdf8; }
  input[type=range] {
    width: 100%;
    accent-color: #38bdf8;
    cursor: pointer;
    height: 6px;
  }
  .tempo-ticks {
    display: flex;
    justify-content: space-between;
    font-size: 0.72rem;
    color: #64748b;
    margin-top: 6px;
  }

  .btn-group { display: flex; flex-direction: column; gap: 12px; margin-bottom: 22px; }
  .btn {
    width: 100%;
    padding: 15px;
    border: none;
    border-radius: 14px;
    font-size: 1rem;
    font-weight: 700;
    color: #fff;
    cursor: pointer;
    transition: transform 0.12s, box-shadow 0.2s;
    letter-spacing: 0.5px;
  }
  .btn:active { transform: scale(0.97); }
  .btn-bday {
    background: linear-gradient(135deg, #ec4899, #8b5cf6);
    box-shadow: 0 5px 18px rgba(236, 72, 153, 0.3);
  }
  .btn-sargam {
    background: linear-gradient(135deg, #0ea5e9, #10b981);
    box-shadow: 0 5px 18px rgba(14, 165, 233, 0.3);
  }
  .btn-anthem {
    background: linear-gradient(135deg, #f97316, #16a34a);
    box-shadow: 0 5px 18px rgba(249, 115, 22, 0.3);
  }
  .btn-mario {
    background: linear-gradient(135deg, #eab308, #dc2626);
    box-shadow: 0 5px 18px rgba(234, 179, 8, 0.3);
  }
  .btn-stop {
    background: linear-gradient(135deg, #ef4444, #991b1b);
    box-shadow: 0 5px 15px rgba(239, 68, 68, 0.25);
    padding: 12px;
  }

  .pad-title {
    font-size: 0.78rem;
    color: #94a3b8;
    text-transform: uppercase;
    letter-spacing: 1px;
    margin-bottom: 10px;
    text-align: center;
  }
  .swar-grid {
    display: grid;
    grid-template-columns: repeat(4, 1fr);
    gap: 8px;
  }
  .swar-btn {
    background: #1e293b;
    border: 1px solid rgba(56, 189, 248, 0.3);
    color: #e2e8f0;
    padding: 12px 0;
    border-radius: 10px;
    font-weight: 700;
    font-size: 0.95rem;
    cursor: pointer;
    transition: background 0.15s, transform 0.1s;
  }
  .swar-btn:active { background: #38bdf8; color: #0f172a; transform: scale(0.95); }
</style>
</head>
<body>
  <div class="card">
    <div class="header">
      <h1>ESP32 Tone Studio</h1>
      <div class="status-box">
        <div>
          <div class="status-label">STATUS</div>
          <div id="statusVal">IDLE</div>
        </div>
        <div class="eq" id="eqBars">
          <div class="bar"></div><div class="bar"></div><div class="bar"></div><div class="bar"></div>
        </div>
      </div>
    </div>

    <div class="tempo-box">
      <div class="tempo-header">
        <span class="tempo-title">Tempo Speed</span>
        <span id="tempoVal">1.0x</span>
      </div>
      <input type="range" id="tempoSlider" min="0.5" max="2.0" step="0.1" value="1.0" oninput="onTempoChange(this.value)">
      <div class="tempo-ticks">
        <span>0.5x Slow</span>
        <span>1.0x Normal</span>
        <span>2.0x Fast</span>
      </div>
    </div>

    <div class="btn-group">
      <button class="btn btn-bday" onclick="sendCmd('/play?song=bday')">Happy Birthday Tune</button>
      <button class="btn btn-sargam" onclick="sendCmd('/play?song=sargam')">Sa Re Ga Ma (Saat Soor)</button>
      <button class="btn btn-anthem" onclick="sendCmd('/play?song=anthem')">Jana Gana Mana</button>
      <button class="btn btn-mario" onclick="sendCmd('/play?song=mario')">Super Mario Theme</button>
      <button class="btn btn-stop" onclick="sendCmd('/stop')">STOP</button>
    </div>

    <div class="pad-title">Manual Swar Pad</div>
    <div class="swar-grid">
      <button class="swar-btn" onclick="playNote(523, 'SA')">Sa</button>
      <button class="swar-btn" onclick="playNote(587, 'RE')">Re</button>
      <button class="swar-btn" onclick="playNote(659, 'GA')">Ga</button>
      <button class="swar-btn" onclick="playNote(698, 'MA')">Ma</button>
      <button class="swar-btn" onclick="playNote(784, 'PA')">Pa</button>
      <button class="swar-btn" onclick="playNote(880, 'DHA')">Dha</button>
      <button class="swar-btn" onclick="playNote(988, 'NI')">Ni</button>
      <button class="swar-btn" onclick="playNote(1047, 'SA\'')">Sa'</button>
    </div>
  </div>

<script>
  let tempoTimer = null;

  function updateUI(status) {
    document.getElementById('statusVal').innerText = status;
    const eq = document.getElementById('eqBars');
    if (status === 'IDLE') eq.classList.remove('active');
    else eq.classList.add('active');
  }

  function onTempoChange(val) {
    document.getElementById('tempoVal').innerText = parseFloat(val).toFixed(1) + 'x';
    clearTimeout(tempoTimer);
    tempoTimer = setTimeout(() => {
      fetch('/tempo?val=' + val).catch(() => {});
    }, 80);
  }

  function sendCmd(url) {
    fetch(url).then(r => r.text()).then(updateUI).catch(() => {});
  }

  function playNote(freq, name) {
    updateUI('NOTE: ' + name);
    fetch('/note?f=' + freq).catch(() => {});
  }

  setInterval(() => {
    fetch('/status').then(r => r.text()).then(updateUI).catch(() => {});
  }, 1000);
</script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);

  Serial.println();
  Serial.print("AP Started! Connect to: ");
  Serial.println(AP_SSID);
  Serial.print("Dashboard IP: http://");
  Serial.println(WiFi.softAPIP());

  server.on("/", []() {
    server.send_P(200, "text/html", index_html);
  });

  server.on("/play", []() {
    if (server.hasArg("song")) {
      String song = server.arg("song");
      if (song == "bday") startMelody(1);
      else if (song == "sargam") startMelody(2);
      else if (song == "anthem") startMelody(3);
      else if (song == "mario") startMelody(4);
    }
    server.send(200, "text/plain", statusText);
  });

  server.on("/tempo", []() {
    if (server.hasArg("val")) {
      float val = server.arg("val").toFloat();
      if (val >= 0.5 && val <= 2.0) {
        tempoMultiplier = val;
      }
    }
    server.send(200, "text/plain", String(tempoMultiplier, 1));
  });

  server.on("/note", []() {
    if (server.hasArg("f")) {
      stopPlayback();
      int freq = server.arg("f").toInt();
      if (freq > 50 && freq < 5000) {
        tone(BUZZER_PIN, freq, 280);
      }
    }
    server.send(200, "text/plain", "IDLE");
  });

  server.on("/stop", []() {
    stopPlayback();
    server.send(200, "text/plain", statusText);
  });

  server.on("/status", []() {
    server.send(200, "text/plain", statusText);
  });

  server.begin();
}

void loop() {
  server.handleClient();
  updatePlayer();
}

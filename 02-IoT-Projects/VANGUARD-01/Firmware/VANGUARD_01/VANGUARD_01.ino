#include "esp_camera.h"
#include <WiFi.h>
#include "esp_http_server.h"

// ====================================================================
// NETWORK CREDENTIALS
// ====================================================================
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// ====================================================================
// AI-THINKER ESP32-CAM PINOUT 
// ====================================================================
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

#define FLASH_LED_PIN      4  

// ====================================================================
// VANGUARD EXTREME HUD (Optimized for Zero Render Lag)
// ====================================================================
const char* htmlDashboard = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <title>VANGUARD // TACTICAL NODE</title>
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
  <style>
    @import url('https://fonts.googleapis.com/css2?family=Black+Ops+One&family=Rajdhani:wght@600;700&display=swap');

    :root {
      --neon-red: #ff003c;
      --neon-blue: #00f0ff;
      --dark-bg: #030507;
      --panel: #0a0e14;
    }

    body {
      margin: 0;
      padding: 0;
      min-height: 100vh;
      background-color: var(--dark-bg);
      background-image: linear-gradient(0deg, transparent 24%, rgba(255, 0, 60, 0.03) 25%, rgba(255, 0, 60, 0.03) 26%, transparent 27%, transparent 74%, rgba(255, 0, 60, 0.03) 75%, rgba(255, 0, 60, 0.03) 76%, transparent 77%, transparent);
      background-size: 50px 50px;
      font-family: 'Rajdhani', sans-serif;
      color: #fff;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      overflow: hidden;
    }

    .hud-container {
      position: relative;
      background: var(--panel);
      width: 95%;
      max-width: 600px;
      padding: 20px;
      border: 2px solid var(--neon-red);
      box-shadow: 0 0 20px rgba(255, 0, 60, 0.2), inset 0 0 30px rgba(255, 0, 60, 0.1);
      clip-path: polygon(0 0, 100% 0, 100% calc(100% - 30px), calc(100% - 30px) 100%, 0 100%);
    }

    .header {
      display: flex;
      justify-content: space-between;
      align-items: flex-end;
      border-bottom: 2px solid var(--neon-red);
      padding-bottom: 10px;
      margin-bottom: 20px;
    }

    .title {
      font-family: 'Black Ops One', cursive;
      font-size: 26px;
      color: var(--neon-red);
      margin: 0;
      letter-spacing: 2px;
      text-shadow: 2px 2px 0px rgba(255, 0, 60, 0.3);
    }

    .live-feed-badge {
      font-size: 14px;
      font-weight: 700;
      color: var(--neon-blue);
      letter-spacing: 3px;
      animation: pulse 1s ease-in-out infinite alternate;
    }

    @keyframes pulse {
      0% { opacity: 1; text-shadow: 0 0 10px var(--neon-blue); }
      100% { opacity: 0.4; text-shadow: none; }
    }

    /* Video Frame - Zero CSS Filters to maintain 60FPS client rendering */
    .video-wrapper {
      position: relative;
      width: 100%;
      background: #000;
      border: 1px solid var(--neon-blue);
      box-shadow: 0 0 15px rgba(0, 240, 255, 0.1);
      padding: 4px;
    }

    /* Hardware Accelerated Targeting Brackets */
    .video-wrapper::before, .video-wrapper::after {
      content: ''; position: absolute; width: 30px; height: 30px; border: 3px solid var(--neon-blue); z-index: 10; pointer-events: none;
    }
    .video-wrapper::before { top: 10px; left: 10px; border-right: none; border-bottom: none; }
    .video-wrapper::after { bottom: 10px; right: 10px; border-left: none; border-top: none; }

    img#video-stream {
      width: 100%;
      height: auto;
      display: block;
      /* Removed all filters for maximum mobile performance */
    }

    .action-btn {
      width: 100%;
      margin-top: 20px;
      background: rgba(255, 0, 60, 0.1);
      border: 2px solid var(--neon-red);
      color: #fff;
      font-family: 'Black Ops One', cursive;
      font-size: 20px;
      letter-spacing: 4px;
      padding: 15px;
      cursor: pointer;
      text-transform: uppercase;
      transition: all 0.1s;
      position: relative;
    }

    .action-btn:hover {
      background: var(--neon-red);
      color: #000;
      box-shadow: 0 0 20px var(--neon-red);
    }

    .action-btn:active {
      transform: scale(0.96);
    }

    .telemetry {
      display: flex;
      justify-content: space-between;
      margin-top: 15px;
      font-size: 12px;
      color: rgba(255,255,255,0.5);
      letter-spacing: 1px;
    }

  </style>
</head>
<body>

  <div class="hud-container">
    <div class="header">
      <h1 class="title">VANGUARD-01</h1>
      <div class="live-feed-badge">REC // LINK ACTIVE</div>
    </div>

    <div class="video-wrapper">
      <img src="/stream" id="video-stream" crossorigin="anonymous">
    </div>

    <button class="action-btn" onclick="triggerCapture()">CAPTURE TARGET</button>

    <div class="telemetry">
      <span>SYS: ONLINE</span>
      <span>FPS: OPTIMIZED</span>
      <span id="clock">00:00:00</span>
    </div>
  </div>

  <script>
    setInterval(() => {
      document.getElementById('clock').innerText = new Date().toTimeString().split(' ')[0];
    }, 1000);

    function triggerCapture() {
      const img = document.getElementById('video-stream');
      const btn = document.querySelector('.action-btn');
      
      btn.innerText = "PROCESSING...";
      
      setTimeout(() => {
        const canvas = document.createElement('canvas');
        canvas.width = img.naturalWidth || 320;
        canvas.height = img.naturalHeight || 240;
        const ctx = canvas.getContext('2d');
        ctx.drawImage(img, 0, 0);
        
        const link = document.createElement('a');
        link.download = 'VANGUARD_TARGET_' + Date.now() + '.jpg';
        link.href = canvas.toDataURL('image/jpeg', 1.0);
        link.click();

        btn.innerText = "CAPTURE TARGET";
      }, 100);
    }
  </script>
</body>
</html>
)rawliteral";

httpd_handle_t camera_httpd = NULL;

static esp_err_t index_handler(httpd_req_t *req) {
  httpd_resp_set_type(req, "text/html");
  return httpd_resp_send(req, htmlDashboard, strlen(htmlDashboard));
}

static esp_err_t stream_handler(httpd_req_t *req) {
  camera_fb_t * fb = NULL;
  esp_err_t res = ESP_OK;
  size_t _jpg_buf_len = 0;
  uint8_t * _jpg_buf = NULL;
  char * part_buf[64];

  #define PART_BOUNDARY "123456789000000000000987654321"
  static const char* _STREAM_CONTENT_TYPE = "multipart/x-mixed-replace;boundary=" PART_BOUNDARY;
  static const char* _STREAM_BOUNDARY = "\r\n--" PART_BOUNDARY "\r\n";
  static const char* _STREAM_PART = "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";

  res = httpd_resp_set_type(req, _STREAM_CONTENT_TYPE);
  if (res != ESP_OK) return res;

  while (true) {
    fb = esp_camera_fb_get();
    if (!fb) {
      res = ESP_FAIL;
    } else {
      _jpg_buf_len = fb->len;
      _jpg_buf = fb->buf;
    }
    
    if (res == ESP_OK) {
      size_t hlen = snprintf((char *)part_buf, 64, _STREAM_PART, _jpg_buf_len);
      res = httpd_resp_send_chunk(req, (const char *)part_buf, hlen);
    }
    if (res == ESP_OK) {
      res = httpd_resp_send_chunk(req, (const char *)_jpg_buf, _jpg_buf_len);
    }
    if (res == ESP_OK) {
      res = httpd_resp_send_chunk(req, _STREAM_BOUNDARY, strlen(_STREAM_BOUNDARY));
    }
    
    if (fb) {
      esp_camera_fb_return(fb);
      fb = NULL;
      _jpg_buf = NULL;
    } else if (_jpg_buf) {
      free(_jpg_buf);
      _jpg_buf = NULL;
    }
    if (res != ESP_OK) break;
  }
  return res;
}

void startCameraServer() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.server_port = 80;
  config.max_open_sockets = 7; 
  config.lru_purge_enable = true; 

  httpd_uri_t index_uri = { .uri = "/", .method = HTTP_GET, .handler = index_handler, .user_ctx = NULL };
  httpd_uri_t stream_uri = { .uri = "/stream", .method = HTTP_GET, .handler = stream_handler, .user_ctx = NULL };
  
  if (httpd_start(&camera_httpd, &config) == ESP_OK) {
    httpd_register_uri_handler(camera_httpd, &index_uri);
    httpd_register_uri_handler(camera_httpd, &stream_uri);
  }
}

void setup() {
  Serial.begin(115200);
  
  pinMode(FLASH_LED_PIN, OUTPUT);
  digitalWrite(FLASH_LED_PIN, LOW);

  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  
  // HARDWARE FIX: Dropped clock speed to 10MHz to prevent sensor data bottleneck
  config.xclk_freq_hz = 10000000; 
  config.pixel_format = PIXFORMAT_JPEG;
  
  if(psramFound()){
    config.frame_size = FRAMESIZE_QVGA;     
    config.jpeg_quality = 12;               
    config.fb_count = 2;                    
    config.grab_mode = CAMERA_GRAB_LATEST;  
  } else {
    config.frame_size = FRAMESIZE_QQVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }

  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x\n", err);
    return;
  }
  
  sensor_t * s = esp_camera_sensor_get();
  s->set_vflip(s, 0);   
  s->set_hmirror(s, 0); 
  s->set_brightness(s, 1);
  s->set_contrast(s, 1);
  s->set_saturation(s, 2); 

  WiFi.setTxPower(WIFI_POWER_19_5dBm);
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  
  startCameraServer();
  Serial.print("Stream Ready: http://");
  Serial.println(WiFi.localIP());
}

void loop() {
  delay(10000);
}
#include "esp_camera.h"
#include <WiFi.h>
#include "esp_http_server.h"

// ====================================================================
// NETWORK CREDENTIALS
// ====================================================================
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// ====================================================================
// ESP32-S3 WROOM CAMERA PINOUT
// ====================================================================
#define PWDN_GPIO_NUM  -1
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM  15
#define SIOD_GPIO_NUM  4
#define SIOC_GPIO_NUM  5
#define Y9_GPIO_NUM    16
#define Y8_GPIO_NUM    17
#define Y7_GPIO_NUM    18
#define Y6_GPIO_NUM    12
#define Y5_GPIO_NUM    10
#define Y4_GPIO_NUM    8
#define Y3_GPIO_NUM    9
#define Y2_GPIO_NUM    11
#define VSYNC_GPIO_NUM 6
#define HREF_GPIO_NUM  7
#define PCLK_GPIO_NUM  13

// ====================================================================
// Sleek Glassmorphism Dashboard UI
// ====================================================================
const char* htmlDashboard = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <title>Live Surveillance Node</title>
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
  <style>
    :root { 
      --bg: #050914; 
      --cyan: #00f3ff; 
      --glass: rgba(10, 20, 40, 0.4); 
      --glass-border: rgba(0, 243, 255, 0.25); 
    }
    body { 
      background-color: var(--bg); 
      background-image: radial-gradient(circle at 50% 0%, rgba(0, 243, 255, 0.1), transparent 50%); 
      color: #fff; 
      font-family: 'Courier New', Courier, monospace; 
      margin: 0; 
      display: flex; 
      flex-direction: column; 
      align-items: center; 
      min-height: 100vh; 
      padding: 20px; 
      box-sizing: border-box; 
    }
    .header { text-align: center; margin-bottom: 20px; width: 100%; }
    h1 { font-size: 22px; font-weight: bold; letter-spacing: 4px; margin: 0 0 5px 0; text-transform: uppercase; text-shadow: 0 0 10px var(--cyan); }
    .status-badge { font-size: 10px; letter-spacing: 2px; color: #00e676; text-transform: uppercase; animation: blink 2s infinite; }
    @keyframes blink { 0%, 100% { opacity: 1; } 50% { opacity: 0.5; } }
    .camera-housing { 
      position: relative; 
      background: var(--glass); 
      backdrop-filter: blur(15px); 
      -webkit-backdrop-filter: blur(15px); 
      border: 1px solid var(--glass-border); 
      border-radius: 12px; 
      padding: 10px; 
      box-shadow: 0 25px 50px rgba(0,0,0,0.8), inset 0 0 20px rgba(0, 243, 255, 0.05); 
      width: 100%; 
      max-width: 640px; 
      display: flex; 
      justify-content: center; 
      align-items: center; 
      min-height: 300px; 
    }
    .camera-housing::before { 
      content: ''; position: absolute; top: -1px; left: -1px; right: -1px; bottom: -1px; 
      background: linear-gradient(45deg, var(--cyan), transparent); 
      z-index: -1; border-radius: 14px; opacity: 0.3; filter: blur(5px); 
    }
    .crosshair { position: absolute; top: 50%; left: 50%; transform: translate(-50%, -50%); width: 40px; height: 40px; pointer-events: none; }
    .crosshair::before, .crosshair::after { content: ''; position: absolute; background: rgba(0, 243, 255, 0.5); }
    .crosshair::before { top: 50%; left: 0; width: 100%; height: 1px; }
    .crosshair::after { left: 50%; top: 0; height: 100%; width: 1px; }
    img { width: 100%; height: auto; border-radius: 8px; display: block; }
  </style>
</head>
<body>
  <div class="header">
    <h1>Optic Feed_01</h1>
    <div class="status-badge">● LIVE TRANSMISSION</div>
  </div>
  <div class="camera-housing">
    <div class="crosshair"></div>
    <img src="/stream" id="video-stream" crossorigin="anonymous">
  </div>
</body>
</html>
)rawliteral";

httpd_handle_t camera_httpd = NULL;

// ====================================================================
// HTTP Handlers (Asynchronous Streaming)
// ====================================================================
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
      Serial.println("Camera capture failed");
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

  httpd_uri_t index_uri = {
    .uri       = "/",
    .method    = HTTP_GET,
    .handler   = index_handler,
    .user_ctx  = NULL
  };

  httpd_uri_t stream_uri = {
    .uri       = "/stream",
    .method    = HTTP_GET,
    .handler   = stream_handler,
    .user_ctx  = NULL
  };
  
  if (httpd_start(&camera_httpd, &config) == ESP_OK) {
    httpd_register_uri_handler(camera_httpd, &index_uri);
    httpd_register_uri_handler(camera_httpd, &stream_uri);
  }
}

// ====================================================================
// SETUP & INITIALIZATION
// ====================================================================
void setup() {
  Serial.begin(115200);
  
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
  
  // OPTIMIZATION 1: Lower XCLK frequency for maximum synchronization stability
  config.xclk_freq_hz = 10000000; 
  config.pixel_format = PIXFORMAT_JPEG;
  
  // OPTIMIZATION 2: The "Grab Latest" Speed Fix
  if(psramFound()){
    config.frame_size = FRAMESIZE_QVGA;     // 320x240: Ideal for fast network streaming
    config.jpeg_quality = 12;               // High compression for low latency
    config.fb_count = 2;                    
    config.grab_mode = CAMERA_GRAB_LATEST;  // Automatically discards old frames to prevent lag buffering
  } else {
    config.frame_size = FRAMESIZE_QQVGA;
    config.jpeg_quality = 20;
    config.fb_count = 1;
  }

  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x\n", err);
    return;
  }
  
  // OV3660 Hardware Tuning & Color Correction
  sensor_t * s = esp_camera_sensor_get();
  if (s->id.PID == OV3660_PID) {
    s->set_vflip(s, 1);       
    s->set_brightness(s, 2);  
    s->set_saturation(s, -2); 
  }

  // OPTIMIZATION 3: Max out Wi-Fi transmit power
  WiFi.setTxPower(WIFI_POWER_19_5dBm);
  
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  
  startCameraServer();
  Serial.print("Camera Stream Ready! Open: http://");
  Serial.println(WiFi.localIP());
}

void loop() {
  // esp_http_server handles the client looping in the background automatically
  delay(10000);
}
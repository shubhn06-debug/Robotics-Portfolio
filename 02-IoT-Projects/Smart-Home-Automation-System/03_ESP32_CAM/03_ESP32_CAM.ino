#include "esp_camera.h"
#include <WiFi.h>
#include "esp_http_server.h"

// Must match the ESP8266 access-point configuration.
const char* WIFI_SSID = "Blueprint_Hub";
const char* WIFI_PASSWORD = "REPLACE_WITH_YOUR_OWN_PASSWORD";

IPAddress CAMERA_IP(192, 168, 50, 3);
IPAddress GATEWAY_IP(192, 168, 50, 1);
IPAddress SUBNET_MASK(255, 255, 255, 0);

// AI-Thinker ESP32-CAM pin map. Do not reuse these pins for other modules.
#define PWDN_GPIO_NUM 32
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM 0
#define SIOD_GPIO_NUM 26
#define SIOC_GPIO_NUM 27
#define Y9_GPIO_NUM 35
#define Y8_GPIO_NUM 34
#define Y7_GPIO_NUM 39
#define Y6_GPIO_NUM 36
#define Y5_GPIO_NUM 21
#define Y4_GPIO_NUM 19
#define Y3_GPIO_NUM 18
#define Y2_GPIO_NUM 5
#define VSYNC_GPIO_NUM 25
#define HREF_GPIO_NUM 23
#define PCLK_GPIO_NUM 22
#define FLASH_LED_PIN 4

httpd_handle_t cameraServer = nullptr;

static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Smart Home · Entrance Camera</title>
<style>
:root{--paper:#f5f4f0;--ink:#191a18;--line:#cfceca;--green:#087e67;--soft:#eaf6ee}
*{box-sizing:border-box}body{margin:0;background:var(--paper);color:var(--ink);font-family:Arial,Helvetica,sans-serif}
header{background:#191a18;color:#fafaf5;padding:17px max(22px,calc((100vw - 1040px)/2));border-bottom:1px solid #343733}
.brand{font:19px Georgia,'Times New Roman',serif;letter-spacing:2px}.brand span{color:#9ce3c2}.sub{color:#b5b8b0;font-size:10px;margin-top:4px}
main{max-width:1040px;margin:34px auto;padding:0 20px}.eyebrow{display:inline-block;border:1px solid #a8d8c4;padding:5px 7px;background:var(--soft);color:#08765c;font:9px 'Courier New',monospace;letter-spacing:1.5px}
h1{font:500 clamp(30px,5vw,50px)/1 Georgia,'Times New Roman',serif;font-variant:small-caps;margin:14px 0 10px}p{color:#6b6f6b;font-size:12px}
.panel{margin-top:24px;background:#fff;border:1px solid var(--line);display:grid;grid-template-columns:minmax(0,1.7fr) minmax(240px,.7fr)}
.frame{position:relative;min-height:360px;background:#191a18;display:grid;place-items:center;overflow:hidden}.frame img{width:100%;height:100%;min-height:360px;object-fit:cover;display:block}
.frame:before,.frame:after{content:'';position:absolute;width:38px;height:38px;z-index:2}.frame:before{left:18px;top:18px;border-left:2px solid #9ce3c2;border-top:2px solid #9ce3c2}.frame:after{right:18px;bottom:18px;border-right:2px solid #9ce3c2;border-bottom:2px solid #9ce3c2}
.live{position:absolute;left:18px;bottom:18px;background:var(--paper);color:#315b48;padding:6px 8px;font:9px 'Courier New',monospace;letter-spacing:1px;z-index:3}.copy{padding:28px;display:flex;flex-direction:column;justify-content:space-between}.copy h2{font:500 27px Georgia,serif;font-variant:small-caps;margin:8px 0 12px}.meta{border-top:1px solid #d7d8d2;padding-top:15px;font:10px/1.8 'Courier New',monospace;color:#657169}
button{width:100%;margin-top:18px;background:#191a18;color:#fff;border:1px solid #191a18;padding:11px;font:12px Arial,sans-serif;cursor:pointer}button:hover{background:#374139}.feedback{min-height:18px}
@media(max-width:650px){.panel{grid-template-columns:1fr}.frame,.frame img{min-height:230px}.copy{padding:20px}}
</style></head><body><header><div class="brand">⌂ &nbsp;SMART HOME <span>AUTOMATION SYSTEM</span></div><div class="sub">ENTRANCE CAMERA · AI-THINKER ESP32-CAM</div></header>
<main><span class="eyebrow">LIVE SECURITY / CAMERA 01</span><h1>A clear view at the door.</h1><p>Direct camera view from the smart-home network.</p>
<section class="panel"><div class="frame"><img id="stream" src="/stream" crossorigin="anonymous" alt="Live entrance camera"><span class="live">LIVE · 192.168.50.3</span></div><div class="copy"><div><span class="eyebrow">Entrance camera</span><h2>Front-door overview</h2><p>The camera stream is available to the integrated dashboard through the ESP8266 home network.</p></div><div><div class="meta">NODE · ESP32-CAM<br>STREAM · /stream<br>STATUS · /status</div><button id="capture">Capture frame</button><p class="feedback" id="feedback"></p></div></div></section></main>
<script>document.getElementById('capture').onclick=()=>{const i=document.getElementById('stream'),c=document.createElement('canvas');c.width=i.naturalWidth||320;c.height=i.naturalHeight||240;try{c.getContext('2d').drawImage(i,0,0,c.width,c.height);const a=document.createElement('a');a.download='entrance-camera-'+Date.now()+'.jpg';a.href=c.toDataURL('image/jpeg',.92);a.click();document.getElementById('feedback').textContent='Frame saved.'}catch(e){document.getElementById('feedback').textContent='Capture unavailable. Reload the stream and try again.'}}</script></body></html>
)rawliteral";

static void addCors(httpd_req_t* req) {
  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
}

static esp_err_t indexHandler(httpd_req_t* req) {
  addCors(req);
  httpd_resp_set_type(req, "text/html");
  return httpd_resp_send(req, INDEX_HTML, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t statusHandler(httpd_req_t* req) {
  addCors(req);
  httpd_resp_set_type(req, "application/json");
  char json[160];
  snprintf(json, sizeof(json),
           "{\"camera\":true,\"ip\":\"%s\",\"rssi\":%d,\"uptimeMs\":%lu}",
           WiFi.localIP().toString().c_str(), WiFi.RSSI(), millis());
  return httpd_resp_send(req, json, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t streamHandler(httpd_req_t* req) {
  static const char* CONTENT_TYPE = "multipart/x-mixed-replace;boundary=frame";
  static const char* BOUNDARY = "\r\n--frame\r\n";
  static const char* PART = "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";
  addCors(req);
  esp_err_t result = httpd_resp_set_type(req, CONTENT_TYPE);
  if (result != ESP_OK) return result;

  while (true) {
    camera_fb_t* frame = esp_camera_fb_get();
    if (!frame) return ESP_FAIL;
    char header[64];
    size_t headerLength = snprintf(header, sizeof(header), PART, frame->len);
    result = httpd_resp_send_chunk(req, header, headerLength);
    if (result == ESP_OK) result = httpd_resp_send_chunk(req, reinterpret_cast<const char*>(frame->buf), frame->len);
    if (result == ESP_OK) result = httpd_resp_send_chunk(req, BOUNDARY, strlen(BOUNDARY));
    esp_camera_fb_return(frame);
    if (result != ESP_OK) break;
  }
  return result;
}

void startCameraServer() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.server_port = 80;
  config.max_open_sockets = 7;
  config.lru_purge_enable = true;
  if (httpd_start(&cameraServer, &config) != ESP_OK) return;

  httpd_uri_t indexUri = {};
  indexUri.uri = "/"; indexUri.method = HTTP_GET; indexUri.handler = indexHandler;
  httpd_register_uri_handler(cameraServer, &indexUri);
  httpd_uri_t streamUri = {};
  streamUri.uri = "/stream"; streamUri.method = HTTP_GET; streamUri.handler = streamHandler;
  httpd_register_uri_handler(cameraServer, &streamUri);
  httpd_uri_t statusUri = {};
  statusUri.uri = "/status"; statusUri.method = HTTP_GET; statusUri.handler = statusHandler;
  httpd_register_uri_handler(cameraServer, &statusUri);
}

void setup() {
  Serial.begin(115200);
  pinMode(FLASH_LED_PIN, OUTPUT);
  digitalWrite(FLASH_LED_PIN, LOW);

  camera_config_t config = {};
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM; config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM; config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM; config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM; config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM; config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM; config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM; config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM; config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 10000000;
  config.pixel_format = PIXFORMAT_JPEG;
  if (psramFound()) {
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 12;
    config.fb_count = 2;
    config.grab_mode = CAMERA_GRAB_LATEST;
  } else {
    config.frame_size = FRAMESIZE_QQVGA;
    config.jpeg_quality = 14;
    config.fb_count = 1;
  }

  esp_err_t error = esp_camera_init(&config);
  if (error != ESP_OK) {
    Serial.printf("Camera init failed: 0x%x\n", error);
    delay(3000);
    ESP.restart();
  }

  sensor_t* sensor = esp_camera_sensor_get();
  sensor->set_vflip(sensor, 0);
  sensor->set_hmirror(sensor, 0);
  sensor->set_brightness(sensor, 1);
  sensor->set_contrast(sensor, 1);
  sensor->set_saturation(sensor, 1);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.setTxPower(WIFI_POWER_19_5dBm);
  if (!WiFi.config(CAMERA_IP, GATEWAY_IP, SUBNET_MASK)) Serial.println("Static IP configuration failed");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Blueprint_Hub");
  unsigned long started = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - started < 30000) {
    delay(500);
    Serial.print('.');
  }
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nWiFi connection timed out; restarting");
    delay(2000);
    ESP.restart();
  }

  startCameraServer();
  Serial.printf("\nCamera ready: http://%s/\n", WiFi.localIP().toString().c_str());
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) ESP.restart();
  delay(5000);
}

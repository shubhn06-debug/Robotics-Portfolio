'use strict';
const fs = require('node:fs');
const path = require('node:path');
const vm = require('node:vm');
const assert = require('node:assert/strict');

const root = process.argv[2];
assert(root, 'package root required');
const at = relative => path.join(root, relative);
const required = [
  'README_FIRST.md',
  'WIRING_AND_PINS.md',
  'LIBRARIES_AND_BOARD_SETTINGS.md',
  'dashboard/index.html',
  '01_ESP8266_Gateway/01_ESP8266_Gateway.ino',
  '01_ESP8266_Gateway/dashboard.h',
  '02_ESP32_Sensors/02_ESP32_Sensors.ino',
  '02_ESP32_Sensors/PinConfig.h',
  '03_ESP32_CAM/03_ESP32_CAM.ino',
  'tools/embed_dashboard.cjs',
  'tools/verify_package.cjs',
  'preview/preview-server.cjs'
];
for (const relative of required) assert(fs.existsSync(at(relative)), `missing ${relative}`);

const read = relative => fs.readFileSync(at(relative), 'utf8');
const mustInclude = (relative, literal) => assert(read(relative).includes(literal), `${relative} missing ${literal}`);
const mustExclude = (relative, pattern) => assert(!pattern.test(read(relative)), `${relative} contains forbidden ${pattern}`);

const dashboard = read('dashboard/index.html');
const dashboardScript = dashboard.match(/<script>([\s\S]*?)<\/script>/)?.[1];
assert(dashboardScript, 'dashboard script missing');
new vm.Script(dashboardScript);
assert(dashboard.includes("requested === \"demo\" ? \"demo\" : \"hardware\""), 'dashboard is not hardware-default');
for (const literal of ['/sensors', '/esp32/status', 'http://192.168.50.3', '/stream']) assert(dashboard.includes(literal), `dashboard missing ${literal}`);
for (const forbidden of [/sim-panel/, /scene-demo-tools/, /fonts\.googleapis/, /https:\/\/cdn\./]) assert(!forbidden.test(dashboard), `dashboard contains forbidden ${forbidden}`);
const ids = [...dashboard.matchAll(/\bid="([^"]+)"/g)].map(match => match[1]);
assert.equal(new Set(ids).size, ids.length, 'duplicate dashboard IDs');
for (const [, id] of dashboardScript.matchAll(/\$\("([^"]+)"\)/g)) assert(ids.includes(id), `dashboard references missing #${id}`);

const header = read('01_ESP8266_Gateway/dashboard.h');
assert(header.includes('const char DASHBOARD_HTML[] PROGMEM'), 'embedded dashboard symbol missing');
assert(header.includes('SMART HOME AUTOMATION SYSTEM'), 'embedded dashboard truncated');

const gateway = read('01_ESP8266_Gateway/01_ESP8266_Gateway.ino');
for (const literal of ['Blueprint_Hub', 'REPLACE_WITH_YOUR_OWN_PASSWORD', '192, 168, 50, 1', 'server.on("/"', 'server.on("/sensors"', 'server.on("/api"', 'server.on("/esp32/status"', 'server.on("/health"', '503', 'ESP32_STATUS_URL']) assert(gateway.includes(literal), `gateway missing ${literal}`);
for (const pin of ['FAN_PWM = 5', 'KITCHEN_PWM = 4', 'BED_PWM = 0', 'HALL_PWM = 2', 'FLAME_KITCHEN = 14', 'FLAME_HALL = 12', 'FLAME_BED = 13']) assert(gateway.includes(pin), `gateway pin changed: ${pin}`);

const sensor = read('02_ESP32_Sensors/02_ESP32_Sensors.ino');
const pins = read('02_ESP32_Sensors/PinConfig.h');
for (const literal of ['Blueprint_Hub', 'REPLACE_WITH_YOUR_OWN_PASSWORD', '192, 168, 50, 2', '#define USE_DHT11', '// #define USE_DHT22', 'defined(USE_DHT11) == defined(USE_DHT22)', 'SECURITY_DETECT_CM = 50', 'SECURITY_ALERT_CM = 5', 'server.on("/status"', 'server.on("/health"', 'null']) assert((sensor + pins).includes(literal), `sensor package missing ${literal}`);
for (const pin of ['RAIN_ANALOG = 34', 'EARTHQUAKE_DIGITAL = 27', 'DHT_DATA = 26', 'RACK_SERVO = 25', 'MPU6050_SDA = 21', 'MPU6050_SCL = 22', '{"front", 4, 13}', '{"back", 18, 14}', '{"left", 19, 16}', '{"right", 23, 17}', 'SECURITY_BUZZER = 33', 'STATUS_LED = 32']) assert(pins.includes(pin), `sensor pin changed: ${pin}`);

const camera = read('03_ESP32_CAM/03_ESP32_CAM.ino');
for (const literal of ['Blueprint_Hub', 'REPLACE_WITH_YOUR_OWN_PASSWORD', '192, 168, 50, 3', '"/stream"', '"/status"', 'Access-Control-Allow-Origin', 'char header[64]', 'ESP.restart()']) assert(camera.includes(literal), `camera missing ${literal}`);
mustExclude('03_ESP32_CAM/03_ESP32_CAM.ino', /fonts\.googleapis|https:\/\/cdn\./);
const cameraPage = camera.match(/R"rawliteral\(([\s\S]*?)\)rawliteral"/)?.[1];
assert(cameraPage, 'camera page missing');
const cameraScript = cameraPage.match(/<script>([\s\S]*?)<\/script>/)?.[1];
assert(cameraScript, 'camera page script missing');
new vm.Script(cameraScript);

const docs = read('README_FIRST.md') + read('WIRING_AND_PINS.md') + read('LIBRARIES_AND_BOARD_SETTINGS.md');
for (const literal of ['NodeMCU 1.0', 'ESP32 Dev Module', 'AI Thinker ESP32-CAM', 'DHT sensor library', 'Adafruit Unified Sensor', 'Adafruit MPU6050', 'ESP32Servo', 'GPIO0', 'voltage divider', 'common ground', 'separate regulated 5V', 'http://192.168.50.1/', 'USE_DHT11', 'USE_DHT22']) assert(docs.includes(literal), `documentation missing ${literal}`);

console.log('PASS: complete three-board package, dashboard, contracts, pins, documentation and offline assets verified.');

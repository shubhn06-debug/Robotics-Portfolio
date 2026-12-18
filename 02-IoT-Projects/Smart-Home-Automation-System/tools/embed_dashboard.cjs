'use strict';
const fs = require('node:fs');
const path = require('node:path');

const root = path.resolve(process.argv[2] || path.join(__dirname, '..'));
const source = path.join(root, 'dashboard', 'index.html');
const target = path.join(root, '01_ESP8266_Gateway', 'dashboard.h');
const delimiter = 'DASHBOARD_7F3A';
const html = fs.readFileSync(source, 'utf8');
if (html.includes(`)${delimiter}"`)) throw new Error('Raw-literal delimiter collision');
const header = `#pragma once\n#include <Arduino.h>\n\nconst char DASHBOARD_HTML[] PROGMEM = R"${delimiter}(\n${html}\n)${delimiter}";\n`;
fs.mkdirSync(path.dirname(target), {recursive:true});
fs.writeFileSync(target, header, 'utf8');
console.log(`Embedded ${Buffer.byteLength(html)} dashboard bytes into ${target}`);

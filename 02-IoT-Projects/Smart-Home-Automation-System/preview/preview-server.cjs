'use strict';
const http = require('node:http');
const fs = require('node:fs');
const path = require('node:path');
const host = '127.0.0.1';
const port = Number(process.env.SMART_HOME_PREVIEW_PORT || 8000);
const dashboard = path.resolve(__dirname, '..', 'dashboard', 'index.html');

const server = http.createServer((request, response) => {
  if (request.url.split('?')[0] !== '/') {
    response.writeHead(404, {'Content-Type':'text/plain; charset=utf-8'});
    response.end('Not found');
    return;
  }
  fs.readFile(dashboard, (error, content) => {
    if (error) {
      response.writeHead(500, {'Content-Type':'text/plain; charset=utf-8'});
      response.end('Dashboard unavailable');
      return;
    }
    response.writeHead(200, {'Content-Type':'text/html; charset=utf-8','Cache-Control':'no-store'});
    response.end(content);
  });
});

server.listen(port, host, () => console.log(`Preview: http://${host}:${port}/?mode=demo`));

#include "WebServerHandler.h"
#include "esp_camera.h"

WebServer server(80);

void WebServerHandler::handleRoot() {
    String html = "<html><body><h1>ESP32-S3 Camera Stream</h1>";
    html += "<img src=\"/stream\" />";
    html += "</body></html>";
    server.send(200, "text/html", html);
};

void WebServerHandler::handleStream(){
   camera_fb_t * fb = esp_camera_fb_get();
   if (!fb) {
       server.send(500, "text/plain", "Kamera tidak tersedia");
       return;
   }
   

    server.sendHeader("Content-Type", "image/jpeg");
    server.sendHeader("Content-Disposition", "inline; filename=capture.jpg");
    server.send_P(200, "image/jpeg", (const char*)fb->buf, fb->len);
    esp_camera_fb_return(fb);
}

void WebServerHandler::initServer() {
    server.on("/", handleRoot);
    server.on("/stream", handleStream);
    server.begin();
    Serial.println("Web server berjalan pada port 80");
}   

void WebServerHandler::handleClient() {
    server.handleClient();
}


#include <Arduino.h>
#include <WiFi.h>
#include "CameraHandler.h"
#include "WebServerHandler.h"

// Ganti dengan SSID dan password WiFi kamu
const char* ssid = "Mangga ditampi";
const char* password = "Blade#12";

void setup() {
    Serial.begin(115200);
    Serial.println("Memulai ESP32-S3 Camera...");

    WiFi.begin(ssid, password);
    Serial.print("Menghubungkan ke WiFi...");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi terhubung!");
    Serial.println(WiFi.localIP());

    if (!CameraHandler::initCamera()) {
        Serial.println("Kamera tidak dapat digunakan, berhenti.");
        while (true) delay(1000);
    }

    WebServerHandler::initServer();
}

void loop() {
    WebServerHandler::handleClient();
}

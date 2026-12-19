#include <WiFi.h>
#include "esp_wifi.h"

const char* ssid = "PS5_RemotePlay_5G";
const char* password = "password123"; // Mínimo 8 caracteres

// Configuración de IP fija para la red local
IPAddress local_IP(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

void setup() {
  Serial.begin(115200);
  delay(1000);

  // 1. Iniciar en modo Access Point
  WiFi.mode(WIFI_AP);
  
  // 2. Forzar modo 5 GHz en ESP32-C5 (canal 36 es estándar y estable)
  // Nota: Requiere el core arduino-esp32 compatible con C5 / ESP-IDF 5.x
  esp_wifi_set_band_mode(WIFI_BAND_MODE_5G_ONLY);

  // 3. Configurar IP del AP
  WiFi.softAPConfig(local_IP, gateway, subnet);

  // 4. Levantar la red en canal 36 (5 GHz), máximo 4 dispositivos conectados
  bool apStarted = WiFi.softAP(ssid, password, 36, 0, 4);

  if (apStarted) {
    // 5. Desactivar el ahorro de energía Wi-Fi para reducir latencia al mínimo
    esp_wifi_set_ps(WIFI_PS_NONE);
    
    Serial.println("AP 5 GHz iniciado para Remote Play.");
    Serial.print("IP del host: ");
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println("Error al iniciar el AP.");
  }
}

void loop() {
  // No hace falta hacer nada aquí; el hardware Wi-Fi gestiona el tráfico local
  delay(10000);
}

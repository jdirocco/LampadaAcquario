// =============================================================================
//  AquaLightESP32 — Controller LED Acquario 5 Canali (Drop-in per EvoMatic_6)
// =============================================================================
//  Compatibile al 100% con i connettori e i pin della scheda EvoMatic_6.
//  Nessuna libreria esterna richiesta e nessun upload SPIFFS necessario.
//
//  Scheda consigliata in Arduino IDE: "ESP32 Dev Module"
// =============================================================================

#include "config.h"

// Istanza globale dello stato
AppState state;

#include "led_control.h"
#include "storage.h"
#include "wifi_time.h"
#include "web_server.h"

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println();
  Serial.println("========================================");
  Serial.printf("  AquaLight ESP32 v%s\n", FW_VERSION);
  Serial.println("========================================");

  initHardwarePins();
  loadSettings();
  initWiFiAndTime();
  initWebServer();

  Serial.println("[SYS] Sistema pronto.");
}

void loop() {
  handleWiFiAndTimeLoop();
  handleWebServerLoop();
  updateLampOutput();
}

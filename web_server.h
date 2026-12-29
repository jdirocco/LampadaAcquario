#ifndef AQUALIGHT_WEB_SERVER_H
#define AQUALIGHT_WEB_SERVER_H

#include <WebServer.h>
#include <Update.h>
#include "config.h"
#include "storage.h"
#include "led_control.h"
#include "wifi_time.h"
#include "web_ui.h"

static WebServer server(80);
static bool otaUpdateOk = false;

inline String jsonEscape(const String &in) {
  String out;
  out.reserve(in.length() + 4);
  for (size_t i = 0; i < in.length(); i++) {
    char c = in[i];
    if (c == '\\' || c == '"') { out += '\\'; out += c; }
    else if (c == '\n') out += "\\n";
    else if (c == '\r') out += "\\r";
    else if (c == '\t') out += "\\t";
    else if ((uint8_t)c >= 0x20) out += c;
  }
  return out;
}

inline void sendCaptiveRedirect() {
  server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
  server.send(302, "text/plain", "");
}

inline void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
}

inline void handleStatus() {
  server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
  String json = "{";
  json += "\"fw\":\"" + String(FW_VERSION) + "\",";
  json += "\"schVer\":" + String(state.scheduleVersion) + ",";
  json += "\"time\":\"" + getFormattedTime() + "\",";
  json += "\"currentMinute\":" + String(getCurrentMinuteOfDay()) + ",";
  json += "\"timeSynced\":" + String(state.timeSynced ? "true" : "false") + ",";
  json += "\"mode\":\"" + String(modeToString(state.mode)) + "\",";
  json += "\"fanMode\":\"" + String(fanModeToString(state.fanMode)) + "\",";
  json += "\"fanState\":" + String(state.fanState ? "true" : "false") + ",";
  json += "\"masterBrightness\":" + String(state.masterBrightness) + ",";
  json += "\"activePreset\":\"" + jsonEscape(String(state.activePreset)) + "\",";
  json += "\"previewMinute\":" + String(state.previewMinute, 1) + ",";

  json += "\"currentCh\":{";
  json += "\"w65\":" + String(state.currentCh.w65, 1) + ",";
  json += "\"w45\":" + String(state.currentCh.w45, 1) + ",";
  json += "\"r\":"   + String(state.currentCh.r, 1)   + ",";
  json += "\"g\":"   + String(state.currentCh.g, 1)   + ",";
  json += "\"b\":"   + String(state.currentCh.b, 1)   + "},";

  json += "\"manualCh\":{";
  json += "\"w65\":" + String(state.manualCh.w65) + ",";
  json += "\"w45\":" + String(state.manualCh.w45) + ",";
  json += "\"r\":"   + String(state.manualCh.r)   + ",";
  json += "\"g\":"   + String(state.manualCh.g)   + ",";
  json += "\"b\":"   + String(state.manualCh.b)   + "},";

  json += "\"wifiMode\":\"" + String(state.apMode ? "ap" : "sta") + "\",";
  json += "\"ssid\":\"" + jsonEscape(getActiveSsid()) + "\",";
  json += "\"ip\":\"" + getActiveIp() + "\",";
  json += "\"rssi\":" + String(state.apMode ? 0 : WiFi.RSSI());
  json += "}";

  server.send(200, "application/json", json);
}

inline void handleManual() {
  if (server.hasArg("w65")) state.manualCh.w65 = clampPct(server.arg("w65").toInt());
  if (server.hasArg("w45")) state.manualCh.w45 = clampPct(server.arg("w45").toInt());
  if (server.hasArg("r"))   state.manualCh.r   = clampPct(server.arg("r").toInt());
  if (server.hasArg("g"))   state.manualCh.g   = clampPct(server.arg("g").toInt());
  if (server.hasArg("b"))   state.manualCh.b   = clampPct(server.arg("b").toInt());

  if (server.hasArg("preset")) {
    String pr = server.arg("preset");
    strncpy(state.activePreset, pr.c_str(), sizeof(state.activePreset) - 1);
    state.activePreset[sizeof(state.activePreset) - 1] = '\0';
  }

  state.mode = MODE_MANUAL;
  if (!server.hasArg("save") || server.arg("save") != "0") {
    saveModeAndManual();
  }
  server.send(200, "application/json", "{\"ok\":true}");
}

inline void handleMode() {
  String m = server.arg("mode");
  if (m == "auto") {
    state.mode = MODE_AUTO;
    saveModeAndManual();
  } else if (m == "manual") {
    state.mode = MODE_MANUAL;
    saveModeAndManual();
  } else if (m == "maintenance") {
    state.mode = MODE_MAINTENANCE;
    saveModeAndManual();
  } else if (m == "off") {
    state.mode = MODE_OFF;
    saveModeAndManual();
  } else if (m == "preview") {
    state.mode = MODE_PREVIEW;
    state.previewStartMs = millis();
    state.previewMinute = 0.0f;
  } else {
    server.send(400, "application/json", "{\"ok\":false,\"err\":\"invalid mode\"}");
    return;
  }
  server.send(200, "application/json", "{\"ok\":true}");
}

inline void handleSettings() {
  if (server.hasArg("master")) {
    state.masterBrightness = clampMaster(server.arg("master").toInt());
  }
  if (server.hasArg("fan")) {
    String f = server.arg("fan");
    if (f == "on") state.fanMode = FAN_ON;
    else if (f == "off") state.fanMode = FAN_OFF;
    else state.fanMode = FAN_AUTO;
  }
  if (!server.hasArg("save") || server.arg("save") != "0") {
    saveModeAndManual();
  }
  server.send(200, "application/json", "{\"ok\":true}");
}

inline void handleGetSchedule() {
  server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
  String json = "[";
  for (uint8_t i = 0; i < state.scheduleCount; i++) {
    if (i > 0) json += ",";
    const SchedulePoint &p = state.schedule[i];
    json += "{";
    json += "\"min\":" + String(p.minuteOfDay) + ",";
    json += "\"w65\":" + String(p.ch.w65) + ",";
    json += "\"w45\":" + String(p.ch.w45) + ",";
    json += "\"r\":"   + String(p.ch.r)   + ",";
    json += "\"g\":"   + String(p.ch.g)   + ",";
    json += "\"b\":"   + String(p.ch.b)   + ",";
    json += "\"label\":\"" + jsonEscape(String(p.label)) + "\"";
    json += "}";
  }
  json += "]";
  server.send(200, "application/json", json);
}

inline bool parseSchedulePoint(const String &entry, SchedulePoint &out) {
  // Formato: HH:MM,w65,w45,r,g,b,label
  int idx[6];
  int start = 0;
  for (int i = 0; i < 6; i++) {
    idx[i] = entry.indexOf(',', start);
    if (idx[i] < 0) return false;
    start = idx[i] + 1;
  }

  String hhmm = entry.substring(0, idx[0]);
  int colon = hhmm.indexOf(':');
  if (colon < 0) return false;
  int h = hhmm.substring(0, colon).toInt();
  int m = hhmm.substring(colon + 1).toInt();
  if (h < 0 || h > 23 || m < 0 || m > 59) return false;

  out.minuteOfDay = (uint16_t)(h * 60 + m);
  out.ch.w65 = clampPct(entry.substring(idx[0] + 1, idx[1]).toInt());
  out.ch.w45 = clampPct(entry.substring(idx[1] + 1, idx[2]).toInt());
  out.ch.r   = clampPct(entry.substring(idx[2] + 1, idx[3]).toInt());
  out.ch.g   = clampPct(entry.substring(idx[3] + 1, idx[4]).toInt());
  out.ch.b   = clampPct(entry.substring(idx[4] + 1, idx[5]).toInt());

  String lbl = entry.substring(idx[5] + 1);
  lbl.trim();
  strncpy(out.label, lbl.c_str(), sizeof(out.label) - 1);
  out.label[sizeof(out.label) - 1] = '\0';
  return true;
}

inline void handlePostSchedule() {
  String raw = server.arg("points");
  SchedulePoint tmp[MAX_SCHEDULE_POINTS];
  uint8_t count = 0;

  int pos = 0;
  while (pos < (int)raw.length() && count < MAX_SCHEDULE_POINTS) {
    int semi = raw.indexOf(';', pos);
    String part = (semi < 0) ? raw.substring(pos) : raw.substring(pos, semi);
    part.trim();
    if (part.length() > 0 && parseSchedulePoint(part, tmp[count])) {
      count++;
    }
    if (semi < 0) break;
    pos = semi + 1;
  }

  if (count < MIN_SCHEDULE_POINTS) {
    server.send(400, "application/json", "{\"ok\":false,\"err\":\"min 2 points\"}");
    return;
  }

  state.scheduleCount = count;
  for (uint8_t i = 0; i < count; i++) state.schedule[i] = tmp[i];
  sortSchedule();
  saveSchedule();
  state.scheduleVersion++;
  server.send(200, "application/json", "{\"ok\":true,\"schVer\":" + String(state.scheduleVersion) + "}");
}

inline void handleDefaultSchedule() {
  loadDefaultSchedule();
  saveSchedule();
  state.scheduleVersion++;
  server.send(200, "application/json", "{\"ok\":true,\"schVer\":" + String(state.scheduleVersion) + "}");
}

inline void handleSetTime() {
  if (!server.hasArg("epoch")) {
    server.send(400, "application/json", "{\"ok\":false}");
    return;
  }
  time_t epoch = (time_t)strtoll(server.arg("epoch").c_str(), NULL, 10);
  if (epoch < 1704067200) {
    server.send(400, "application/json", "{\"ok\":false,\"err\":\"invalid epoch\"}");
    return;
  }
  setManualEpoch(epoch);
  server.send(200, "application/json", "{\"ok\":true}");
}

inline void handleScan() {
  int n = WiFi.scanNetworks(false, false);
  String json = "[";
  bool first = true;
  for (int i = 0; i < n; i++) {
    String s = WiFi.SSID(i);
    if (s.length() == 0) continue;
    // Evita duplicati semplici
    bool dup = false;
    for (int j = 0; j < i; j++) {
      if (WiFi.SSID(j) == s) { dup = true; break; }
    }
    if (dup) continue;
    if (!first) json += ",";
    first = false;
    json += "{";
    json += "\"ssid\":\"" + jsonEscape(s) + "\",";
    json += "\"rssi\":" + String(WiFi.RSSI(i)) + ",";
    json += "\"enc\":" + String(WiFi.encryptionType(i) != WIFI_AUTH_OPEN ? "true" : "false");
    json += "}";
  }
  json += "]";
  WiFi.scanDelete();
  server.send(200, "application/json", json);
}

inline void handleSaveWifi() {
  String ssid = server.arg("ssid");
  ssid.trim();
  String pass = server.arg("pass");
  if (ssid.length() == 0) {
    server.send(400, "application/json", "{\"ok\":false,\"err\":\"empty ssid\"}");
    return;
  }
  saveWiFiCreds(ssid, pass);
  server.send(200, "application/json", "{\"ok\":true}");
  state.rebootPending = true;
  state.rebootAtMs = millis() + 1200;
}

inline void handleReboot() {
  server.send(200, "application/json", "{\"ok\":true}");
  state.rebootPending = true;
  state.rebootAtMs = millis() + 800;
}

inline void handleFactoryReset() {
  factoryReset();
  server.send(200, "application/json", "{\"ok\":true}");
  state.rebootPending = true;
  state.rebootAtMs = millis() + 1000;
}

inline void handleOtaUpload() {
  HTTPUpload &upload = server.upload();
  if (upload.status == UPLOAD_FILE_START) {
    otaUpdateOk = false;
    state.otaInProgress = true;
    updateStatusLeds(millis());
    Serial.printf("[OTA] Inizio upload: %s\n", upload.filename.c_str());
    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
      state.otaInProgress = false;
      Update.printError(Serial);
    }
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    updateStatusLeds(millis());
    if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
      Update.printError(Serial);
    }
  } else if (upload.status == UPLOAD_FILE_END) {
    state.otaInProgress = false;
    if (Update.end(true)) {
      otaUpdateOk = true;
      Serial.printf("[OTA] Upload completato: %u byte\n", (unsigned)upload.totalSize);
    } else {
      Update.printError(Serial);
    }
  } else if (upload.status == UPLOAD_FILE_ABORTED) {
    state.otaInProgress = false;
    Update.abort();
  }
}

inline void handleOtaFinish() {
  state.otaInProgress = false;
  if (otaUpdateOk && !Update.hasError()) {
    server.send(200, "application/json", "{\"ok\":true}");
    state.rebootPending = true;
    state.rebootAtMs = millis() + 1000;
  } else {
    server.send(500, "application/json", "{\"ok\":false}");
  }
}

inline void initWebServer() {
  server.on("/", HTTP_GET, handleRoot);

  // Redirect captive portal (Android / iOS / Windows)
  server.on("/generate_204", HTTP_GET, []() {
    if (state.apMode) sendCaptiveRedirect(); else server.send(204);
  });
  server.on("/hotspot-detect.html", HTTP_GET, []() {
    if (state.apMode) sendCaptiveRedirect(); else handleRoot();
  });
  server.on("/fwlink", HTTP_GET, []() {
    if (state.apMode) sendCaptiveRedirect(); else handleRoot();
  });
  server.on("/connecttest.txt", HTTP_GET, []() {
    if (state.apMode) sendCaptiveRedirect(); else server.send(200, "text/plain", "Microsoft Connect Test");
  });

  // API
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/manual", HTTP_POST, handleManual);
  server.on("/api/mode", HTTP_POST, handleMode);
  server.on("/api/settings", HTTP_POST, handleSettings);
  server.on("/api/schedule", HTTP_GET, handleGetSchedule);
  server.on("/api/schedule", HTTP_POST, handlePostSchedule);
  server.on("/api/schedule/default", HTTP_POST, handleDefaultSchedule);
  server.on("/api/time", HTTP_POST, handleSetTime);
  server.on("/api/scan", HTTP_GET, handleScan);
  server.on("/api/wifi", HTTP_POST, handleSaveWifi);
  server.on("/api/reboot", HTTP_POST, handleReboot);
  server.on("/api/factory-reset", HTTP_POST, handleFactoryReset);

  // OTA Firmware upload
  server.on("/update", HTTP_POST, handleOtaFinish, handleOtaUpload);

  server.onNotFound([]() {
    if (state.apMode) {
      sendCaptiveRedirect();
    } else {
      server.send(404, "text/plain", "Not found");
    }
  });

  server.begin();
  Serial.println("[HTTP] Web server avviato sulla porta 80");
}

inline void handleWebServerLoop() {
  server.handleClient();
  if (state.rebootPending && millis() >= state.rebootAtMs) {
    state.rebootPending = false;
    Serial.println("[SYS] Riavvio ESP32...");
    delay(50);
    ESP.restart();
  }
}

#endif // AQUALIGHT_WEB_SERVER_H

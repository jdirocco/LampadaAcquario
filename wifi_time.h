#ifndef AQUALIGHT_WIFI_TIME_H
#define AQUALIGHT_WIFI_TIME_H

#include <WiFi.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <time.h>
#include <sys/time.h>
#include "config.h"
#include "storage.h"

static DNSServer dnsServer;
static unsigned long lastReconnectAttemptMs = 0;
static unsigned long lastTimeCheckMs = 0;
static unsigned long lastApRecoveryAttemptMs = 0;
static unsigned long apRecoveryStartMs = 0;
static bool apRecoveryTrying = false;
static String activeSsid = "";

// Stato pulsante BOOT (debounced + multi-azione)
static bool btnRawLast = false;
static bool btnStablePressed = false;
static unsigned long btnLastChangeMs = 0;
static unsigned long btnDownMs = 0;
static unsigned long lastClickReleaseMs = 0;
static uint8_t pendingClicks = 0;

inline void startSetupAP() {
  state.apMode = true;
  WiFi.disconnect(true);
  delay(100);
  // AP_STA consente anche la scansione reti WiFi senza scollegare il telefono
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID);
  delay(100);

  IPAddress apIP = WiFi.softAPIP();
  dnsServer.start(53, "*", apIP);

  Serial.print("[WiFi] Modalita AP attiva: ");
  Serial.println(AP_SSID);
  Serial.print("[WiFi] Apri nel browser: http://");
  Serial.println(apIP);
}

inline void startNtpTime() {
  configTzTime(TZ_INFO, "pool.ntp.org", "time.google.com", "time.nist.gov");
  Serial.println("[Ora] Sincronizzazione NTP avviata (Italia CET/CEST)");
}

inline void setManualEpoch(time_t epoch) {
  struct timeval tv = { .tv_sec = epoch, .tv_usec = 0 };
  settimeofday(&tv, NULL);
  setenv("TZ", TZ_INFO, 1);
  tzset();
  state.timeSynced = (epoch >= 1704067200); // >= 2024-01-01
  Serial.printf("[Ora] Ora impostata manualmente da browser (epoch=%ld)\n", (long)epoch);
}

inline String getFormattedTime() {
  struct tm timeinfo;
  if (!state.timeSynced || !getLocalTime(&timeinfo, 0)) {
    return "--:--:--";
  }
  char buf[16];
  snprintf(buf, sizeof(buf), "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
  return String(buf);
}

inline int getCurrentMinuteOfDay() {
  struct tm timeinfo;
  if (!state.timeSynced || !getLocalTime(&timeinfo, 0)) {
    return -1;
  }
  return timeinfo.tm_hour * 60 + timeinfo.tm_min;
}

inline void initWiFiAndTime() {
  String savedSsid, savedPass;
  loadWiFiCreds(savedSsid, savedPass);
  activeSsid = savedSsid;
  state.hasSavedWifi = (savedSsid.length() > 0);

  // Imposta comunque il fuso orario italiano
  setenv("TZ", TZ_INFO, 1);
  tzset();

  if (savedSsid.length() == 0) {
    Serial.println("[WiFi] Nessuna rete salvata, avvio AP di configurazione.");
    startSetupAP();
    return;
  }

  state.apMode = false;
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(MDNS_HOSTNAME);
  WiFi.begin(savedSsid.c_str(), savedPass.c_str());

  Serial.print("[WiFi] Connessione a: ");
  Serial.println(savedSsid);

  unsigned long startMs = millis();
  bool ledToggle = false;
  while (WiFi.status() != WL_CONNECTED && (millis() - startMs) < 15000) {
    delay(250);
    ledToggle = !ledToggle;
    digitalWrite(PIN_LED_FUNC, ledToggle ? HIGH : LOW);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(PIN_LED_FUNC, HIGH);
    Serial.print("[WiFi] Connesso! IP: ");
    Serial.println(WiFi.localIP());
    if (MDNS.begin(MDNS_HOSTNAME)) {
      MDNS.addService("http", "tcp", 80);
      Serial.printf("[mDNS] Disponibile su: http://%s.local\n", MDNS_HOSTNAME);
    }
    startNtpTime();
  } else {
    Serial.println("[WiFi] Connessione fallita, avvio AP di configurazione.");
    startSetupAP();
  }
}

inline void handleBootButton(unsigned long nowMs) {
  bool rawPressed = (digitalRead(PIN_WIFI_RST) == LOW);
  if (rawPressed != btnRawLast) {
    btnRawLast = rawPressed;
    btnLastChangeMs = nowMs;
  }

  if ((nowMs - btnLastChangeMs) >= BTN_DEBOUNCE_MS && rawPressed != btnStablePressed) {
    btnStablePressed = rawPressed;
    if (btnStablePressed) {
      btnDownMs = nowMs;
    } else {
      unsigned long held = nowMs - btnDownMs;
      if (held >= BTN_HOLD_WIFI_RST_MS && held < BTN_HOLD_FACTORY_MS) {
        state.btnFeedback = BTN_FB_NONE;
        Serial.println("[BOOT] Reset credenziali WiFi e riavvio...");
        digitalWrite(PIN_LED_FUNC, LOW);
        for (int i = 0; i < 4; i++) {
          digitalWrite(PIN_LED_ALARM, HIGH);
          delay(90);
          digitalWrite(PIN_LED_ALARM, LOW);
          delay(90);
        }
        clearWiFiCreds();
        ESP.restart();
      } else if (held >= BTN_HOLD_WARN_MS) {
        // Rilascio nella finestra di avviso (1.5s - 3s): azione annullata
        state.btnFeedback = BTN_FB_NONE;
      } else {
        // Pressione breve
        pendingClicks++;
        lastClickReleaseMs = nowMs;
      }
    }
  }

  // Feedback continuo mentre il pulsante e' premuto
  if (btnStablePressed) {
    unsigned long held = nowMs - btnDownMs;
    if (held >= BTN_HOLD_FACTORY_MS) {
      state.btnFeedback = BTN_FB_HOLD_FACTORY;
      Serial.println("[BOOT] Ripristino di fabbrica e riavvio...");
      for (int i = 0; i < 4; i++) {
        digitalWrite(PIN_LED_FUNC, HIGH);
        digitalWrite(PIN_LED_ALARM, HIGH);
        delay(90);
        digitalWrite(PIN_LED_FUNC, LOW);
        digitalWrite(PIN_LED_ALARM, LOW);
        delay(90);
      }
      factoryReset();
      ESP.restart();
    } else if (held >= BTN_HOLD_WIFI_RST_MS) {
      state.btnFeedback = BTN_FB_HOLD_WIFI;
    } else if (held >= BTN_HOLD_WARN_MS) {
      state.btnFeedback = BTN_FB_HOLD_WARN;
    }
    return;
  }

  // Risoluzione click singolo / doppio click
  if (pendingClicks >= 2) {
    pendingClicks = 0;
    if (state.mode == MODE_PREVIEW) {
      state.mode = MODE_AUTO;
      state.previewMinute = 0.0f;
      Serial.println("[BOOT] Doppio click: uscita da Anteprima 24h -> AUTO");
    } else {
      state.mode = MODE_PREVIEW;
      state.previewStartMs = nowMs;
      state.previewMinute = 0.0f;
      Serial.println("[BOOT] Doppio click: avvio Anteprima 24h");
    }
    triggerButtonConfirm();
  } else if (pendingClicks == 1 && (nowMs - lastClickReleaseMs) >= BTN_DOUBLE_CLICK_MS) {
    pendingClicks = 0;
    if (state.mode == MODE_AUTO) {
      state.mode = MODE_MAINTENANCE;
    } else if (state.mode == MODE_MAINTENANCE) {
      state.mode = MODE_OFF;
    } else {
      // Da OFF, MANUAL o PREVIEW torna in AUTO
      state.mode = MODE_AUTO;
    }
    saveModeAndManual();
    Serial.print("[BOOT] Click breve: modalita -> ");
    Serial.println(modeToString(state.mode));
    triggerButtonConfirm();
  }
}

inline void handleWiFiAndTimeLoop() {
  unsigned long nowMs = millis();

  if (state.apMode) {
    dnsServer.processNextRequest();

    // Auto-recupero WiFi dopo blackout se nessun dispositivo e' collegato all'AP
    if (state.hasSavedWifi && WiFi.softAPgetStationNum() == 0) {
      if (!apRecoveryTrying && (nowMs - lastApRecoveryAttemptMs) >= AP_RECOVERY_MS) {
        String savedSsid, savedPass;
        loadWiFiCreds(savedSsid, savedPass);
        if (savedSsid.length() > 0) {
          Serial.println("[WiFi] AP attivo senza client: ritento connessione al router salvato...");
          WiFi.begin(savedSsid.c_str(), savedPass.c_str());
          apRecoveryTrying = true;
          apRecoveryStartMs = nowMs;
        }
        lastApRecoveryAttemptMs = nowMs;
      } else if (apRecoveryTrying) {
        if (WiFi.status() == WL_CONNECTED) {
          dnsServer.stop();
          WiFi.softAPdisconnect(true);
          WiFi.mode(WIFI_STA);
          state.apMode = false;
          apRecoveryTrying = false;
          Serial.print("[WiFi] Router tornato online! Connesso con IP: ");
          Serial.println(WiFi.localIP());
          if (MDNS.begin(MDNS_HOSTNAME)) {
            MDNS.addService("http", "tcp", 80);
          }
          startNtpTime();
        } else if ((nowMs - apRecoveryStartMs) >= 15000UL) {
          WiFi.disconnect(false);
          apRecoveryTrying = false;
        }
      }
    }
  } else if (WiFi.status() != WL_CONNECTED) {
    if (nowMs - lastReconnectAttemptMs >= 30000) {
      lastReconnectAttemptMs = nowMs;
      Serial.println("[WiFi] Connessione persa, tentativo di riconnessione...");
      WiFi.reconnect();
    }
  }

  handleBootButton(nowMs);

  // Controllo periodico sincronizzazione ora
  if (nowMs - lastTimeCheckMs >= 1000) {
    lastTimeCheckMs = nowMs;
    struct tm timeinfo;
    if (getLocalTime(&timeinfo, 0) && (timeinfo.tm_year + 1900) >= 2024) {
      if (!state.timeSynced) {
        state.timeSynced = true;
        Serial.print("[Ora] Sincronizzata: ");
        Serial.println(getFormattedTime());
      }
    }
  }
}

inline String getActiveSsid() {
  if (state.apMode) return String(AP_SSID);
  if (WiFi.status() == WL_CONNECTED) return WiFi.SSID();
  return activeSsid;
}

inline String getActiveIp() {
  if (state.apMode) return WiFi.softAPIP().toString();
  if (WiFi.status() == WL_CONNECTED) return WiFi.localIP().toString();
  return "0.0.0.0";
}

#endif // AQUALIGHT_WIFI_TIME_H

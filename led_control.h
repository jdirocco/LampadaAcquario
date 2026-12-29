#ifndef AQUALIGHT_LED_CONTROL_H
#define AQUALIGHT_LED_CONTROL_H

#include <WiFi.h>
#include <time.h>
#include "config.h"

// Compatibility wrapper per ESP32 Arduino Core 2.x e 3.x
inline void pwmAttach(int pin, int channel) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  (void)channel;
  ledcAttach(pin, PWM_FREQ, PWM_RES);
#else
  ledcSetup(channel, PWM_FREQ, PWM_RES);
  ledcAttachPin(pin, channel);
#endif
}

inline void pwmWriteChannel(int pin, int channel, uint32_t duty) {
  if (duty > (uint32_t)PWM_MAX) duty = PWM_MAX;
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  (void)channel;
  ledcWrite(pin, duty);
#else
  (void)pin;
  ledcWrite(channel, duty);
#endif
}

inline void initHardwarePins() {
  pinMode(PIN_6500K, OUTPUT);
  pinMode(PIN_4500K, OUTPUT);
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_BLUE, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_FAN, OUTPUT);
  pinMode(PIN_LED_ALARM, OUTPUT);
  pinMode(PIN_LED_FUNC, OUTPUT);
  pinMode(PIN_WIFI_RST, INPUT_PULLUP);

  digitalWrite(PIN_FAN, LOW);
  digitalWrite(PIN_LED_ALARM, LOW);
  digitalWrite(PIN_LED_FUNC, LOW);

  pwmAttach(PIN_6500K, LEDC_CH_6500K);
  pwmAttach(PIN_4500K, LEDC_CH_4500K);
  pwmAttach(PIN_RED,   LEDC_CH_RED);
  pwmAttach(PIN_BLUE,  LEDC_CH_BLUE);
  pwmAttach(PIN_GREEN, LEDC_CH_GREEN);

  pwmWriteChannel(PIN_6500K, LEDC_CH_6500K, 0);
  pwmWriteChannel(PIN_4500K, LEDC_CH_4500K, 0);
  pwmWriteChannel(PIN_RED,   LEDC_CH_RED,   0);
  pwmWriteChannel(PIN_BLUE,  LEDC_CH_BLUE,  0);
  pwmWriteChannel(PIN_GREEN, LEDC_CH_GREEN, 0);
}

inline void sortSchedule() {
  for (uint8_t i = 0; i + 1 < state.scheduleCount; i++) {
    for (uint8_t j = i + 1; j < state.scheduleCount; j++) {
      if (state.schedule[j].minuteOfDay < state.schedule[i].minuteOfDay) {
        SchedulePoint tmp = state.schedule[i];
        state.schedule[i] = state.schedule[j];
        state.schedule[j] = tmp;
      }
    }
  }
}

inline ChannelFloats evaluateScheduleAt(float minuteOfDay) {
  ChannelFloats out = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
  if (state.scheduleCount == 0) return out;
  if (state.scheduleCount == 1) {
    out.w65 = state.schedule[0].ch.w65;
    out.w45 = state.schedule[0].ch.w45;
    out.r   = state.schedule[0].ch.r;
    out.g   = state.schedule[0].ch.g;
    out.b   = state.schedule[0].ch.b;
    return out;
  }

  while (minuteOfDay < 0.0f) minuteOfDay += 1440.0f;
  while (minuteOfDay >= 1440.0f) minuteOfDay -= 1440.0f;

  // Trova l'intervallo [p0, p1] con wrap-around a mezzanotte
  uint8_t n = state.scheduleCount;
  const SchedulePoint* p0 = &state.schedule[n - 1];
  const SchedulePoint* p1 = &state.schedule[0];
  float t0 = (float)p0->minuteOfDay;
  float span = (1440.0f - t0) + (float)p1->minuteOfDay;
  float dist = (minuteOfDay >= t0) ? (minuteOfDay - t0) : (1440.0f - t0 + minuteOfDay);

  for (uint8_t i = 0; i + 1 < n; i++) {
    float a = (float)state.schedule[i].minuteOfDay;
    float b = (float)state.schedule[i + 1].minuteOfDay;
    if (minuteOfDay >= a && minuteOfDay < b) {
      p0 = &state.schedule[i];
      p1 = &state.schedule[i + 1];
      span = b - a;
      dist = minuteOfDay - a;
      break;
    }
  }

  float frac = (span > 0.001f) ? (dist / span) : 0.0f;
  if (frac < 0.0f) frac = 0.0f;
  if (frac > 1.0f) frac = 1.0f;

  out.w65 = p0->ch.w65 + (p1->ch.w65 - p0->ch.w65) * frac;
  out.w45 = p0->ch.w45 + (p1->ch.w45 - p0->ch.w45) * frac;
  out.r   = p0->ch.r   + (p1->ch.r   - p0->ch.r)   * frac;
  out.g   = p0->ch.g   + (p1->ch.g   - p0->ch.g)   * frac;
  out.b   = p0->ch.b   + (p1->ch.b   - p0->ch.b)   * frac;
  return out;
}

inline float slewChannel(float current, float target, float maxStep) {
  float diff = target - current;
  if (diff > maxStep) return current + maxStep;
  if (diff < -maxStep) return current - maxStep;
  return target;
}

inline uint32_t pctToDuty(float pct) {
  if (pct <= 0.0f) return 0;
  if (pct >= 100.0f) return PWM_MAX;
  return (uint32_t)lroundf((pct / 100.0f) * (float)PWM_MAX);
}

inline void triggerButtonConfirm() {
  state.btnFeedback = BTN_FB_CONFIRM;
  state.btnFeedbackUntilMs = millis() + 400;
}

inline void updateStatusLeds(unsigned long nowMs) {
  bool greenOn = false;
  bool redOn = false;

  // 1. Aggiornamento OTA in corso: Verde e Rosso alternati rapidi (100ms)
  if (state.otaInProgress) {
    bool phase = ((nowMs / 100) % 2 == 0);
    greenOn = phase;
    redOn = !phase;
  }
  // 2. Feedback pulsante BOOT (priorita alta a runtime)
  else if (state.btnFeedback == BTN_FB_HOLD_FACTORY) {
    bool on = ((nowMs / 100) % 2 == 0);
    greenOn = on;
    redOn = on;
  } else if (state.btnFeedback == BTN_FB_HOLD_WIFI) {
    greenOn = false;
    redOn = true;
  } else if (state.btnFeedback == BTN_FB_HOLD_WARN) {
    greenOn = false;
    redOn = ((nowMs / 300) % 2 == 0);
  } else if (state.btnFeedback == BTN_FB_CONFIRM) {
    if ((long)(state.btnFeedbackUntilMs - nowMs) > 0) {
      unsigned long elapsed = 400 - (state.btnFeedbackUntilMs - nowMs);
      // 2 lampeggi rapidi verdi (80ms ON / 80ms OFF / 80ms ON)
      greenOn = (elapsed < 80) || (elapsed >= 160 && elapsed < 240);
      redOn = false;
    } else {
      state.btnFeedback = BTN_FB_NONE;
    }
  }
  // 3. Modalita AP Setup: Rosso fisso intermittente (500ms), Verde spento
  else if (state.apMode) {
    greenOn = false;
    redOn = ((nowMs / 500) % 2 == 0);
  }
  // 4. WiFi STA disconnesso: Rosso doppio lampeggio ogni 2s, Verde spento
  else if (WiFi.status() != WL_CONNECTED) {
    unsigned long p = nowMs % 2000;
    greenOn = false;
    redOn = (p < 120) || (p >= 240 && p < 360);
  }
  // 5. Funzionamento normale (WiFi STA connesso)
  else if (state.mode == MODE_PREVIEW) {
    bool phase = ((nowMs / 250) % 2 == 0);
    greenOn = phase;
    redOn = !phase;
  } else {
    if (state.mode == MODE_AUTO) {
      greenOn = true;
    } else if (state.mode == MODE_MANUAL || state.mode == MODE_MAINTENANCE) {
      unsigned long p = nowMs % 2000;
      greenOn = (p < 120) || (p >= 240 && p < 360);
    } else { // MODE_OFF
      greenOn = ((nowMs % 3000) < 100);
    }

    // Rosso: singolo impulso ogni 3s se in AUTO ma ora non sincronizzata
    if (state.mode == MODE_AUTO && !state.timeSynced) {
      redOn = ((nowMs % 3000) < 150);
    } else {
      redOn = false;
    }
  }

  digitalWrite(PIN_LED_FUNC, greenOn ? HIGH : LOW);
  digitalWrite(PIN_LED_ALARM, redOn ? HIGH : LOW);
}

inline void updateLampOutput() {
  static unsigned long lastUpdateMs = 0;
  unsigned long nowMs = millis();
  if (nowMs - lastUpdateMs < LAMP_UPDATE_MS) return;
  lastUpdateMs = nowMs;

  ChannelFloats target = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
  bool applyMaster = true;
  float maxStep = 2.5f; // Slew per ciclo da 50ms

  switch (state.mode) {
    case MODE_OFF:
      applyMaster = false;
      maxStep = 5.0f;
      break;

    case MODE_MAINTENANCE:
      target = { (float)MAINTENANCE_CH.w65, (float)MAINTENANCE_CH.w45,
                 (float)MAINTENANCE_CH.r, (float)MAINTENANCE_CH.g, (float)MAINTENANCE_CH.b };
      applyMaster = false;
      maxStep = 5.0f;
      break;

    case MODE_MANUAL:
      target = { (float)state.manualCh.w65, (float)state.manualCh.w45,
                 (float)state.manualCh.r, (float)state.manualCh.g, (float)state.manualCh.b };
      maxStep = 10.0f; // Risposta reattiva agli slider
      break;

    case MODE_PREVIEW: {
      unsigned long elapsed = nowMs - state.previewStartMs;
      if (elapsed >= PREVIEW_DURATION_MS) {
        state.mode = MODE_AUTO;
        state.previewMinute = 0.0f;
      } else {
        state.previewMinute = ((float)elapsed / (float)PREVIEW_DURATION_MS) * 1440.0f;
        target = evaluateScheduleAt(state.previewMinute);
        maxStep = 100.0f; // Anteprima fedele senza ritardo
      }
      break;
    }

    case MODE_AUTO:
    default: {
      struct tm timeinfo;
      if (state.timeSynced && getLocalTime(&timeinfo, 0)) {
        float minuteOfDay = (float)timeinfo.tm_hour * 60.0f + (float)timeinfo.tm_min + (float)timeinfo.tm_sec / 60.0f;
        target = evaluateScheduleAt(minuteOfDay);
        maxStep = 1.5f; // Transizioni morbide
      } else {
        // Fallback sicuro prima della sincronizzazione orario: luce soffusa/spenta
        target = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
        maxStep = 2.0f;
      }
      break;
    }
  }

  if (applyMaster) {
    float scale = (float)state.masterBrightness / 100.0f;
    target.w65 *= scale;
    target.w45 *= scale;
    target.r   *= scale;
    target.g   *= scale;
    target.b   *= scale;
  }

  state.currentCh.w65 = slewChannel(state.currentCh.w65, target.w65, maxStep);
  state.currentCh.w45 = slewChannel(state.currentCh.w45, target.w45, maxStep);
  state.currentCh.r   = slewChannel(state.currentCh.r,   target.r,   maxStep);
  state.currentCh.g   = slewChannel(state.currentCh.g,   target.g,   maxStep);
  state.currentCh.b   = slewChannel(state.currentCh.b,   target.b,   maxStep);

  pwmWriteChannel(PIN_6500K, LEDC_CH_6500K, pctToDuty(state.currentCh.w65));
  pwmWriteChannel(PIN_4500K, LEDC_CH_4500K, pctToDuty(state.currentCh.w45));
  pwmWriteChannel(PIN_RED,   LEDC_CH_RED,   pctToDuty(state.currentCh.r));
  pwmWriteChannel(PIN_BLUE,  LEDC_CH_BLUE,  pctToDuty(state.currentCh.b));
  pwmWriteChannel(PIN_GREEN, LEDC_CH_GREEN, pctToDuty(state.currentCh.g));

  // Controllo ventola
  float totalSum = state.currentCh.w65 + state.currentCh.w45 +
                   state.currentCh.r + state.currentCh.g + state.currentCh.b;
  if (state.fanMode == FAN_ON) {
    state.fanState = true;
  } else if (state.fanMode == FAN_OFF) {
    state.fanState = false;
  } else {
    // FAN_AUTO: silenziosa in luce lunare (<= 15%), attiva di giorno/manutenzione
    state.fanState = (totalSum > 15.0f);
  }
  digitalWrite(PIN_FAN, state.fanState ? HIGH : LOW);

  updateStatusLeds(nowMs);
}

#endif // AQUALIGHT_LED_CONTROL_H

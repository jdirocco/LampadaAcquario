#ifndef AQUALIGHT_STORAGE_H
#define AQUALIGHT_STORAGE_H

#include <Preferences.h>
#include "config.h"

static const char* NVS_NAMESPACE = "aqualight";

inline void sortSchedule(); // definita in led_control.h

inline void sanitizeSchedulePoint(SchedulePoint &p) {
  if (p.minuteOfDay > 1439) p.minuteOfDay = 1439;
  p.ch.w65 = clampPct(p.ch.w65);
  p.ch.w45 = clampPct(p.ch.w45);
  p.ch.r   = clampPct(p.ch.r);
  p.ch.g   = clampPct(p.ch.g);
  p.ch.b   = clampPct(p.ch.b);
  p.label[sizeof(p.label) - 1] = '\0';
}

inline void saveModeAndManual() {
  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, false)) return;
  uint8_t savedMode = (state.mode == MODE_PREVIEW) ? (uint8_t)MODE_AUTO : (uint8_t)state.mode;
  prefs.putUChar("mode", savedMode);
  prefs.putUChar("fanMode", (uint8_t)state.fanMode);
  prefs.putUChar("master", state.masterBrightness);
  prefs.putBytes("manualCh", &state.manualCh, sizeof(ChannelValues));
  prefs.putString("preset", state.activePreset);
  prefs.end();
}

inline void saveSchedule() {
  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, false)) return;
  prefs.putUChar("schCnt", state.scheduleCount);
  prefs.putBytes("schData", state.schedule, state.scheduleCount * sizeof(SchedulePoint));
  prefs.end();
}

inline void loadSettings() {
  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, true)) {
    loadDefaultSchedule();
    return;
  }

  uint8_t m = prefs.getUChar("mode", (uint8_t)MODE_AUTO);
  if (m > MODE_OFF) m = MODE_AUTO;
  state.mode = (LampMode)m;

  uint8_t fm = prefs.getUChar("fanMode", (uint8_t)FAN_AUTO);
  if (fm > FAN_OFF) fm = FAN_AUTO;
  state.fanMode = (FanMode)fm;

  state.masterBrightness = clampMaster(prefs.getUChar("master", 100));

  if (prefs.getBytesLength("manualCh") == sizeof(ChannelValues)) {
    prefs.getBytes("manualCh", &state.manualCh, sizeof(ChannelValues));
    state.manualCh.w65 = clampPct(state.manualCh.w65);
    state.manualCh.w45 = clampPct(state.manualCh.w45);
    state.manualCh.r   = clampPct(state.manualCh.r);
    state.manualCh.g   = clampPct(state.manualCh.g);
    state.manualCh.b   = clampPct(state.manualCh.b);
  }

  String pr = prefs.getString("preset", "");
  strncpy(state.activePreset, pr.c_str(), sizeof(state.activePreset) - 1);
  state.activePreset[sizeof(state.activePreset) - 1] = '\0';

  uint8_t cnt = prefs.getUChar("schCnt", 0);
  size_t expectedBytes = (size_t)cnt * sizeof(SchedulePoint);
  if (cnt >= MIN_SCHEDULE_POINTS && cnt <= MAX_SCHEDULE_POINTS &&
      prefs.getBytesLength("schData") == expectedBytes) {
    prefs.getBytes("schData", state.schedule, expectedBytes);
    state.scheduleCount = cnt;
    for (uint8_t i = 0; i < state.scheduleCount; i++) {
      sanitizeSchedulePoint(state.schedule[i]);
    }
    sortSchedule();
  } else {
    loadDefaultSchedule();
  }

  prefs.end();
}

inline void saveWiFiCreds(const String &ssid, const String &pass) {
  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, false)) return;
  prefs.putString("wifiSsid", ssid);
  prefs.putString("wifiPass", pass);
  prefs.end();
}

inline void loadWiFiCreds(String &ssid, String &pass) {
  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, true)) {
    ssid = "";
    pass = "";
    return;
  }
  ssid = prefs.getString("wifiSsid", "");
  pass = prefs.getString("wifiPass", "");
  prefs.end();
}

inline void clearWiFiCreds() {
  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, false)) return;
  prefs.remove("wifiSsid");
  prefs.remove("wifiPass");
  prefs.end();
}

inline void factoryReset() {
  Preferences prefs;
  if (prefs.begin(NVS_NAMESPACE, false)) {
    prefs.clear();
    prefs.end();
  }
  state.mode = MODE_AUTO;
  state.fanMode = FAN_AUTO;
  state.masterBrightness = 100;
  state.manualCh = { 65, 55, 45, 30, 35 };
  state.activePreset[0] = '\0';
  loadDefaultSchedule();
}

#endif // AQUALIGHT_STORAGE_H

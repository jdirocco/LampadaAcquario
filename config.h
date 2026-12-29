#ifndef AQUALIGHT_CONFIG_H
#define AQUALIGHT_CONFIG_H

#include <Arduino.h>

// =============================================================================
//  PINOUT IDENTICO A EvoMatic_6 (NESSUNA MODIFICA AI CONNETTORI)
// =============================================================================
static const int PIN_6500K     = 26; // Bianco Freddo 6500K
static const int PIN_4500K     = 13; // Bianco Caldo 4500K
static const int PIN_RED       = 33; // Rosso
static const int PIN_BLUE      = 32; // Blu (verificato sul tuo hardware!)
static const int PIN_GREEN     = 12; // Verde
static const int PIN_FAN       = 27; // Ventola raffreddamento (active HIGH)
static const int PIN_LED_ALARM = 16; // LED rosso stato / allarme (active HIGH)
static const int PIN_LED_FUNC  = 17; // LED verde funzionamento / WiFi OK (active HIGH)
static const int PIN_WIFI_RST  = 0;  // Pulsante BOOT ESP32 (active LOW, >= 3s reset WiFi)

// Canali LEDC (usati con ESP32 Arduino Core 2.x)
static const int LEDC_CH_6500K = 0;
static const int LEDC_CH_4500K = 1;
static const int LEDC_CH_RED   = 2;
static const int LEDC_CH_BLUE  = 3;
static const int LEDC_CH_GREEN = 4;

// Parametri PWM identici a EvoMatic_6
static const int PWM_FREQ = 5000;
static const int PWM_RES  = 13;
static const int PWM_MAX  = (1 << PWM_RES) - 1; // 8191

// Rete e fuso orario
static const char* AP_SSID        = "AquaLight-Setup";
static const char* MDNS_HOSTNAME  = "aqualight";
static const char* TZ_INFO        = "CET-1CEST,M3.5.0,M10.5.0/3"; // Italia (ora solare/legale)
static const char* FW_VERSION     = "1.0.0";

static const uint8_t  MAX_SCHEDULE_POINTS = 10;
static const uint8_t  MIN_SCHEDULE_POINTS = 2;
static const uint32_t PREVIEW_DURATION_MS = 24000; // 24 secondi = 24 ore simulate
static const uint32_t LAMP_UPDATE_MS       = 50;    // Ciclo aggiornamento fluido 20 Hz
static const uint32_t WIFI_RST_HOLD_MS     = 3000;  // Compatibilita: pressione BOOT >= 3s resetta WiFi
static const uint32_t BTN_DEBOUNCE_MS      = 50;    // Antirimbalzo pulsante BOOT
static const uint32_t BTN_DOUBLE_CLICK_MS  = 400;   // Finestra doppio click
static const uint32_t BTN_HOLD_WARN_MS     = 1500;  // Avviso rilascio imminente reset WiFi
static const uint32_t BTN_HOLD_WIFI_RST_MS = 3000;  // Rilascio 3s-8s: reset credenziali WiFi
static const uint32_t BTN_HOLD_FACTORY_MS  = 8000;  // Pressione >= 8s: ripristino di fabbrica
static const uint32_t AP_RECOVERY_MS       = 300000;// Tentativo auto-riconnessione WiFi ogni 5 min in AP

// =============================================================================
//  STRUTTURE DATI
// =============================================================================
struct ChannelValues {
  uint8_t w65; // 0..100 %
  uint8_t w45; // 0..100 %
  uint8_t r;   // 0..100 %
  uint8_t g;   // 0..100 %
  uint8_t b;   // 0..100 %
};

struct ChannelFloats {
  float w65;
  float w45;
  float r;
  float g;
  float b;
};

struct SchedulePoint {
  uint16_t minuteOfDay; // 0..1439
  ChannelValues ch;
  char label[20];
};

struct PresetDef {
  const char* id;
  const char* name;
  const char* desc;
  ChannelValues ch;
};

enum LampMode : uint8_t {
  MODE_AUTO        = 0,
  MODE_MANUAL      = 1,
  MODE_MAINTENANCE = 2,
  MODE_OFF         = 3,
  MODE_PREVIEW     = 4
};

enum FanMode : uint8_t {
  FAN_AUTO = 0,
  FAN_ON   = 1,
  FAN_OFF  = 2
};

enum ButtonFeedback : uint8_t {
  BTN_FB_NONE         = 0,
  BTN_FB_CONFIRM      = 1,
  BTN_FB_HOLD_WARN    = 2,
  BTN_FB_HOLD_WIFI    = 3,
  BTN_FB_HOLD_FACTORY = 4
};

// =============================================================================
//  PRESET ACQUARIOFILIA
// =============================================================================
static const PresetDef PRESETS[] = {
  { "piante_ht",  "Piante Esigenti (High-Tech)", "Massima spinta fotosintetica", { 90, 65, 80, 35, 60 } },
  { "piante_ez",  "Piante Facili (Equilibrato)", "Luce bilanciata anti-alghe",   { 65, 55, 45, 30, 35 } },
  { "tropicali",  "Pesci Tropicali (Colori Vivi)","Esalta rossi e blu dei pesci", { 55, 70, 75, 30, 65 } },
  { "marino",     "Marino / Barriera (Attinico)","Dominante blu per coralli",    { 70, 15, 15, 20, 100 } },
  { "biotopo",    "Biotopo Caldo / Ciclidi",     "Tono ambrato naturale",        { 35, 80, 40, 25, 20 } },
  { "lunare",     "Luce Lunare (Notturno)",      "Effetto notte silenzioso",     {  0,  0,  0,  0,  8 } }
};
static const uint8_t PRESET_COUNT = sizeof(PRESETS) / sizeof(PRESETS[0]);

// Luce di manutenzione (bianco neutro brillante)
static const ChannelValues MAINTENANCE_CH = { 85, 85, 20, 20, 20 };

// Fotoperiodo predefinito a 7 punti (standard acquario dolce)
static const SchedulePoint DEFAULT_SCHEDULE[] = {
  { 8 * 60 + 30,  {  0,  0,  0,  0,  0 }, "Inizio Alba" },
  { 9 * 60 + 0,   { 15, 40, 35, 10, 15 }, "Alba" },
  { 10 * 60 + 0,  { 70, 55, 50, 30, 40 }, "Giorno" },
  { 18 * 60 + 0,  { 70, 55, 50, 30, 40 }, "Fine Giorno" },
  { 19 * 60 + 0,  { 10, 35, 40,  5, 15 }, "Tramonto" },
  { 19 * 60 + 30, {  0,  0,  0,  0,  8 }, "Luce Lunare" },
  { 21 * 60 + 30, {  0,  0,  0,  0,  0 }, "Notte" }
};
static const uint8_t DEFAULT_SCHEDULE_COUNT = sizeof(DEFAULT_SCHEDULE) / sizeof(DEFAULT_SCHEDULE[0]);

// =============================================================================
//  STATO GLOBALE
// =============================================================================
struct AppState {
  LampMode mode = MODE_AUTO;
  FanMode fanMode = FAN_AUTO;
  uint8_t masterBrightness = 100; // 10..100
  ChannelValues manualCh = { 65, 55, 45, 30, 35 };
  ChannelFloats currentCh = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
  uint8_t scheduleCount = 0;
  SchedulePoint schedule[MAX_SCHEDULE_POINTS];
  uint32_t scheduleVersion = 1;
  char activePreset[16] = "";
  bool fanState = false;
  bool timeSynced = false;
  bool apMode = false;
  bool hasSavedWifi = false;
  bool otaInProgress = false;
  ButtonFeedback btnFeedback = BTN_FB_NONE;
  unsigned long btnFeedbackUntilMs = 0;
  bool rebootPending = false;
  unsigned long rebootAtMs = 0;
  unsigned long previewStartMs = 0;
  float previewMinute = 0.0f;
};

extern AppState state;

// Utility inline
inline uint8_t clampPct(int v) {
  if (v < 0) return 0;
  if (v > 100) return 100;
  return (uint8_t)v;
}

inline uint8_t clampMaster(int v) {
  if (v < 1) return 1;
  if (v > 100) return 100;
  return (uint8_t)v;
}

inline const char* modeToString(LampMode m) {
  switch (m) {
    case MODE_AUTO:        return "auto";
    case MODE_MANUAL:      return "manual";
    case MODE_MAINTENANCE: return "maintenance";
    case MODE_OFF:         return "off";
    case MODE_PREVIEW:     return "preview";
    default:               return "auto";
  }
}

inline const char* fanModeToString(FanMode f) {
  switch (f) {
    case FAN_AUTO: return "auto";
    case FAN_ON:   return "on";
    case FAN_OFF:  return "off";
    default:       return "auto";
  }
}

inline void loadDefaultSchedule() {
  state.scheduleCount = DEFAULT_SCHEDULE_COUNT;
  for (uint8_t i = 0; i < DEFAULT_SCHEDULE_COUNT; i++) {
    state.schedule[i] = DEFAULT_SCHEDULE[i];
  }
}

#endif // AQUALIGHT_CONFIG_H

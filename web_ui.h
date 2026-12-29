#ifndef AQUALIGHT_WEB_UI_H
#define AQUALIGHT_WEB_UI_H

#include <Arduino.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="it">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0">
<title>AquaLight — Controllo Lampada</title>
<style>
:root{
  --bg:#06131d;
  --bg2:#0b1f2e;
  --card:#0e2738;
  --card-hi:#133247;
  --border:#1d4661;
  --text:#eaf6fb;
  --muted:#8cb1c4;
  --accent:#22d3ee;
  --accent-dk:#0e7490;
  --ok:#34d399;
  --warn:#fbbf24;
  --err:#f87171;
  --c-w65:#d8f1ff;
  --c-w45:#ffda85;
  --c-r:#ff5c6c;
  --c-g:#4ade80;
  --c-b:#3b82f6;
  --radius:14px;
}
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent;}
body{
  font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,Helvetica,Arial,sans-serif;
  background:radial-gradient(circle at top,#0d2e42 0%,var(--bg) 55%);
  color:var(--text);
  min-height:100vh;
  padding-bottom:36px;
}
.wrap{max-width:860px;margin:0 auto;padding:14px;}
header{
  display:flex;flex-wrap:wrap;align-items:center;justify-content:space-between;
  gap:10px;padding:14px 16px;background:rgba(14,39,56,.88);
  border:1px solid var(--border);border-radius:var(--radius);
  margin-bottom:12px;backdrop-filter:blur(6px);
}
.brand{display:flex;align-items:center;gap:10px;}
.logo{
  width:36px;height:36px;border-radius:10px;
  background:linear-gradient(135deg,#0891b2,#22d3ee);
  display:flex;align-items:center;justify-content:center;color:#052230;
  font-weight:800;box-shadow:0 0 18px rgba(34,211,238,.35);
}
.brand h1{font-size:1.25rem;letter-spacing:.2px;}
.brand small{color:var(--muted);display:block;font-size:.75rem;}
.hdr-info{display:flex;flex-wrap:wrap;gap:6px;align-items:center;}
.badge{
  font-size:.78rem;padding:4px 10px;border-radius:999px;
  background:var(--bg2);border:1px solid var(--border);color:var(--text);
  display:inline-flex;align-items:center;gap:5px;white-space:nowrap;
}
.badge.ok{border-color:rgba(52,211,153,.5);color:var(--ok);}
.badge.warn{border-color:rgba(251,191,36,.5);color:var(--warn);}
.badge.accent{border-color:rgba(34,211,238,.5);color:var(--accent);}
.clock{font-variant-numeric:tabular-nums;font-weight:700;font-size:.9rem;}

.banner{
  display:none;background:rgba(251,191,36,.12);border:1px solid rgba(251,191,36,.45);
  color:#fde68a;border-radius:12px;padding:10px 14px;margin-bottom:12px;
  align-items:center;justify-content:space-between;gap:10px;flex-wrap:wrap;font-size:.88rem;
}
.banner.show{display:flex;}

.modes{
  display:grid;grid-template-columns:repeat(5,1fr);gap:8px;margin-bottom:12px;
}
@media(max-width:600px){.modes{grid-template-columns:repeat(3,1fr);}}
.mode-btn{
  border:1px solid var(--border);background:var(--card);color:var(--text);
  border-radius:12px;padding:10px 6px;font-size:.82rem;font-weight:600;
  cursor:pointer;transition:.15s;text-align:center;
}
.mode-btn:hover{background:var(--card-hi);}
.mode-btn.active{
  background:linear-gradient(135deg,var(--accent-dk),#0891b2);
  border-color:var(--accent);color:#fff;box-shadow:0 0 12px rgba(34,211,238,.28);
}
.mode-btn.off.active{background:linear-gradient(135deg,#7f1d1d,#b91c1c);border-color:#f87171;}

.tabs{
  display:grid;grid-template-columns:repeat(3,1fr);gap:6px;
  background:var(--bg2);padding:5px;border-radius:12px;border:1px solid var(--border);
  margin-bottom:14px;
}
.tab{
  padding:9px 6px;border:none;border-radius:8px;background:transparent;
  color:var(--muted);font-weight:600;font-size:.86rem;cursor:pointer;transition:.15s;
}
.tab.active{background:var(--card-hi);color:var(--accent);}
.pane{display:none;}
.pane.active{display:block;}

.card{
  background:var(--card);border:1px solid var(--border);
  border-radius:var(--radius);padding:15px;margin-bottom:12px;
}
.card h2{font-size:1rem;margin-bottom:10px;color:#dff4fb;display:flex;align-items:center;justify-content:space-between;gap:8px;}
.card p.sub{font-size:.82rem;color:var(--muted);margin-bottom:10px;}

.row{display:flex;align-items:center;justify-content:space-between;gap:10px;}
.slider-group{margin-bottom:12px;}
.slider-group:last-child{margin-bottom:0;}
.slider-lbl{display:flex;justify-content:space-between;font-size:.88rem;margin-bottom:5px;align-items:center;}
.slider-lbl .dot{width:10px;height:10px;border-radius:50%;display:inline-block;margin-right:6px;}
.slider-lbl .val{font-variant-numeric:tabular-nums;font-weight:700;min-width:40px;text-align:right;}

input[type=range]{
  -webkit-appearance:none;appearance:none;width:100%;height:10px;
  border-radius:999px;background:#081a26;border:1px solid var(--border);outline:none;
}
input[type=range]::-webkit-slider-thumb{
  -webkit-appearance:none;appearance:none;width:22px;height:22px;border-radius:50%;
  background:var(--accent);border:2px solid #fff;cursor:pointer;box-shadow:0 2px 6px rgba(0,0,0,.4);
}
input[type=range]::-moz-range-thumb{
  width:22px;height:22px;border-radius:50%;background:var(--accent);border:2px solid #fff;cursor:pointer;
}
input.s-w65::-webkit-slider-thumb{background:var(--c-w65);}
input.s-w45::-webkit-slider-thumb{background:var(--c-w45);}
input.s-r::-webkit-slider-thumb{background:var(--c-r);}
input.s-g::-webkit-slider-thumb{background:var(--c-g);}
input.s-b::-webkit-slider-thumb{background:var(--c-b);}
input.s-w65::-moz-range-thumb{background:var(--c-w65);}
input.s-w45::-moz-range-thumb{background:var(--c-w45);}
input.s-r::-moz-range-thumb{background:var(--c-r);}
input.s-g::-moz-range-thumb{background:var(--c-g);}
input.s-b::-moz-range-thumb{background:var(--c-b);}

.presets{
  display:grid;grid-template-columns:repeat(auto-fill,minmax(170px,1fr));gap:8px;
}
.preset{
  background:var(--bg2);border:1px solid var(--border);border-radius:12px;
  padding:10px;cursor:pointer;text-align:left;color:var(--text);transition:.15s;
}
.preset:hover{border-color:var(--accent);background:var(--card-hi);}
.preset.active{border-color:var(--accent);box-shadow:0 0 0 1px var(--accent) inset;}
.preset .pname{font-size:.86rem;font-weight:700;margin-bottom:3px;}
.preset .pdesc{font-size:.73rem;color:var(--muted);margin-bottom:7px;line-height:1.25;}
.spec{display:flex;height:7px;border-radius:999px;overflow:hidden;gap:1px;background:#040d14;}
.spec span{display:block;height:100%;}

.seg{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;}
.btn{
  border:1px solid var(--border);background:var(--card-hi);color:var(--text);
  padding:9px 14px;border-radius:10px;font-size:.86rem;font-weight:600;cursor:pointer;transition:.15s;
}
.btn:hover{filter:brightness(1.12);}
.btn.primary{background:linear-gradient(135deg,#0891b2,#06b6d4);border-color:var(--accent);color:#04202b;}
.btn.danger{background:rgba(248,113,113,.15);border-color:rgba(248,113,113,.5);color:#fecaca;}
.btn.sm{padding:6px 10px;font-size:.78rem;border-radius:8px;}
.btn.active{background:var(--accent-dk);border-color:var(--accent);color:#fff;}

/* Schedule Graph & Rows */
.chart-box{
  background:#071722;border:1px solid var(--border);border-radius:12px;
  padding:8px;margin-bottom:10px;overflow:hidden;
}
.chart-legend{display:flex;flex-wrap:wrap;gap:10px;font-size:.74rem;color:var(--muted);margin-top:6px;justify-content:center;}
.chart-legend span{display:inline-flex;align-items:center;gap:4px;}
.chart-legend i{width:10px;height:3px;display:inline-block;border-radius:2px;}

.sch-list{display:flex;flex-direction:column;gap:10px;margin-bottom:12px;}
.sch-item{
  background:var(--bg2);border:1px solid var(--border);border-radius:12px;padding:11px;
}
.sch-top{
  display:flex;flex-wrap:wrap;gap:8px;align-items:center;margin-bottom:8px;
}
.sch-top input[type=time],.sch-top input[type=text],.sch-top select,
input[type=text],input[type=password],input[type=file]{
  background:#06131d;color:var(--text);border:1px solid var(--border);
  border-radius:8px;padding:7px 9px;font-size:.86rem;outline:none;
}
.sch-top input[type=text]{flex:1;min-width:110px;}
.sch-chs{display:grid;grid-template-columns:repeat(5,1fr);gap:6px;}
@media(max-width:520px){.sch-chs{grid-template-columns:repeat(3,1fr);}}
.sch-ch label{display:block;font-size:.7rem;color:var(--muted);margin-bottom:2px;}
.sch-ch input{
  width:100%;background:#06131d;color:var(--text);border:1px solid var(--border);
  border-radius:7px;padding:6px;font-size:.84rem;text-align:center;
}
.sch-actions{display:flex;flex-wrap:wrap;gap:8px;justify-content:space-between;align-items:center;}

.wifi-list{display:flex;flex-direction:column;gap:6px;margin:10px 0;}
.wifi-item{
  display:flex;justify-content:space-between;align-items:center;
  background:var(--bg2);border:1px solid var(--border);border-radius:9px;
  padding:8px 12px;cursor:pointer;font-size:.88rem;
}
.wifi-item:hover{border-color:var(--accent);}
.field{margin-bottom:10px;}
.field label{display:block;font-size:.82rem;color:var(--muted);margin-bottom:4px;}
.field input{width:100%;}

.progress{height:10px;background:#06131d;border:1px solid var(--border);border-radius:999px;overflow:hidden;margin-top:8px;display:none;}
.progress.show{display:block;}
.progress div{height:100%;width:0%;background:linear-gradient(90deg,#0891b2,#22d3ee);transition:width .15s;}

.toast{
  position:fixed;bottom:18px;left:50%;transform:translateX(-50%) translateY(80px);
  background:#0f2f44;border:1px solid var(--accent);color:var(--text);
  padding:9px 18px;border-radius:999px;font-size:.86rem;font-weight:600;
  opacity:0;transition:.25s;z-index:99;pointer-events:none;box-shadow:0 8px 24px rgba(0,0,0,.45);
}
.toast.show{transform:translateX(-50%) translateY(0);opacity:1;}

.wheel-wrap{display:flex;flex-direction:column;align-items:center;gap:12px;}
.wheel-box{position:relative;width:230px;height:230px;touch-action:none;user-select:none;}
#colorWheel{width:230px;height:230px;border-radius:50%;display:block;cursor:crosshair;box-shadow:0 0 24px rgba(0,0,0,.45),0 0 0 2px var(--border);}
.wheel-dot{
  position:absolute;width:22px;height:22px;border-radius:50%;
  border:3px solid #fff;box-shadow:0 2px 8px rgba(0,0,0,.65);
  transform:translate(-50%,-50%);pointer-events:none;left:50%;top:50%;
  background:#fff;
}
.wheel-meta{display:flex;align-items:center;justify-content:space-between;width:100%;gap:10px;flex-wrap:wrap;}
.swatch{display:inline-flex;align-items:center;gap:8px;font-size:.84rem;color:var(--muted);}
.swatch i{width:22px;height:22px;border-radius:7px;border:1px solid rgba(255,255,255,.35);display:inline-block;}
.temp-bar{width:100%;}
.temp-bar input[type=range]{background:linear-gradient(90deg,#ffcf70 0%,#fff8e7 50%,#bfe9ff 100%);}
details.fine-card summary{cursor:pointer;list-style:none;display:flex;align-items:center;justify-content:space-between;font-size:1rem;font-weight:700;color:#dff4fb;}
details.fine-card summary::-webkit-details-marker{display:none;}
details.fine-card[open] summary{margin-bottom:12px;}
</style>
</head>
<body>
<div class="wrap">
  <header>
    <div class="brand">
      <div class="logo">AL</div>
      <div>
        <h1>AquaLight</h1>
        <small>Controller LED Acquario 5 Canali</small>
      </div>
    </div>
    <div class="hdr-info">
      <span class="badge accent clock" id="hdrClock">--:--:--</span>
      <span class="badge" id="hdrMode">Auto</span>
      <span class="badge" id="hdrFan">Ventola: OFF</span>
      <span class="badge" id="hdrWifi">WiFi</span>
    </div>
  </header>

  <div class="banner" id="timeBanner">
    <span>&#9888; Orologio non sincronizzato. Imposta l'ora per attivare il fotoperiodo automatico.</span>
    <button class="btn sm primary" onclick="syncTimeNow(false)">Sincronizza ora</button>
  </div>

  <div class="modes">
    <button class="mode-btn" data-mode="auto" onclick="setMode('auto')">&#128338; Automatico</button>
    <button class="mode-btn" data-mode="manual" onclick="setMode('manual')">&#127899; Manuale</button>
    <button class="mode-btn" data-mode="maintenance" onclick="setMode('maintenance')">&#128736; Manutenzione</button>
    <button class="mode-btn" data-mode="preview" onclick="setMode('preview')">&#9654; Anteprima 24h</button>
    <button class="mode-btn off" data-mode="off" onclick="setMode('off')">&#9211; Spegni</button>
  </div>

  <div class="tabs">
    <button class="tab active" data-tab="ctrl" onclick="showTab('ctrl')">Controllo &amp; Preset</button>
    <button class="tab" data-tab="sch" onclick="showTab('sch')">Fasce Orarie</button>
    <button class="tab" data-tab="sys" onclick="showTab('sys')">WiFi &amp; Sistema</button>
  </div>

  <!-- TAB 1: CONTROLLO & PRESET -->
  <section class="pane active" id="pane-ctrl">
    <div class="card">
      <h2>Selettore Colore <span id="lblOutHint" style="font-size:.76rem;color:var(--muted);font-weight:400;"></span></h2>
      <div class="wheel-wrap">
        <div class="wheel-box" id="wheelBox">
          <canvas id="colorWheel" width="230" height="230"></canvas>
          <div class="wheel-dot" id="wheelDot"></div>
        </div>
        <div class="wheel-meta">
          <span class="swatch"><i id="colorSwatch"></i><span id="colorReadout">Bianco Neutro</span></span>
          <button class="btn sm" onclick="centerWhite()">Bianco Puro</button>
        </div>
        <div class="temp-bar">
          <div class="slider-lbl">
            <span>Temperatura Bianco (4500K &harr; 6500K)</span>
            <span class="val" id="lblTemp">5500K</span>
          </div>
          <input type="range" id="sTemp" min="0" max="100" value="50"
                 oninput="onTempInput(this.value)" onchange="onTempSave(this.value)">
        </div>
      </div>
    </div>

    <div class="card">
      <h2>Intensit&agrave; Luminosa <span id="lblMaster" style="color:var(--accent)">100%</span></h2>
      <p class="sub">Regola la potenza complessiva senza cambiare il colore scelto.</p>
      <input type="range" id="sMaster" min="1" max="100" value="100"
             oninput="onMasterInput(this.value)" onchange="onMasterSave(this.value)">
    </div>

    <div class="card">
      <h2>Preset Acquario</h2>
      <p class="sub">Tocca un preset per applicarlo subito in modalit&agrave; Manuale.</p>
      <div class="presets" id="presetGrid"></div>
    </div>

    <details class="card fine-card">
      <summary>
        <span>Regolazione Fine 5 Canali</span>
        <span style="font-size:.78rem;color:var(--muted);font-weight:500;">Apri / Chiudi &#9662;</span>
      </summary>
      <div class="slider-group">
        <div class="slider-lbl"><span><i class="dot" style="background:var(--c-w65)"></i>Bianco Freddo 6500K</span><span class="val" id="v-w65">0%</span></div>
        <input class="s-w65" type="range" id="s-w65" min="0" max="100" value="0" oninput="onChInput()" onchange="onChSave()">
      </div>
      <div class="slider-group">
        <div class="slider-lbl"><span><i class="dot" style="background:var(--c-w45)"></i>Bianco Caldo 4500K</span><span class="val" id="v-w45">0%</span></div>
        <input class="s-w45" type="range" id="s-w45" min="0" max="100" value="0" oninput="onChInput()" onchange="onChSave()">
      </div>
      <div class="slider-group">
        <div class="slider-lbl"><span><i class="dot" style="background:var(--c-r)"></i>Rosso</span><span class="val" id="v-r">0%</span></div>
        <input class="s-r" type="range" id="s-r" min="0" max="100" value="0" oninput="onChInput()" onchange="onChSave()">
      </div>
      <div class="slider-group">
        <div class="slider-lbl"><span><i class="dot" style="background:var(--c-g)"></i>Verde</span><span class="val" id="v-g">0%</span></div>
        <input class="s-g" type="range" id="s-g" min="0" max="100" value="0" oninput="onChInput()" onchange="onChSave()">
      </div>
      <div class="slider-group">
        <div class="slider-lbl"><span><i class="dot" style="background:var(--c-b)"></i>Blu</span><span class="val" id="v-b">0%</span></div>
        <input class="s-b" type="range" id="s-b" min="0" max="100" value="0" oninput="onChInput()" onchange="onChSave()">
      </div>
    </details>

    <div class="card">
      <h2>Ventola di Raffreddamento</h2>
      <div class="seg">
        <button class="btn" id="fan-auto" onclick="setFan('auto')">Automatica</button>
        <button class="btn" id="fan-on" onclick="setFan('on')">Sempre Accesa</button>
        <button class="btn" id="fan-off" onclick="setFan('off')">Spenta</button>
      </div>
    </div>
  </section>

  <!-- TAB 2: FASCE ORARIE -->
  <section class="pane" id="pane-sch">
    <div class="card">
      <h2>Curva Giornaliera 24 Ore</h2>
      <div class="chart-box">
        <svg id="schChart" viewBox="0 0 640 210" width="100%" height="210" style="display:block;"></svg>
        <div class="chart-legend">
          <span><i style="background:var(--c-w65)"></i>6500K</span>
          <span><i style="background:var(--c-w45)"></i>4500K</span>
          <span><i style="background:var(--c-r)"></i>Rosso</span>
          <span><i style="background:var(--c-g)"></i>Verde</span>
          <span><i style="background:var(--c-b)"></i>Blu</span>
          <span><i style="background:#fff;height:10px;width:2px"></i>Ora attuale</span>
        </div>
      </div>
      <p class="sub">La lampada sfuma dolcemente da una fascia all'altra (incluso il passaggio oltre la mezzanotte). Max 10 fasce.</p>
      <div class="sch-list" id="schList"></div>
      <div class="sch-actions">
        <div style="display:flex;gap:8px;flex-wrap:wrap;align-items:center;">
          <button class="btn" onclick="addSchedulePoint()">+ Aggiungi fascia</button>
          <button class="btn" onclick="loadSchedule(true)">Ricarica da ESP32</button>
          <button class="btn" onclick="resetSchedule()">Ripristina Predefiniti</button>
          <span id="schDirtyBadge" style="display:none;font-size:.78rem;color:var(--warn);font-weight:600;">&#9679; Modifiche non salvate</span>
        </div>
        <button class="btn primary" onclick="saveSchedule()">Salva Programma</button>
      </div>
    </div>
  </section>

  <!-- TAB 3: WIFI & SISTEMA -->
  <section class="pane" id="pane-sys">
    <div class="card">
      <h2>Connessione WiFi</h2>
      <p class="sub" id="wifiInfo">Stato rete...</p>
      <button class="btn" onclick="scanWifi()">Cerca reti WiFi</button>
      <div class="wifi-list" id="wifiList"></div>
      <div class="field" style="margin-top:10px;">
        <label for="wifiSsid">Nome Rete (SSID)</label>
        <input type="text" id="wifiSsid" placeholder="Es. CasaWiFi">
      </div>
      <div class="field">
        <label for="wifiPass">Password</label>
        <input type="password" id="wifiPass" placeholder="Password WiFi">
      </div>
      <button class="btn primary" onclick="saveWifi()">Salva e Riavvia</button>
    </div>

    <div class="card">
      <h2>Orologio di Sistema</h2>
      <p class="sub">Se la lampada non ha accesso a Internet, puoi sincronizzare l'ora direttamente dal tuo telefono o PC.</p>
      <button class="btn" onclick="syncTimeNow(false)">Sincronizza ora da questo dispositivo</button>
    </div>

    <div class="card">
      <h2>Aggiornamento Firmware (OTA)</h2>
      <p class="sub">Carica un file firmware compilato (<code>.bin</code>) senza usare il cavo USB.</p>
      <input type="file" id="otaFile" accept=".bin" style="width:100%;margin-bottom:8px;">
      <button class="btn" onclick="uploadOta()">Carica Firmware</button>
      <div class="progress" id="otaProg"><div id="otaBar"></div></div>
    </div>

    <div class="card">
      <h2>Legenda LED &amp; Pulsante BOOT</h2>
      <p class="sub" style="margin-bottom:8px;">Significato dei LED di controllo sulla scheda ESP32:</p>
      <div style="font-size:.82rem;line-height:1.55;color:var(--text);margin-bottom:10px;">
        <div><strong style="color:#4ade80">Verde fisso</strong>: connesso al WiFi in modalit&agrave; Automatica</div>
        <div><strong style="color:#4ade80">Verde doppio lampeggio</strong>: modalit&agrave; Manuale o Manutenzione</div>
        <div><strong style="color:#4ade80">Verde impulso ogni 3s</strong>: lampada Spenta (standby)</div>
        <div><strong style="color:#f87171">Rosso impulso ogni 3s</strong>: in Auto ma ora non sincronizzata</div>
        <div><strong style="color:#f87171">Rosso intermittente (500ms)</strong>: modalit&agrave; Hotspot <code>AquaLight-Setup</code></div>
        <div><strong style="color:#f87171">Rosso doppio lampeggio</strong>: WiFi scollegato (riconnessione in corso)</div>
        <div><strong>Verde/Rosso alternati</strong>: Anteprima 24h (lento) o OTA (rapido)</div>
      </div>
      <p class="sub" style="margin-bottom:6px;">Azioni rapide sul pulsante fisico <strong>BOOT</strong>:</p>
      <div style="font-size:.82rem;line-height:1.55;color:var(--text);">
        <div><strong>1 click breve</strong>: cambia modalit&agrave; (Auto &rarr; Manutenzione &rarr; Spenta)</div>
        <div><strong>Doppio click</strong>: avvia/ferma Anteprima 24h</div>
        <div><strong>Tieni 3&ndash;8s (Rosso fisso)</strong>: cancella WiFi e riavvia in Hotspot</div>
        <div><strong>Tieni &ge; 8s (entrambi rapidi)</strong>: ripristino di fabbrica</div>
      </div>
    </div>

    <div class="card">
      <h2>Manutenzione Sistema</h2>
      <div style="display:flex;gap:8px;flex-wrap:wrap;">
        <button class="btn" onclick="rebootEsp()">Riavvia Lampada</button>
        <button class="btn danger" onclick="factoryReset()">Ripristino di Fabbrica</button>
      </div>
      <p class="sub" style="margin-top:10px;margin-bottom:0;">Versione firmware: <span id="fwVer">1.0.0</span></p>
    </div>
  </section>
</div>
<div class="toast" id="toast"></div>

<script>
const PRESETS = [
  { id:'piante_ht', name:'Piante Esigenti (High-Tech)', desc:'Massima spinta fotosintetica', w65:90, w45:65, r:80, g:35, b:60 },
  { id:'piante_ez', name:'Piante Facili (Equilibrato)', desc:'Luce bilanciata anti-alghe',   w65:65, w45:55, r:45, g:30, b:35 },
  { id:'tropicali', name:'Pesci Tropicali (Colori Vivi)', desc:'Esalta rossi e blu dei pesci', w65:55, w45:70, r:75, g:30, b:65 },
  { id:'marino',    name:'Marino / Barriera (Attinico)', desc:'Dominante blu per coralli',    w65:70, w45:15, r:15, g:20, b:100 },
  { id:'biotopo',   name:'Biotopo Caldo / Ciclidi',     desc:'Tono ambrato naturale',        w65:35, w45:80, r:40, g:25, b:20 },
  { id:'lunare',    name:'Luce Lunare (Notturno)',      desc:'Effetto notte silenzioso',     w65:0,  w45:0,  r:0,  g:0,  b:8 }
];
const CH_KEYS = ['w65','w45','r','g','b'];
const CH_NAMES = { w65:'6500K', w45:'4500K', r:'Rosso', g:'Verde', b:'Blu' };
const CH_COLORS = { w65:'#d8f1ff', w45:'#ffda85', r:'#ff5c6c', g:'#4ade80', b:'#3b82f6' };
const MODE_LABELS = { auto:'Auto', manual:'Manuale', maintenance:'Manutenzione', preview:'Anteprima 24h', off:'Spenta' };

let schedule = [];
let appStatus = null;
let dragLock = false;
let sendTimer = null;
let autoSyncTried = false;
let schDirty = false;
let lastSchVer = -1;
let wheelHue = 0;
let wheelSat = 0;
let whiteTemp = 50; // 0=4500K, 50=5500K, 100=6500K
let wheelDragging = false;

function hsvToRgb(h, s, v){
  const c = v * s;
  const x = c * (1 - Math.abs(((h / 60) % 2) - 1));
  const m = v - c;
  let r=0, g=0, b=0;
  if(h < 60){ r=c; g=x; }
  else if(h < 120){ r=x; g=c; }
  else if(h < 180){ g=c; b=x; }
  else if(h < 240){ g=x; b=c; }
  else if(h < 300){ r=x; b=c; }
  else { r=c; b=x; }
  return [r+m, g+m, b+m];
}

function drawColorWheel(){
  const cv = document.getElementById('colorWheel');
  const ctx = cv.getContext('2d');
  const size = cv.width;
  const r = size / 2;
  const img = ctx.createImageData(size, size);
  const d = img.data;
  for(let y = 0; y < size; y++){
    for(let x = 0; x < size; x++){
      const dx = x - r;
      const dy = y - r;
      const dist = Math.sqrt(dx*dx + dy*dy);
      const idx = (y * size + x) * 4;
      if(dist <= r){
        let angle = Math.atan2(dy, dx) * 180 / Math.PI;
        // Rosso in alto (-90 deg -> 0 deg), senso orario come ruota colori
        let hue = (angle + 90 + 360) % 360;
        let sat = Math.min(1, dist / r);
        const [rr, gg, bb] = hsvToRgb(hue, sat, 1);
        d[idx]   = Math.round(rr * 255);
        d[idx+1] = Math.round(gg * 255);
        d[idx+2] = Math.round(bb * 255);
        d[idx+3] = 255;
      } else {
        d[idx+3] = 0;
      }
    }
  }
  ctx.putImageData(img, 0, 0);
}

function wheelToChannels(hue, sat, tempPct){
  const [hr, hg, hb] = hsvToRgb(hue, 1, 1);
  const r = Math.round(hr * sat * 100);
  const g = Math.round(hg * sat * 100);
  const b = Math.round(hb * sat * 100);
  const w = 1 - sat;
  const t = tempPct / 100;
  const w45 = Math.round(w * Math.min(1, 2 * (1 - t)) * 100);
  const w65 = Math.round(w * Math.min(1, 2 * t) * 100);
  return { w65, w45, r, g, b };
}

function updateWheelVisual(){
  const box = document.getElementById('wheelBox');
  const dot = document.getElementById('wheelDot');
  const rad = (wheelHue - 90) * Math.PI / 180;
  const r = box.clientWidth / 2;
  const dist = wheelSat * (r - 2);
  const x = r + Math.cos(rad) * dist;
  const y = r + Math.sin(rad) * dist;
  dot.style.left = x + 'px';
  dot.style.top = y + 'px';
  const [rr, gg, bb] = hsvToRgb(wheelHue, wheelSat, 1);
  const cssCol = `rgb(${Math.round(rr*255)},${Math.round(gg*255)},${Math.round(bb*255)})`;
  dot.style.background = cssCol;
  document.getElementById('colorSwatch').style.background = cssCol;
  const k = Math.round(4500 + (whiteTemp / 100) * 2000);
  document.getElementById('lblTemp').textContent = k + 'K';
  document.getElementById('sTemp').value = whiteTemp;
  document.getElementById('colorReadout').textContent = wheelSat < 0.08
    ? `Bianco ${k}K`
    : (wheelSat > 0.85 ? 'Colore puro' : `Misto RGB + Bianco ${k}K`);
}

function syncWheelFromChannels(ch){
  const r = (ch.r || 0) / 100, g = (ch.g || 0) / 100, b = (ch.b || 0) / 100;
  const w65 = (ch.w65 || 0) / 100, w45 = (ch.w45 || 0) / 100;
  const maxRgb = Math.max(r, g, b);
  const minRgb = Math.min(r, g, b);
  const wMax = Math.max(w65, w45);
  if(w65 + w45 > 0.02){
    whiteTemp = Math.round((w65 / (w65 + w45)) * 100);
  }
  if(maxRgb + wMax < 0.01){
    wheelSat = 0;
  } else {
    wheelSat = Math.min(1, maxRgb / (maxRgb + wMax));
    const delta = maxRgb - minRgb;
    if(delta > 0.001){
      let h = 0;
      if(maxRgb === r) h = 60 * (((g - b) / delta) % 6);
      else if(maxRgb === g) h = 60 * (((b - r) / delta) + 2);
      else h = 60 * (((r - g) / delta) + 4);
      wheelHue = (h + 360) % 360;
    }
  }
  updateWheelVisual();
}

function applyWheel(save){
  const ch = wheelToChannels(wheelHue, wheelSat, whiteTemp);
  setSliderValues(ch);
  highlightPreset('');
  updateWheelVisual();
  clearTimeout(sendTimer);
  if(save){
    postForm('/api/manual', { ...ch, preset:'', save:1 })
      .then(() => { dragLock = false; fetchStatus(); });
  } else {
    sendTimer = setTimeout(() => {
      postForm('/api/manual', { ...ch, preset:'', save:0 });
    }, 70);
  }
}

function handleWheelPointer(e, save){
  const box = document.getElementById('wheelBox');
  const rect = box.getBoundingClientRect();
  const r = rect.width / 2;
  const dx = (e.clientX - rect.left) - r;
  const dy = (e.clientY - rect.top) - r;
  const dist = Math.sqrt(dx*dx + dy*dy);
  wheelSat = Math.min(1, dist / r);
  if(wheelSat < 0.05) wheelSat = 0;
  wheelHue = (Math.atan2(dy, dx) * 180 / Math.PI + 90 + 360) % 360;
  applyWheel(save);
}

function initColorWheel(){
  drawColorWheel();
  const box = document.getElementById('wheelBox');
  box.addEventListener('pointerdown', e => {
    wheelDragging = true;
    dragLock = true;
    box.setPointerCapture(e.pointerId);
    handleWheelPointer(e, false);
  });
  box.addEventListener('pointermove', e => {
    if(!wheelDragging) return;
    handleWheelPointer(e, false);
  });
  const endDrag = e => {
    if(!wheelDragging) return;
    wheelDragging = false;
    handleWheelPointer(e, true);
  };
  box.addEventListener('pointerup', endDrag);
  box.addEventListener('pointercancel', endDrag);
}

function centerWhite(){
  dragLock = true;
  wheelSat = 0;
  applyWheel(true);
  toast('Bianco puro selezionato');
}

function onTempInput(val){
  dragLock = true;
  whiteTemp = parseInt(val, 10) || 50;
  applyWheel(false);
}

function onTempSave(val){
  whiteTemp = parseInt(val, 10) || 50;
  applyWheel(true);
}

function toast(msg){
  const t = document.getElementById('toast');
  t.textContent = msg;
  t.classList.add('show');
  clearTimeout(toast._t);
  toast._t = setTimeout(() => t.classList.remove('show'), 2300);
}

function setSchDirty(v){
  schDirty = v;
  const b = document.getElementById('schDirtyBadge');
  if(b) b.style.display = v ? 'inline' : 'none';
}

function showTab(name){
  document.querySelectorAll('.tab').forEach(b => b.classList.toggle('active', b.dataset.tab === name));
  document.querySelectorAll('.pane').forEach(p => p.classList.toggle('active', p.id === 'pane-' + name));
  if(name === 'sch'){
    if(!schDirty) loadSchedule(false);
    else renderChart();
  }
}

function renderPresets(){
  const g = document.getElementById('presetGrid');
  g.innerHTML = PRESETS.map(p => {
    const sum = (p.w65 + p.w45 + p.r + p.g + p.b) || 1;
    return `<button class="preset" data-id="${p.id}" onclick="applyPreset('${p.id}')">
      <div class="pname">${p.name}</div>
      <div class="pdesc">${p.desc}</div>
      <div class="spec">
        <span style="width:${p.w65/sum*100}%;background:var(--c-w65)"></span>
        <span style="width:${p.w45/sum*100}%;background:var(--c-w45)"></span>
        <span style="width:${p.r/sum*100}%;background:var(--c-r)"></span>
        <span style="width:${p.g/sum*100}%;background:var(--c-g)"></span>
        <span style="width:${p.b/sum*100}%;background:var(--c-b)"></span>
      </div>
    </button>`;
  }).join('');
}

function highlightPreset(id){
  document.querySelectorAll('.preset').forEach(el => el.classList.toggle('active', el.dataset.id === id));
}

function getSliderValues(){
  const o = {};
  CH_KEYS.forEach(k => o[k] = parseInt(document.getElementById('s-' + k).value, 10) || 0);
  return o;
}

function setSliderValues(ch){
  CH_KEYS.forEach(k => {
    const v = Math.round(ch[k] || 0);
    document.getElementById('s-' + k).value = v;
    document.getElementById('v-' + k).textContent = v + '%';
  });
}

function postForm(url, params){
  const body = new URLSearchParams(params).toString();
  return fetch(url, {
    method:'POST',
    headers:{'Content-Type':'application/x-www-form-urlencoded'},
    body
  });
}

function applyPreset(id){
  const p = PRESETS.find(x => x.id === id);
  if(!p) return;
  setSliderValues(p);
  syncWheelFromChannels(p);
  highlightPreset(id);
  postForm('/api/manual', { w65:p.w65, w45:p.w45, r:p.r, g:p.g, b:p.b, preset:id, save:1 })
    .then(() => { toast('Preset: ' + p.name); fetchStatus(); });
}

function onChInput(){
  dragLock = true;
  const v = getSliderValues();
  CH_KEYS.forEach(k => document.getElementById('v-' + k).textContent = v[k] + '%');
  syncWheelFromChannels(v);
  highlightPreset('');
  clearTimeout(sendTimer);
  sendTimer = setTimeout(() => {
    postForm('/api/manual', { ...v, preset:'', save:0 });
  }, 80);
}

function onChSave(){
  clearTimeout(sendTimer);
  const v = getSliderValues();
  postForm('/api/manual', { ...v, preset:'', save:1 })
    .then(() => { dragLock = false; fetchStatus(); });
}

function onMasterInput(val){
  dragLock = true;
  document.getElementById('lblMaster').textContent = val + '%';
  clearTimeout(sendTimer);
  sendTimer = setTimeout(() => postForm('/api/settings', { master:val, save:0 }), 80);
}

function onMasterSave(val){
  clearTimeout(sendTimer);
  postForm('/api/settings', { master:val, save:1 })
    .then(() => { dragLock = false; toast('Luminosità globale: ' + val + '%'); });
}

function setMode(m){
  postForm('/api/mode', { mode:m }).then(() => {
    toast('Modalità: ' + (MODE_LABELS[m] || m));
    fetchStatus();
  });
}

function setFan(f){
  postForm('/api/settings', { fan:f, save:1 }).then(() => {
    toast('Ventola: ' + (f === 'auto' ? 'Automatica' : f === 'on' ? 'Sempre Accesa' : 'Spenta'));
    fetchStatus();
  });
}

function syncTimeNow(silent){
  const epoch = Math.floor(Date.now() / 1000);
  postForm('/api/time', { epoch }).then(r => {
    if(r.ok && !silent) toast('Ora sincronizzata!');
    fetchStatus();
  });
}

function fetchStatus(){
  fetch('/api/status?t=' + Date.now(), { cache:'no-store' }).then(r => r.json()).then(s => {
    appStatus = s;
    if(typeof s.schVer === 'number' && s.schVer !== lastSchVer){
      lastSchVer = s.schVer;
      if(!schDirty) loadSchedule(false);
    }
    document.getElementById('hdrClock').textContent = s.time;
    const hm = document.getElementById('hdrMode');
    hm.textContent = MODE_LABELS[s.mode] || s.mode;
    hm.className = 'badge ' + (s.mode === 'auto' ? 'ok' : s.mode === 'off' ? 'warn' : 'accent');

    const hf = document.getElementById('hdrFan');
    hf.textContent = 'Ventola: ' + (s.fanState ? 'ON' : 'OFF');
    hf.className = 'badge ' + (s.fanState ? 'accent' : '');

    const hw = document.getElementById('hdrWifi');
    hw.textContent = s.wifiMode === 'ap' ? ('AP ' + s.ip) : (s.ip);
    hw.className = 'badge ' + (s.wifiMode === 'sta' ? 'ok' : 'warn');

    document.getElementById('wifiInfo').textContent = s.wifiMode === 'ap'
      ? `Modalità Hotspot attiva (${s.ssid}) — IP: ${s.ip}`
      : `Connesso a "${s.ssid}" — IP: ${s.ip} (${s.rssi} dBm)`;
    document.getElementById('fwVer').textContent = s.fw || '1.0.0';

    document.getElementById('timeBanner').classList.toggle('show', !s.timeSynced);
    if(!s.timeSynced && !autoSyncTried){
      autoSyncTried = true;
      syncTimeNow(true);
    }

    document.querySelectorAll('.mode-btn').forEach(b => b.classList.toggle('active', b.dataset.mode === s.mode));
    ['auto','on','off'].forEach(f => document.getElementById('fan-' + f).classList.toggle('active', s.fanMode === f));

    document.getElementById('lblOutHint').textContent = (s.mode === 'manual')
      ? 'Colore manuale attivo'
      : 'Tocca la ruota per passare in Manuale';

    if(!dragLock){
      document.getElementById('sMaster').value = s.masterBrightness;
      document.getElementById('lblMaster').textContent = s.masterBrightness + '%';
      const activeCh = s.mode === 'manual' ? s.manualCh : s.currentCh;
      setSliderValues(activeCh);
      syncWheelFromChannels(activeCh);
      highlightPreset(s.mode === 'manual' ? s.activePreset : '');
    }
    if(document.getElementById('pane-sch').classList.contains('active')) renderChart();
  }).catch(() => {});
}

// =====================================================================
//  FASCE ORARIE + GRAFICO SVG
// =====================================================================
function minToHHMM(m){
  const h = Math.floor(m / 60) % 24;
  const mm = m % 60;
  return String(h).padStart(2,'0') + ':' + String(mm).padStart(2,'0');
}
function hhmmToMin(s){
  const parts = (s || '00:00').split(':');
  const h = Math.min(23, Math.max(0, parseInt(parts[0],10) || 0));
  const m = Math.min(59, Math.max(0, parseInt(parts[1],10) || 0));
  return h * 60 + m;
}
function cleanLabel(s){
  return (s || '').replace(/[;,]/g, ' ').trim().slice(0, 19);
}

function loadSchedule(forceToast){
  fetch('/api/schedule?t=' + Date.now(), { cache:'no-store' }).then(r => r.json()).then(arr => {
    schedule = arr.map(p => ({
      time: minToHHMM(p.min),
      label: p.label || '',
      w65: p.w65, w45: p.w45, r: p.r, g: p.g, b: p.b
    }));
    setSchDirty(false);
    renderSchedule();
    if(forceToast) toast('Fasce ricaricate dall\'ESP32');
  });
}

function sortLocalSchedule(){
  schedule.sort((a,b) => hhmmToMin(a.time) - hhmmToMin(b.time));
}

function renderSchedule(){
  sortLocalSchedule();
  const list = document.getElementById('schList');
  const presetOpts = `<option value="">Applica preset...</option>` +
    PRESETS.map(p => `<option value="${p.id}">${p.name}</option>`).join('');
  list.innerHTML = schedule.map((p, idx) => `
    <div class="sch-item">
      <div class="sch-top">
        <input type="time" value="${p.time}" onchange="updSch(${idx},'time',this.value)">
        <input type="text" value="${p.label.replace(/"/g,'&quot;')}" maxlength="19" placeholder="Nome fascia" oninput="updSch(${idx},'label',this.value)">
        <select onchange="applyPresetToRow(${idx},this.value);this.value='';">${presetOpts}</select>
        <button class="btn sm" title="Copia valori manuali" onclick="copyManualToRow(${idx})">Da Manuale</button>
        ${schedule.length > 2 ? `<button class="btn sm danger" onclick="delSch(${idx})">&times;</button>` : ''}
      </div>
      <div class="sch-chs">
        ${CH_KEYS.map(k => `
          <div class="sch-ch">
            <label style="color:${CH_COLORS[k]}">${CH_NAMES[k]} %</label>
            <input type="number" min="0" max="100" value="${p[k]}" onchange="updSch(${idx},'${k}',this.value)">
          </div>`).join('')}
      </div>
    </div>`).join('');
  renderChart();
}

function updSch(idx, field, val){
  setSchDirty(true);
  if(field === 'time'){
    schedule[idx].time = val || '00:00';
    renderSchedule();
    return;
  }
  if(field === 'label'){
    schedule[idx].label = cleanLabel(val);
    return;
  }
  const n = Math.min(100, Math.max(0, parseInt(val,10) || 0));
  schedule[idx][field] = n;
  renderChart();
}

function copyManualToRow(idx){
  const v = (appStatus && appStatus.manualCh) ? appStatus.manualCh : getSliderValues();
  CH_KEYS.forEach(k => schedule[idx][k] = Math.round(v[k] || 0));
  setSchDirty(true);
  renderSchedule();
  toast('Valori manuali copiati nella fascia');
}

function applyPresetToRow(idx, id){
  const p = PRESETS.find(x => x.id === id);
  if(!p) return;
  CH_KEYS.forEach(k => schedule[idx][k] = p[k]);
  setSchDirty(true);
  renderSchedule();
}

function addSchedulePoint(){
  if(schedule.length >= 10){ toast('Massimo 10 fasce orarie'); return; }
  schedule.push({ time:'12:00', label:'Nuova Fascia', w65:60, w45:50, r:40, g:25, b:35 });
  setSchDirty(true);
  renderSchedule();
}

function delSch(idx){
  if(schedule.length <= 2){ toast('Servono almeno 2 fasce'); return; }
  schedule.splice(idx, 1);
  setSchDirty(true);
  renderSchedule();
}

function saveSchedule(){
  sortLocalSchedule();
  const points = schedule.map(p =>
    `${p.time},${p.w65},${p.w45},${p.r},${p.g},${p.b},${cleanLabel(p.label)}`
  ).join(';');
  postForm('/api/schedule', { points }).then(r => {
    if(r.ok){ toast('Programma salvato sull\'ESP32!'); loadSchedule(false); }
    else toast('Errore nel salvataggio');
  });
}

function resetSchedule(){
  if(!confirm('Ripristinare le fasce orarie predefinite?')) return;
  postForm('/api/schedule/default', {}).then(() => {
    toast('Programma predefinito ripristinato');
    loadSchedule(false);
  });
}

function renderChart(){
  const svg = document.getElementById('schChart');
  const W = 640, H = 210, padL = 32, padR = 12, padT = 14, padB = 26;
  const cw = W - padL - padR, ch = H - padT - padB;
  const xOf = m => padL + (m / 1440) * cw;
  const yOf = v => padT + (1 - v / 100) * ch;

  let out = '';
  // Griglia orizzontale
  [0,25,50,75,100].forEach(v => {
    const y = yOf(v);
    out += `<line x1="${padL}" y1="${y}" x2="${W-padR}" y2="${y}" stroke="#143247" stroke-width="1"/>`;
    out += `<text x="${padL-6}" y="${y+4}" text-anchor="end" font-size="10" fill="#7da3b8">${v}%</text>`;
  });
  // Griglia verticale (ore)
  [0,3,6,9,12,15,18,21,24].forEach(h => {
    const x = xOf(h * 60);
    out += `<line x1="${x}" y1="${padT}" x2="${x}" y2="${H-padB}" stroke="#143247" stroke-width="1"/>`;
    out += `<text x="${x}" y="${H-8}" text-anchor="middle" font-size="10" fill="#7da3b8">${String(h).padStart(2,'0')}</text>`;
  });

  if(schedule.length > 0){
    const pts = schedule.map(p => ({ ...p, min: hhmmToMin(p.time) })).sort((a,b) => a.min - b.min);
    const first = pts[0], last = pts[pts.length - 1];
    // Interpolazione wrap-around a mezzanotte per chiudere la curva 00:00 -> 24:00
    const span = (1440 - last.min) + first.min;
    const f0 = span > 0 ? (1440 - last.min) / span : 0;

    CH_KEYS.forEach(k => {
      const yEdge = yOf(last[k] + (first[k] - last[k]) * f0);
      let d = `M ${xOf(0).toFixed(1)} ${yEdge.toFixed(1)}`;
      pts.forEach(p => { d += ` L ${xOf(p.min).toFixed(1)} ${yOf(p[k]).toFixed(1)}`; });
      d += ` L ${xOf(1440).toFixed(1)} ${yEdge.toFixed(1)}`;
      out += `<path d="${d}" fill="none" stroke="${CH_COLORS[k]}" stroke-width="2.2" stroke-linejoin="round" opacity="0.92"/>`;
    });
  }

  // Linea ora attuale (o minuto anteprima)
  let markerMin = -1;
  if(appStatus){
    if(appStatus.mode === 'preview') markerMin = appStatus.previewMinute;
    else if(appStatus.currentMinute >= 0) markerMin = appStatus.currentMinute;
  }
  if(markerMin >= 0){
    const mx = xOf(markerMin);
    out += `<line x1="${mx}" y1="${padT}" x2="${mx}" y2="${H-padB}" stroke="#ffffff" stroke-width="1.8" stroke-dasharray="4 3"/>`;
    out += `<circle cx="${mx}" cy="${padT}" r="3.5" fill="#22d3ee"/>`;
  }
  svg.innerHTML = out;
}

// =====================================================================
//  WIFI, OTA, SISTEMA
// =====================================================================
function scanWifi(){
  const box = document.getElementById('wifiList');
  box.innerHTML = '<div class="sub">Scansione in corso...</div>';
  fetch('/api/scan').then(r => r.json()).then(list => {
    if(!list.length){ box.innerHTML = '<div class="sub">Nessuna rete trovata.</div>'; return; }
    box.innerHTML = list.map(n => `
      <div class="wifi-item" onclick="document.getElementById('wifiSsid').value=this.dataset.ssid" data-ssid="${n.ssid.replace(/"/g,'&quot;')}">
        <span>${n.enc ? '&#128274; ' : ''}${n.ssid}</span>
        <span style="color:var(--muted);font-size:.8rem">${n.rssi} dBm</span>
      </div>`).join('');
  }).catch(() => { box.innerHTML = '<div class="sub">Errore durante la scansione.</div>'; });
}

function saveWifi(){
  const ssid = document.getElementById('wifiSsid').value.trim();
  const pass = document.getElementById('wifiPass').value;
  if(!ssid){ toast('Inserisci un nome rete (SSID)'); return; }
  postForm('/api/wifi', { ssid, pass }).then(() => {
    toast('WiFi salvato! Riavvio in corso...');
  });
}

function uploadOta(){
  const f = document.getElementById('otaFile').files[0];
  if(!f){ toast('Seleziona prima un file .bin'); return; }
  const prog = document.getElementById('otaProg');
  const bar = document.getElementById('otaBar');
  prog.classList.add('show');
  bar.style.width = '0%';
  const fd = new FormData();
  fd.append('update', f);
  const xhr = new XMLHttpRequest();
  xhr.open('POST', '/update', true);
  xhr.upload.onprogress = e => {
    if(e.lengthComputable) bar.style.width = Math.round(e.loaded / e.total * 100) + '%';
  };
  xhr.onload = () => {
    if(xhr.status === 200){ toast('Aggiornamento riuscito! Riavvio...'); bar.style.width = '100%'; }
    else toast('Errore aggiornamento OTA');
  };
  xhr.onerror = () => toast('Connessione interrotta durante OTA');
  xhr.send(fd);
}

function rebootEsp(){
  if(!confirm('Riavviare la lampada?')) return;
  postForm('/api/reboot', {}).then(() => toast('Riavvio in corso...'));
}

function factoryReset(){
  if(!confirm('ATTENZIONE: cancellare tutte le impostazioni, fasce orarie e WiFi?')) return;
  postForm('/api/factory-reset', {}).then(() => toast('Ripristino eseguito! Riavvio...'));
}

document.addEventListener('visibilitychange', () => {
  if(!document.hidden){
    fetchStatus();
    if(!schDirty) loadSchedule(false);
  }
});

initColorWheel();
renderPresets();
loadSchedule(false);
fetchStatus();
setInterval(fetchStatus, 1000);
</script>
</body>
</html>
)rawliteral";

#endif // AQUALIGHT_WEB_UI_H

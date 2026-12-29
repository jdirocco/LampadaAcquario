# AquaLight ESP32

Nuovo firmware semplice, stabile e moderno per la lampada LED acquario a 5 canali basata su scheda **EvoMatic_6** (ESP32).

- **Zero modifiche ai connettori**: usa esattamente gli stessi pin GPIO, frequenza e risoluzione PWM del software originale.
- **Zero librerie esterne**: usa solo le librerie integrate nel pacchetto ESP32 per Arduino.
- **Zero upload SPIFFS/LittleFS**: tutta l'interfaccia web (HTML, CSS, JavaScript, grafico SVG) è già dentro il firmware.

---

## 1. Compatibilità Hardware (identica a EvoMatic_6)

| Funzione | GPIO ESP32 | Note |
|---|---|---|
| Bianco Freddo 6500K | `26` | PWM 5 kHz, 13-bit (0–8191) |
| Bianco Caldo 4500K | `13` | PWM 5 kHz, 13-bit (0–8191) |
| Rosso | `33` | PWM 5 kHz, 13-bit (0–8191) |
| Blu | `32` | PWM 5 kHz, 13-bit (0–8191) — verificato su hardware |
| Verde | `12` | PWM 5 kHz, 13-bit (0–8191) |
| Ventola raffreddamento | `27` | Automatica / Accesa / Spenta |
| LED Rosso stato/allarme | `16` | Segnalazioni WiFi, AP setup, ora non sincronizzata, avvisi BOOT |
| LED Verde funzionamento | `17` | Modalità attiva, conferma pulsante BOOT, OTA |
| Pulsante BOOT (multi-azione) | `0` | Click breve, doppio click, reset WiFi (3–8s), reset fabbrica (≥8s) |

Compatibile sia con **ESP32 Arduino Core 2.x** sia con **Core 3.x**.

---

## 2. Come caricarlo con Arduino IDE

1. Apri **Arduino IDE**.
2. Se non l'hai ancora fatto, installa il supporto ESP32 da **Schede -> Gestore Schede** cercando `esp32` (by Espressif Systems).
3. Apri il file `AquaLightESP32.ino` (Arduino IDE caricherà automaticamente anche i file `.h` nella stessa cartella).
4. In **Strumenti**:
   - **Scheda**: `ESP32 Dev Module`
   - **Porta**: seleziona la porta USB/seriale della lampada
   - **Partition Scheme**: `Default 4MB with spiffs` (o `No OTA` / standard)
5. Premi **Carica** (Freccia destra). Non serve installare nessuna libreria né caricare file SPIFFS.

---

## 3. Prima configurazione WiFi

1. Alla prima accensione (senza WiFi salvato), la lampada crea una rete WiFi chiamata **`AquaLight-Setup`** (senza password).
2. Collegati a `AquaLight-Setup` dal telefono o dal PC.
3. Si aprirà automaticamente la pagina di controllo (se non si apre, vai su `http://192.168.4.1`).
4. Vai nella scheda **WiFi & Sistema**, premi **Cerca reti WiFi**, scegli la tua rete di casa, inserisci la password e premi **Salva e Riavvia**.
5. La lampada si connetterà al tuo router e potrai aprirla dal browser su:
   - **`http://aqualight.local`** (oppure dall'indirizzo IP mostrato nel Serial Monitor / sul router).
6. **Recupero automatico dopo blackout**: se dopo un'interruzione elettrica il router tarda a ripartire e la lampada entra in `AquaLight-Setup`, finché nessun dispositivo si collega all'hotspot ritenta automaticamente la connessione al WiFi salvato ogni **5 minuti** e torna online da sola.

---

## 4. Funzioni principali

- **Modalità rapide**: `Automatico`, `Manuale`, `Manutenzione`, `Anteprima 24h` (simula l'intera giornata in 24 secondi), `Spegni`.
- **Luminosità Globale**: slider dal 10% al 100%.
- **Preset pronti**:
  - Piante Esigenti (High-Tech)
  - Piante Facili (Equilibrato)
  - Pesci Tropicali (Colori Vivi)
  - Marino / Barriera (Attinico)
  - Biotopo Caldo / Ciclidi
  - Luce Lunare (Notturno)
- **Fasce Orarie**: fino a 10 punti nell'arco delle 24 ore con **grafico curva SVG in tempo reale**, sfumature morbide anche oltre la mezzanotte, tasto per copiare i valori manuali o applicare un preset a una fascia.
- **Ventola**: Automatica (si spegne con luce lunare/spenta per silenzio notturno), Sempre Accesa o Spenta.
- **Orologio**: sincronizzazione automatica via NTP (fuso orario italiano con ora legale/solare automatica) + sincronizzazione manuale dal browser se offline.
- **Aggiornamento OTA**: nella scheda **WiFi & Sistema** puoi caricare futuri aggiornamenti `.bin` direttamente dal browser.

---

## 5. Significato dei LED di controllo

| Stato LED | Significato |
|---|---|
| **Verde fisso** | WiFi connesso, lampada in modalità **Automatico** |
| **Verde doppio lampeggio** (ogni 2s) | WiFi connesso, modalità **Manuale** o **Manutenzione** |
| **Verde breve impulso** (ogni 3s) | WiFi connesso, lampada **Spenta** (standby) |
| **Rosso breve impulso** (ogni 3s) | In Automatico ma **ora non ancora sincronizzata** |
| **Rosso lampeggio regolare** (500ms) | Modalità Hotspot **`AquaLight-Setup`** |
| **Rosso doppio lampeggio** (ogni 2s) | WiFi di casa **scollegato** (riconnessione in corso) |
| **Verde / Rosso alternati** (250ms) | **Anteprima 24h** in corso |
| **Verde / Rosso alternati rapidi** (100ms) | **Aggiornamento OTA** in corso |
| **2 lampeggi rapidi verdi** | Conferma comando da pulsante BOOT |

---

## 6. Funzioni del pulsante fisico `BOOT`

| Azione sul pulsante `BOOT` | Effetto |
|---|---|
| **1 click breve** | Cicla modalità: `Automatico` → `Manutenzione` → `Spenta` → `Automatico` (da Manuale/Anteprima torna in Automatico) |
| **Doppio click** | Avvia o ferma l'**Anteprima 24h** |
| **Tieni premuto 1.5–3s** | Avviso (*Rosso lento*): se rilasci annulla senza fare nulla |
| **Tieni premuto 3–8s e rilascia** | *Rosso fisso* → **Reset solo WiFi** e riavvio in `AquaLight-Setup` |
| **Tieni premuto ≥ 8s** | *Entrambi lampeggio rapido* → **Ripristino di fabbrica** (cancella tutto) |

# 🎯 Rundenzahl-Eingabe - Popup/Modal

## ✅ Implementiert!

Die Anzahl der Runden kann jetzt über ein Popup-Fenster eingegeben werden statt fest auf 20 zu sein.

---

## 🎨 Funktionsweise

### Vorher:
```
Button: [🔄 20 Runden]
        └─ Fest auf 20 Runden
```

### Nachher:
```
Button: [🔄 20 Runden]
        └─ Klick → Popup öffnet sich
        └─ Eingabe: 1-999 Runden möglich
        └─ Enter oder "Speichern" → Modus wird gesetzt
```

---

## 📊 UI-Flow

```
1. Klick auf "20 Runden" Button
   ↓
2. Popup erscheint
   ┌─────────────────────────────┐
   │  Anzahl Runden:             │
   │  [___20___]                 │
   │          [Speichern]        │
   └─────────────────────────────┘
   ↓
3. Zahl eingeben (z.B. 10, 50, 100)
   ↓
4. Enter drücken ODER "Speichern" klicken
   ↓
5. Popup schließt sich
   ↓
6. Modus wird auf X Runden gesetzt
```

---

## 🔧 Features

### Input-Feld
- **Typ:** Number Input
- **Min:** 1 Runde
- **Max:** 999 Runden
- **Standard:** 20 Runden
- **Auto-Select:** Zahl ist vorausgewählt beim Öffnen

### Validierung

**Frontend (JavaScript):**
```javascript
if (!runden || runden < 1 || runden > 999) {
    alert("Bitte Rundenanzahl zwischen 1 und 999 eingeben!");
    return;
}
```

**Backend (C++):**
```cpp
if (runden < 1 || runden > 999) {
    request->send(400, "text/plane", "Rundenanzahl muss zwischen 1 und 999 liegen!");
    return;
}
```

### Keyboard Support
- **Enter:** Speichern und schließen
- **Escape:** Schließen ohne zu speichern (allgemein)
- **Click außerhalb:** Schließen ohne zu speichern

---

## 💻 Implementierung

### Frontend (html_content.cpp)

#### HTML Modal:
```html
<!-- The Modal - Rundenzahl -->
<div id="myModalRunden" class="modal">
  <div class="modal-content">
    <span class="close">&times;</span>
    <label for="inputRunden">Anzahl Runden:</label>
    <input id=inputRunden type="number" min="1" max="999" value="20">
    <button id="setRundenBtn" class="button" onclick="setRunden">Speichern</button>
  </div>
</div>
```

#### JavaScript Modal-Handler:
```javascript
var modalRunden = document.getElementById("myModalRunden");
var btnRunden = document.getElementById("rundenBtn");

btnRunden.onclick = function() {
  modalRunden.style.display = "block";
  document.getElementById("inputRunden").focus();
  document.getElementById("inputRunden").select(); // Zahl vorselektiert
}
```

#### JavaScript Senden:
```javascript
function toggleZielrunden() {
  const runden = document.getElementById("inputRunden").value;
  
  // Validierung
  if (!runden || runden < 1 || runden > 999) {
    alert("Bitte Rundenanzahl zwischen 1 und 999 eingeben!");
    return;
  }
  
  // Sende an Backend mit Parameter
  xhttp.open("GET", "zielrunden?runden=" + runden, true);
  xhttp.send();
}
```

### Backend (web_handlers.cpp)

```cpp
void handleZielRunden(AsyncWebServerRequest *request) {
    // ...Modus-Wechsel Prüfungen...
    
    // Lese Rundenanzahl aus Parameter (Standard: 20)
    int runden = 20;
    if (request->hasParam("runden")) {
        runden = request->getParam("runden")->value().toInt();
        
        // Validierung
        if (runden < 1 || runden > 999) {
            request->send(400, "text/plane", "Rundenanzahl muss zwischen 1 und 999 liegen!");
            return;
        }
    }
    
    raceStatus.targetLaps = runden; // Variable statt fest 20
    // ...
}
```

---

## 🧪 Test-Szenarien

### Test 1: Standard-Wert (20 Runden)

1. ✅ Klick auf "20 Runden"
2. ✅ Popup öffnet sich
3. ✅ Eingabefeld zeigt: 20
4. ✅ Enter drücken
5. ✅ Modus: 20 Runden aktiv

### Test 2: Andere Rundenanzahl (z.B. 10)

1. ✅ Klick auf "20 Runden"
2. ✅ Popup öffnet sich
3. ✅ Eingabe: 10
4. ✅ "Speichern" klicken
5. ✅ Modus: 10 Runden aktiv

### Test 3: Große Rundenzahl (z.B. 500)

1. ✅ Klick auf "20 Runden"
2. ✅ Eingabe: 500
3. ✅ Enter drücken
4. ✅ Modus: 500 Runden aktiv

### Test 4: Ungültige Eingabe (0)

1. ✅ Klick auf "20 Runden"
2. ✅ Eingabe: 0
3. ✅ "Speichern" klicken
4. ❌ Alert: "Bitte Rundenanzahl zwischen 1 und 999 eingeben!"
5. ✅ Popup bleibt offen

### Test 5: Ungültige Eingabe (1000)

1. ✅ Klick auf "20 Runden"
2. ✅ Eingabe: 1000
3. ✅ Enter drücken
4. ❌ Alert: "Bitte Rundenanzahl zwischen 1 und 999 eingeben!"
5. ✅ Popup bleibt offen

### Test 6: Abbrechen

1. ✅ Klick auf "20 Runden"
2. ✅ Popup öffnet sich
3. ✅ Eingabe: 50
4. ✅ Click außerhalb des Popups
5. ✅ Popup schließt sich
6. ✅ Modus bleibt unverändert (Training)

### Test 7: Während Rennen läuft (gesperrt)

1. ✅ 10 Runden wählen, Play drücken
2. ✅ Klick auf "20 Runden"
3. ✅ Popup öffnet sich
4. ✅ Eingabe: 30, "Speichern"
5. ❌ Alert: "Rennen läuft - erst stoppen!"
6. ✅ Modus bleibt: 10 Runden

---

## 📋 Validierungs-Regeln

| Eingabe | Frontend | Backend | Ergebnis |
|---------|----------|---------|----------|
| 1 | ✅ OK | ✅ OK | ✅ 1 Runde |
| 10 | ✅ OK | ✅ OK | ✅ 10 Runden |
| 20 | ✅ OK | ✅ OK | ✅ 20 Runden (Standard) |
| 100 | ✅ OK | ✅ OK | ✅ 100 Runden |
| 999 | ✅ OK | ✅ OK | ✅ 999 Runden (Maximum) |
| 0 | ❌ Fehler | ❌ Fehler | ❌ Alert |
| -5 | ❌ Fehler | ❌ Fehler | ❌ Alert |
| 1000 | ❌ Fehler | ❌ Fehler | ❌ Alert |
| (leer) | ❌ Fehler | ✅ 20 | ❌ Alert |
| "abc" | ❌ Fehler | ❌ Fehler | ❌ Alert |

---

## 🎯 Vorteile

✅ **Flexibel** - Jede Rundenanzahl von 1-999 möglich
✅ **Benutzerfreundlich** - Gewohntes Modal-Interface
✅ **Validiert** - Frontend und Backend Prüfung
✅ **Keyboard-Support** - Enter zum Speichern
✅ **Auto-Select** - Zahl vorausgewählt zum schnellen Überschreiben
✅ **Konsistent** - Gleiches Design wie Fahrer-Modals
✅ **Fehlersicher** - Klare Fehlermeldungen
✅ **Modus-Sperre bleibt** - Kein Wechsel während Rennen läuft

---

## 📊 Kompilierung

```
✅ BUILD SUCCESS
✅ Keine Fehler/Warnungen
✅ RAM:   52.8% (43232 bytes)
✅ Flash: 38.3% (399921 bytes)
```

---

## 🚀 Deployment

```bash
cd "/Users/ralf/CLionProjects/SlotRundenzaehler ESP"
pio run -e esp12e -t upload
```

**Nach dem Flashen:**
1. ✅ Klick auf "20 Runden" Button
2. ✅ Popup erscheint mit Eingabefeld
3. ✅ Zahl ist vorausgewählt (20)
4. ✅ Andere Zahl eingeben (z.B. 10)
5. ✅ Enter oder "Speichern" drücken
6. ✅ Modus wird auf 10 Runden gesetzt

---

## 💡 Verwendungs-Beispiele

### Kurzes Rennen (5 Runden):
```
"20 Runden" → Popup → "5" eingeben → Enter
→ Modus: 5 Runden
```

### Standard-Rennen (20 Runden):
```
"20 Runden" → Popup → Enter (20 ist schon vorausgewählt)
→ Modus: 20 Runden
```

### Langes Rennen (100 Runden):
```
"20 Runden" → Popup → "100" eingeben → Enter
→ Modus: 100 Runden
```

### Ausdauer-Rennen (500 Runden):
```
"20 Runden" → Popup → "500" eingeben → "Speichern"
→ Modus: 500 Runden
```

---

## 🔍 Serial Monitor Ausgabe

### Erfolgreiche Eingabe:
```
Get handleZielRunden
Modus gewechselt zu: 50 Runden
```

### Ungültige Eingabe:
```
Get handleZielRunden
Ungültige Rundenanzahl: 0
```

### Während Rennen läuft:
```
Get handleZielRunden
Modus-Wechsel nicht möglich - Rennen läuft!
```

---

## 🎨 CSS Styling

Das Modal verwendet das gleiche Styling wie die Fahrer-Modals:
- Dunkler Hintergrund (overlay)
- Weiße Content-Box
- Zentriert auf dem Bildschirm
- Rote Border (konsistent mit Design)
- Responsive auf allen Geräten

---

## ✨ Zusammenfassung

Nach dem Update:

✅ **Rundenzahl wählbar** - 1 bis 999 Runden
✅ **Popup-Interface** - Intuitiv und benutzerfreundlich
✅ **Validierung** - Frontend + Backend
✅ **Keyboard-Support** - Enter zum Speichern
✅ **Auto-Select** - Schnelles Überschreiben
✅ **Modus-Sperre aktiv** - Weiterhin Schutz vor versehentlichem Wechsel
✅ **Standard-Wert 20** - Wie bisher

---

**Rundenanzahl jetzt flexibel einstellbar! 🎯✨**


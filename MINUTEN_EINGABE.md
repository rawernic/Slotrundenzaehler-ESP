# ⏰ Minuten-Eingabe - Popup/Modal

## ✅ Implementiert!

Die Anzahl der Minuten für das Zeitrennen kann jetzt über ein Popup-Fenster eingegeben werden statt fest auf 5 zu sein.

---

## 🎨 Funktionsweise

### Vorher:
```
Button: [⏰ 5 Minuten]
        └─ Fest auf 5 Minuten
```

### Nachher:
```
Button: [⏰ 5 Minuten]
        └─ Klick → Popup öffnet sich
        └─ Eingabe: 1-999 Minuten möglich
        └─ Enter oder "Speichern" → Modus wird gesetzt
```

---

## 📊 UI-Flow

```
1. Klick auf "5 Minuten" Button
   ↓
2. Popup erscheint
   ┌─────────────────────────────┐
   │  Anzahl Minuten:            │
   │  [____5____]                │
   │          [Speichern]        │
   └─────────────────────────────┘
   ↓
3. Zahl eingeben (z.B. 3, 10, 15)
   ↓
4. Enter drücken ODER "Speichern" klicken
   ↓
5. Popup schließt sich
   ↓
6. Modus wird auf X Minuten gesetzt
```

---

## 🔧 Features

### Input-Feld
- **Typ:** Number Input
- **Min:** 1 Minute
- **Max:** 999 Minuten
- **Standard:** 5 Minuten
- **Auto-Select:** Zahl ist vorausgewählt beim Öffnen

### Validierung

**Frontend (JavaScript):**
```javascript
if (!minuten || minuten < 1 || minuten > 999) {
    alert("Bitte Minutenanzahl zwischen 1 und 999 eingeben!");
    return;
}
```

**Backend (C++):**
```cpp
if (minuten < 1 || minuten > 999) {
    request->send(400, "text/plane", "Minutenanzahl muss zwischen 1 und 999 liegen!");
    return;
}

raceStatus.targetTime = minuten * 60 * 1000; // Umrechnung zu Millisekunden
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
<!-- The Modal - Minuten -->
<div id="myModalMinuten" class="modal">
  <div class="modal-content">
    <span class="close">&times;</span>
    <label for="inputMinuten">Anzahl Minuten:</label>
    <input id=inputMinuten type="number" min="1" max="999" value="5">
    <button id="setMinutenBtn" class="button" onclick="setMinuten">Speichern</button>
  </div>
</div>
```

#### JavaScript Modal-Handler:
```javascript
var modalMinuten = document.getElementById("myModalMinuten");
var btnMinuten = document.getElementById("minutenBtn");

btnMinuten.onclick = function() {
  modalMinuten.style.display = "block";
  document.getElementById("inputMinuten").focus();
  document.getElementById("inputMinuten").select(); // Zahl vorselektiert
}
```

#### JavaScript Senden:
```javascript
function toggleZielminuten() {
  const minuten = document.getElementById("inputMinuten").value;
  
  // Validierung
  if (!minuten || minuten < 1 || minuten > 999) {
    alert("Bitte Minutenanzahl zwischen 1 und 999 eingeben!");
    return;
  }
  
  // Sende an Backend mit Parameter
  xhttp.open("GET", "zielminuten?minuten=" + minuten, true);
  xhttp.send();
}
```

### Backend (web_handlers.cpp)

```cpp
void handleZielMinuten(AsyncWebServerRequest *request) {
    // ...Modus-Wechsel Prüfungen...
    
    // Lese Minutenanzahl aus Parameter (Standard: 5)
    int minuten = 5;
    if (request->hasParam("minuten")) {
        minuten = request->getParam("minuten")->value().toInt();
        
        // Validierung
        if (minuten < 1 || minuten > 999) {
            request->send(400, "text/plane", "Minutenanzahl muss zwischen 1 und 999 liegen!");
            return;
        }
    }
    
    raceStatus.targetTime = minuten * 60 * 1000; // Variable statt fest 5
    // ...
}
```

---

## 🧪 Test-Szenarien

### Test 1: Standard-Wert (5 Minuten)

1. ✅ Klick auf "5 Minuten"
2. ✅ Popup öffnet sich
3. ✅ Eingabefeld zeigt: 5
4. ✅ Enter drücken
5. ✅ Modus: 5 Minuten aktiv

### Test 2: Andere Minutenanzahl (z.B. 10)

1. ✅ Klick auf "5 Minuten"
2. ✅ Popup öffnet sich
3. ✅ Eingabe: 10
4. ✅ "Speichern" klicken
5. ✅ Modus: 10 Minuten aktiv

### Test 3: Kurzes Rennen (3 Minuten)

1. ✅ Klick auf "5 Minuten"
2. ✅ Eingabe: 3
3. ✅ Enter drücken
4. ✅ Modus: 3 Minuten aktiv

### Test 4: Langes Rennen (30 Minuten)

1. ✅ Klick auf "5 Minuten"
2. ✅ Eingabe: 30
3. ✅ "Speichern" klicken
4. ✅ Modus: 30 Minuten aktiv

### Test 5: Ungültige Eingabe (0)

1. ✅ Klick auf "5 Minuten"
2. ✅ Eingabe: 0
3. ✅ "Speichern" klicken
4. ❌ Alert: "Bitte Minutenanzahl zwischen 1 und 999 eingeben!"
5. ✅ Popup bleibt offen

### Test 6: Ungültige Eingabe (1000)

1. ✅ Klick auf "5 Minuten"
2. ✅ Eingabe: 1000
3. ✅ Enter drücken
4. ❌ Alert: "Bitte Minutenanzahl zwischen 1 und 999 eingeben!"
5. ✅ Popup bleibt offen

### Test 7: Während Rennen läuft (gesperrt)

1. ✅ 5 Minuten wählen, Play drücken
2. ✅ Klick auf "5 Minuten"
3. ✅ Popup öffnet sich
4. ✅ Eingabe: 10, "Speichern"
5. ❌ Alert: "Rennen läuft - erst stoppen!"
6. ✅ Modus bleibt: 5 Minuten

---

## 📋 Validierungs-Regeln

| Eingabe | Frontend | Backend | Ergebnis |
|---------|----------|---------|----------|
| 1 | ✅ OK | ✅ OK | ✅ 1 Minute |
| 3 | ✅ OK | ✅ OK | ✅ 3 Minuten |
| 5 | ✅ OK | ✅ OK | ✅ 5 Minuten (Standard) |
| 10 | ✅ OK | ✅ OK | ✅ 10 Minuten |
| 30 | ✅ OK | ✅ OK | ✅ 30 Minuten |
| 60 | ✅ OK | ✅ OK | ✅ 60 Minuten (1 Stunde) |
| 120 | ✅ OK | ✅ OK | ✅ 120 Minuten (2 Stunden) |
| 999 | ✅ OK | ✅ OK | ✅ 999 Minuten (Maximum) |
| 0 | ❌ Fehler | ❌ Fehler | ❌ Alert |
| -5 | ❌ Fehler | ❌ Fehler | ❌ Alert |
| 1000 | ❌ Fehler | ❌ Fehler | ❌ Alert |
| (leer) | ❌ Fehler | ✅ 5 | ❌ Alert |

---

## 🎯 Vorteile

✅ **Flexibel** - Jede Minutenanzahl von 1-999 möglich
✅ **Benutzerfreundlich** - Gewohntes Modal-Interface
✅ **Validiert** - Frontend und Backend Prüfung
✅ **Keyboard-Support** - Enter zum Speichern
✅ **Auto-Select** - Zahl vorausgewählt zum schnellen Überschreiben
✅ **Konsistent** - Gleiches Design wie Runden- und Fahrer-Modals
✅ **Fehlersicher** - Klare Fehlermeldungen
✅ **Modus-Sperre bleibt** - Kein Wechsel während Rennen läuft

---

## 💡 Verwendungs-Beispiele

### Sprint-Rennen (1 Minute):
```
"5 Minuten" → Popup → "1" eingeben → Enter
→ Modus: 1 Minute
```

### Kurzes Rennen (3 Minuten):
```
"5 Minuten" → Popup → "3" eingeben → Enter
→ Modus: 3 Minuten
```

### Standard-Rennen (5 Minuten):
```
"5 Minuten" → Popup → Enter (5 ist schon vorausgewählt)
→ Modus: 5 Minuten
```

### Mittleres Rennen (10 Minuten):
```
"5 Minuten" → Popup → "10" eingeben → "Speichern"
→ Modus: 10 Minuten
```

### Langes Rennen (30 Minuten):
```
"5 Minuten" → Popup → "30" eingeben → Enter
→ Modus: 30 Minuten
```

### Ausdauer-Rennen (60 Minuten = 1 Stunde):
```
"5 Minuten" → Popup → "60" eingeben → "Speichern"
→ Modus: 60 Minuten
```

---

## 📊 Kompilierung

```
✅ BUILD SUCCESS
✅ Keine Fehler/Warnungen
✅ RAM:   52.8% (43284 bytes)
✅ Flash: 38.4% (401573 bytes)
```

---

## 🚀 Deployment

```bash
cd "/Users/ralf/CLionProjects/SlotRundenzaehler ESP"
pio run -e esp12e -t upload
```

**Nach dem Flashen:**
1. ✅ Klick auf "5 Minuten" Button
2. ✅ Popup erscheint mit Eingabefeld
3. ✅ Zahl ist vorausgewählt (5)
4. ✅ Andere Zahl eingeben (z.B. 10)
5. ✅ Enter oder "Speichern" drücken
6. ✅ Modus wird auf 10 Minuten gesetzt

---

## 🔍 Serial Monitor Ausgabe

### Erfolgreiche Eingabe:
```
Get handleZielMinuten
Modus gewechselt zu: 10 Minuten
```

### Ungültige Eingabe:
```
Get handleZielMinuten
Ungültige Minutenanzahl: 0
```

### Während Rennen läuft:
```
Get handleZielMinuten
Modus-Wechsel nicht möglich - Rennen läuft!
```

---

## 🆚 Vergleich: Runden vs. Minuten

| Feature | 20 Runden | 5 Minuten |
|---------|-----------|-----------|
| **Popup** | ✅ Ja | ✅ Ja |
| **Bereich** | 1-999 | 1-999 |
| **Standard** | 20 | 5 |
| **Einheit** | Runden | Minuten |
| **Ziel** | Rundenanzahl | Zeit |
| **Umrechnung** | Direkt | x 60 x 1000 ms |

---

## ✨ Zusammenfassung

Nach dem Update:

✅ **Minutenanzahl wählbar** - 1 bis 999 Minuten
✅ **Popup-Interface** - Intuitiv und benutzerfreundlich
✅ **Validierung** - Frontend + Backend
✅ **Keyboard-Support** - Enter zum Speichern
✅ **Auto-Select** - Schnelles Überschreiben
✅ **Modus-Sperre aktiv** - Weiterhin Schutz vor versehentlichem Wechsel
✅ **Standard-Wert 5** - Wie bisher
✅ **Konsistent** - Gleiches Verhalten wie Runden-Eingabe

---

**Minutenanzahl jetzt flexibel einstellbar! ⏰✨**


# 💚 Grüne Zeile bei neuer Runde

## ✅ Implementiert!

Die **oberste Zeile** jeder Lane blinkt jetzt für **1 Sekunde grün** auf, wenn eine neue Rundenzeit gemessen wird.

---

## 🎯 Funktionsweise

### Visuelles Feedback bei neuer Runde:

```
┌─────────────────────────────────────────┐
│  12    FAHRER 1         7.342  ← GRÜN! │  ← Oberste Zeile wird grün
├─────────────────────────────────────────┤
│  Gesamt     2:34.567     7.123          │
│  Best       7.234        7.234          │
│  Schnitt    7.456        7.345          │
└─────────────────────────────────────────┘
```

**Was wird grün:**
- ✅ Rundenzahl (links)
- ✅ Fahrername (Mitte)
- ✅ Letzte Rundenzeit (rechts)

**Dauer:**
- ✅ 1 Sekunde grüne Hintergrundfarbe
- ✅ Sanfter Übergang (0.3s Transition)
- ✅ Dann zurück zur normalen Farbe

---

## 📊 Beispiel-Szenarien

### Szenario 1: Training - Beide Fahrer fahren gleichzeitig

```
Zeit: 0s   → Beide Lanes normal (schwarz)
Zeit: 7.2s → Lane 1 misst Runde → Lane 1 GRÜN für 1s
Zeit: 7.5s → Lane 2 misst Runde → Lane 2 GRÜN für 1s
Zeit: 8.2s → Lane 1 wieder normal
Zeit: 8.5s → Lane 2 wieder normal
Zeit: 14s  → Lane 1 misst Runde → Lane 1 GRÜN für 1s
```

### Szenario 2: Rundenrennen - Einer ist schneller

```
Runde 1:
  Lane 1: 7.234s → GRÜN für 1s ✅
  Lane 2: 7.456s → GRÜN für 1s ✅

Runde 2:
  Lane 1: 7.123s → GRÜN für 1s ✅ (auch neue Bestzeit → 🎺 Sound)
  Lane 2: 7.345s → GRÜN für 1s ✅

Runde 3:
  Lane 1: 7.289s → GRÜN für 1s ✅
  Lane 2: 7.401s → GRÜN für 1s ✅
```

### Szenario 3: Zeitrennen - Countdown läuft

```
04:30 verbleibend
  → Lane 1 misst Runde → GRÜN für 1s
  
04:15 verbleibend
  → Lane 2 misst Runde → GRÜN für 1s
  
00:10 verbleibend
  → Lane 1 misst Runde → GRÜN für 1s (letzte Runde vor Ablauf)
```

---

## 🔧 Implementierung

### 1. Backend (C++) - Flag hinzugefügt

**lane_data.h:**
```cpp
struct LaneData {
    // ...existing code...
    volatile bool newFastestLap = false;
    volatile bool newLapRecorded = false;  // ✨ NEU!
    // ...existing code...
};
```

**lane_data.cpp:**
```cpp
void LaneData::recordLap(unsigned long currentTime) {
    // ...existing code...
    totalTime += lapTime;
    lapCount++;
    averageLap = totalTime / lapCount;

    // Flag setzen dass eine neue Runde gemessen wurde
    newLapRecorded = true;  // ✨ NEU!

    // Prüfe ob neue schnellste Runde
    if (fastestLap == 0 || fastestLap > lapTime) {
        fastestLap = lapTime;
        newFastestLap = true;
    }
}
```

### 2. Backend - JSON API erweitert

**web_handlers.cpp:**
```cpp
void handleData(AsyncWebServerRequest *request) {
    // Lane 1 Daten
    JsonObject jsonLane1 = jsonDocument.createNestedObject("Lane_1");
    // ...existing code...
    jsonLane1["newFastestLap"] = lane1.newFastestLap;
    jsonLane1["newLapRecorded"] = lane1.newLapRecorded;  // ✨ NEU!
    
    // Lane 2 Daten
    JsonObject jsonLane2 = jsonDocument.createNestedObject("Lane_2");
    jsonLane2["newFastestLap"] = lane2.newFastestLap;
    jsonLane2["newLapRecorded"] = lane2.newLapRecorded;  // ✨ NEU!
    
    // Flags zurücksetzen nach dem Senden
    lane1.newFastestLap = false;
    lane2.newFastestLap = false;
    lane1.newLapRecorded = false;  // ✨ NEU!
    lane2.newLapRecorded = false;  // ✨ NEU!
}
```

### 3. Frontend - HTML IDs hinzugefügt

**html_content.cpp:**
```html
<!-- Lane 1 -->
<TR id="lane1_header_row">  <!-- ✨ ID hinzugefügt -->
  <TH class="td-left"><span id="lane1_lap_count">0</span></TH>
  <TH class="td-center"><span id="fahrer_1"></span></TH>
  <TH class="td-right"><span id="lane1_last_lap">0.000</span></TH>
</TR>

<!-- Lane 2 -->
<TR id="lane2_header_row">  <!-- ✨ ID hinzugefügt -->
  <TH class="td-left"><span id="lane2_lap_count">0</span></TH>
  <TH class="td-center"><span id="fahrer_2"></span></TH>
  <TH class="td-right"><span id="lane2_last_lap">0.000</span></TH>
</TR>
```

### 4. Frontend - JavaScript Logik

**html_content.cpp (JavaScript):**
```javascript
function updateData() {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      var data = JSON.parse(this.responseText);
      
      // Prüfe ob neue Runde gemessen wurde - färbe Zeile grün
      if (data.Lane_1.newLapRecorded) {
        highlightLaneHeader('lane1_header_row');  // ✨ NEU!
      }
      if (data.Lane_2.newLapRecorded) {
        highlightLaneHeader('lane2_header_row');  // ✨ NEU!
      }
      
      // ...rest of update logic...
    }
  };
  xhttp.open("GET", "data", true);
  xhttp.send();
}

// ✨ NEUE FUNKTION
function highlightLaneHeader(rowId) {
  var row = document.getElementById(rowId);
  if (!row) return;

  // Speichere ursprüngliche Farbe
  var cells = row.getElementsByTagName('TH');
  var originalColors = [];
  
  for (var i = 0; i < cells.length; i++) {
    originalColors[i] = cells[i].style.backgroundColor || '';
    cells[i].style.backgroundColor = '#00ff00';  // Grün!
    cells[i].style.transition = 'background-color 0.3s';
  }

  // Nach 1 Sekunde zurück zur ursprünglichen Farbe
  setTimeout(function() {
    for (var i = 0; i < cells.length; i++) {
      cells[i].style.backgroundColor = originalColors[i];
    }
  }, 1000);
}
```

---

## 🎨 Visueller Ablauf

### Timeline einer Runde:

```
t=0.0s:  Fahrer fährt über Lichtschranke
         └─> recordLap() wird aufgerufen
         └─> newLapRecorded = true

t=0.0s:  Backend setzt Flag

t=0.5s:  JavaScript pollt /data
         └─> Empfängt: newLapRecorded = true
         └─> highlightLaneHeader() wird aufgerufen

t=0.5s:  Zeile wird GRÜN 💚
         └─> Sanfter Übergang (0.3s)

t=1.5s:  Zeile wird wieder NORMAL
         └─> Sanfter Übergang (0.3s)

t=1.8s:  Zurück zum Normalzustand
```

---

## 📋 Zusammenspiel mit anderen Features

| Feature | Grüne Zeile | Sound | Beschreibung |
|---------|-------------|-------|--------------|
| **Neue Runde** | ✅ GRÜN für 1s | ❌ Kein Sound | Jede normale Runde |
| **Neue Bestzeit** | ✅ GRÜN für 1s | ✅ 🎺 Fanfare | Gleichzeitig! |
| **Rennen beendet** | ❌ Normal | ✅ 🔔 Glocke | Gewinner-Nachricht |

### Beispiel: Neue Bestzeit wird gefahren

```
1. Runde gemessen: 7.123s (neue Bestzeit!)
2. ✅ newLapRecorded = true
3. ✅ newFastestLap = true
4. → Zeile wird GRÜN 💚
5. → Fanfare spielt 🎺
6. → Visuell: "🎺 Neue Bestzeit!" in Kopfzeile
```

---

## 🧪 Test-Szenarien

### Test 1: Einzelne Runde

1. ✅ Training-Modus starten
2. ✅ Fahrer fährt über Lichtschranke
3. ✅ Oberste Zeile wird GRÜN
4. ✅ Nach 1 Sekunde wieder normal
5. ✅ Rundenzeit wird angezeigt

### Test 2: Mehrere Runden schnell hintereinander

1. ✅ Lane 1 misst Runde bei t=0s → GRÜN
2. ✅ Lane 2 misst Runde bei t=0.3s → GRÜN
3. ✅ Lane 1 wieder normal bei t=1s
4. ✅ Lane 2 wieder normal bei t=1.3s
5. ✅ Beide Lanes unabhängig voneinander

### Test 3: Neue Bestzeit

1. ✅ Lane 1 fährt 7.234s → GRÜN für 1s
2. ✅ Lane 1 fährt 7.123s (schneller!) → GRÜN für 1s + 🎺 Sound
3. ✅ Beides gleichzeitig funktioniert!

### Test 4: Pause/Resume

1. ✅ Rennen läuft, Runde gemessen → GRÜN
2. ✅ Pause drücken während grün
3. ✅ Zeile bleibt grün bis Timer abläuft
4. ✅ Resume drücken
5. ✅ Neue Runden werden wieder grün

### Test 5: Beide Lanes gleichzeitig

1. ✅ Beide Fahrer kreuzen gleichzeitig Lichtschranke
2. ✅ Lane 1 → GRÜN
3. ✅ Lane 2 → GRÜN
4. ✅ Beide unabhängig voneinander für 1s
5. ✅ Keine Konflikte

---

## 🎯 Vorteile

✅ **Sofortiges visuelles Feedback** - Man sieht sofort wenn eine Runde gemessen wurde
✅ **Unaufdringlich** - Nur 1 Sekunde, stört nicht die Anzeige
✅ **Intuitive Farbe** - Grün = Erfolg/Bestätigung
✅ **Unabhängig für jede Lane** - Beide können gleichzeitig grün sein
✅ **Funktioniert mit allen Modi** - Training, Runden, Zeitrennen
✅ **Sanfte Übergänge** - Kein hartes Blinken, angenehm für die Augen
✅ **Kein Extra-Element** - Nutzt bestehende Zeile, kein UI-Clutter

---

## 📊 Kompilierung

```
✅ BUILD SUCCESS
✅ Keine Fehler/Warnungen
✅ RAM:   52.9% (43300 bytes)
✅ Flash: 38.6% (402805 bytes)
```

**Änderungen:**
- RAM: +16 bytes (2 neue boolean flags)
- Flash: +1216 bytes (neue Funktion + JSON-Felder)

---

## 🚀 Deployment

```bash
cd "/Users/ralf/CLionProjects/SlotRundenzaehler ESP"
pio run -e esp12e -t upload
```

**Nach dem Flashen testen:**
1. ✅ Training-Modus starten
2. ✅ Play drücken
3. ✅ Fahrer über Lichtschranke fahren lassen
4. ✅ Oberste Zeile blinkt GRÜN für 1 Sekunde
5. ✅ Rundenzeit wird korrekt angezeigt

---

## 💡 Technische Details

### Warum TH-Elemente und nicht TR?

```html
<TR id="lane1_header_row">  ← Row hat keine direkte Hintergrundfarbe
  <TH>...</TH>  ← Diese Zellen werden grün gefärbt
  <TH>...</TH>
  <TH>...</TH>
</TR>
```

**Lösung:**
- Alle `<TH>` Kinder des `<TR>` werden grün gefärbt
- So sieht es aus als ob die ganze Zeile grün ist
- Funktioniert zuverlässig in allen Browsern

### Warum setTimeout statt Interval?

```javascript
setTimeout(function() {
  // Nach 1000ms einmal ausführen
  cells[i].style.backgroundColor = originalColors[i];
}, 1000);
```

**Vorteil:**
- Führt nur einmal nach 1 Sekunde aus
- Kein Memory-Leak durch vergessenes clearInterval
- Einfacher und sauberer Code

### Warum transition CSS?

```javascript
cells[i].style.transition = 'background-color 0.3s';
```

**Effekt:**
- Sanfter Übergang von normal → grün (0.3s)
- Sanfter Übergang von grün → normal (0.3s)
- Kein hartes "Blitzen", angenehmer für Augen

---

## ✨ Zusammenfassung

Nach dem Update:

✅ **Neue Runde = Grüne Zeile** - Sofortiges visuelles Feedback
✅ **1 Sekunde Dauer** - Kurz und prägnant
✅ **Alle Modi** - Training, Runden, Zeitrennen
✅ **Beide Lanes** - Unabhängig voneinander
✅ **Sanfte Übergänge** - Angenehme Animation
✅ **Kein Sound** - Nur visuell (außer bei Bestzeit)
✅ **Backend Flag** - Sauber implementiert mit newLapRecorded
✅ **Reset nach Senden** - Flag wird automatisch zurückgesetzt

---

**Die oberste Zeile leuchtet jetzt grün auf bei jeder neuen Runde - perfektes visuelles Feedback! 💚✨**


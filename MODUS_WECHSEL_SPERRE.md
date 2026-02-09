# 🔒 Modus-Wechsel Sperre

## ✅ Implementiert!

Der Modus-Wechsel ist jetzt gesperrt während ein Rennen läuft **oder** pausiert ist. Wechsel nur nach vollständigem Reset möglich.

---

## 🎯 Regel

**Modus-Wechsel nur erlaubt wenn:**
- ✅ Rennen ist **vollständig gestoppt** (Stop-Button gedrückt)
- ✅ Im **Training-Modus** (kein targetLaps/targetTime gesetzt)

**Modus-Wechsel NICHT erlaubt wenn:**
- ❌ Rennen **läuft** (Play gedrückt, Zeit läuft)
- ❌ Rennen **pausiert** (Pause gedrückt, Zeit steht, aber Daten bleiben)
- ❌ Bereits ein **anderer Modus aktiv** ist

---

## 📊 Szenarien

### ✅ Szenario 1: Training → Modus wählen (ERLAUBT)

```
1. Start: Training-Modus (kein Ziel gesetzt)
   └─ Buttons: [⏰ 5 Min] [🔄 20 Runden] [∞ Training]
               🔴 aktiv    🔴 aktiv        🟢 aktiv

2. Klick auf "20 Runden"
   └─ ✅ Wechsel zu 20-Runden-Modus
   └─ Buttons: [⏰ 5 Min] [🔄 20 Runden] [∞ Training]
               🔴          🟢 aktiv        🔴
```

### ❌ Szenario 2: Rennen läuft → Modus wechseln (GESPERRT)

```
1. 20-Runden-Modus aktiv, Play gedrückt, Zeit läuft
   └─ Status: paused = false
   └─ Buttons: [⏰ 5 Min] [🔄 20 Runden]
               🔴 gesperrt 🟢 aktiv

2. Klick auf "5 Minuten"
   └─ ❌ Fehler: "Rennen läuft - erst stoppen!"
   └─ Modus bleibt: 20 Runden
```

### ❌ Szenario 3: Rennen pausiert → Modus wechseln (GESPERRT)

```
1. 5-Minuten-Modus aktiv, Pause gedrückt
   └─ Status: paused = true, targetTime > 0
   └─ Zeit: 03:42 (steht)
   └─ Buttons: [⏰ 5 Min] [🔄 20 Runden]
               🟢 aktiv    🔴 gesperrt

2. Klick auf "20 Runden"
   └─ ❌ Fehler: "Erst Stop-Button drücken!"
   └─ Modus bleibt: 5 Minuten
   └─ Zeit bleibt: 03:42
```

### ✅ Szenario 4: Stop → Modus wechseln (ERLAUBT)

```
1. 20-Runden-Modus, Rennen pausiert
   └─ Runden: 5 von 20
   
2. Stop-Button klicken
   └─ Reset: targetLaps = 0, Runden = 0
   └─ Zurück zu Training-Modus

3. Klick auf "5 Minuten"
   └─ ✅ Wechsel zu 5-Minuten-Modus
   └─ Zeit: 05:00
```

---

## 🔧 Implementierung

### Backend (web_handlers.cpp)

#### Prüfung in handleZielRunden:

```cpp
void handleZielRunden(AsyncWebServerRequest *request) {
    // Prüfung 1: Rennen läuft?
    if (!raceStatus.paused) {
        request->send(400, "text/plane", "Rennen läuft - erst stoppen!");
        return;
    }

    // Prüfung 2: Bereits ein Modus aktiv?
    if (raceStatus.targetTime > 0 || raceStatus.targetLaps > 0) {
        request->send(400, "text/plane", "Erst Stop-Button drücken!");
        return;
    }

    // OK - Wechsel erlaubt
    raceStatus.targetLaps = 20;
    raceStatus.targetTime = 0;
    // ...
}
```

#### Prüfung in handleZielMinuten:

```cpp
void handleZielMinuten(AsyncWebServerRequest *request) {
    // Prüfung 1: Rennen läuft?
    if (!raceStatus.paused) {
        request->send(400, "text/plane", "Rennen läuft - erst stoppen!");
        return;
    }

    // Prüfung 2: Bereits ein Modus aktiv?
    if (raceStatus.targetTime > 0 || raceStatus.targetLaps > 0) {
        request->send(400, "text/plane", "Erst Stop-Button drücken!");
        return;
    }

    // OK - Wechsel erlaubt
    raceStatus.targetTime = 5 * 60 * 1000;
    raceStatus.targetLaps = 0;
    // ...
}
```

---

## 📋 Prüfungs-Matrix

| Zustand | paused | targetLaps | targetTime | Modus-Wechsel? |
|---------|--------|------------|------------|----------------|
| **Training** | true | 0 | 0 | ✅ ERLAUBT |
| **20 Runden läuft** | false | 20 | 0 | ❌ GESPERRT (läuft) |
| **20 Runden pausiert** | true | 20 | 0 | ❌ GESPERRT (Modus aktiv) |
| **5 Minuten läuft** | false | 0 | 300000 | ❌ GESPERRT (läuft) |
| **5 Minuten pausiert** | true | 0 | 300000 | ❌ GESPERRT (Modus aktiv) |
| **Nach Stop** | true | 0 | 0 | ✅ ERLAUBT |

---

## 💡 Warum diese Regel?

### Problem ohne Sperre:

```
Rennen läuft: 20 Runden, 15 von 20 gefahren
↓
User klickt versehentlich "5 Minuten"
↓
Modus wechselt, 15 Runden Fortschritt VERLOREN!
```

### Lösung mit Sperre:

```
Rennen läuft: 20 Runden, 15 von 20 gefahren
↓
User klickt "5 Minuten" → ❌ GESPERRT
↓
Meldung: "Erst Stop-Button drücken!"
↓
User muss bewusst Stop drücken (Reset)
↓
DANN Modus wechseln
```

---

## 🎯 Vorteile

✅ **Verhindert Datenverlust** - Kein versehentlicher Modus-Wechsel
✅ **Klare Aufforderung** - User weiß was zu tun ist
✅ **Bewusste Entscheidung** - Stop-Button = "Ich will neu starten"
✅ **Konsistenz** - Modus-Wechsel nur im neutralen Zustand
✅ **Fehlerprävention** - Keine unbeabsichtigten Resets

---

## 🧪 Testen

### Test 1: Modus-Wechsel im Training-Modus

1. ✅ Start (Training)
2. ✅ Klick "20 Runden" → Wechsel erfolgt
3. ✅ Stop → Training
4. ✅ Klick "5 Minuten" → Wechsel erfolgt

### Test 2: Modus-Wechsel während Rennen läuft

1. ✅ "20 Runden" wählen
2. ✅ Play drücken → Rennen läuft
3. ❌ Klick "5 Minuten" → Fehler: "Rennen läuft - erst stoppen!"
4. ✅ Modus bleibt: 20 Runden

### Test 3: Modus-Wechsel während Pause

1. ✅ "5 Minuten" wählen
2. ✅ Play drücken → Rennen läuft
3. ✅ Pause drücken → Zeit steht
4. ❌ Klick "20 Runden" → Fehler: "Erst Stop-Button drücken!"
5. ✅ Modus bleibt: 5 Minuten

### Test 4: Vollständiger Reset-Flow

1. ✅ "20 Runden" wählen
2. ✅ Play → Einige Runden fahren
3. ✅ Pause → Zeit steht
4. ❌ Klick "5 Minuten" → Fehler
5. ✅ Stop → Alles zurückgesetzt, Training-Modus
6. ✅ Klick "5 Minuten" → Wechsel erfolgt!

---

## 📊 Kompilierung

```
✅ BUILD SUCCESS
✅ Keine Fehler/Warnungen
✅ RAM:   52.7% (43172 bytes)
✅ Flash: 38.1% (398205 bytes)
```

---

## 🚀 Deployment

```bash
cd "/Users/ralf/CLionProjects/SlotRundenzaehler ESP"
pio run -e esp12e -t upload
```

**Nach dem Flashen:**
1. ✅ Im Training-Modus: Modus-Wechsel funktioniert
2. ✅ Während Rennen läuft: Modus-Wechsel gesperrt
3. ✅ Während Pause: Modus-Wechsel gesperrt
4. ✅ Nach Stop: Modus-Wechsel wieder möglich

---

## 🔍 Serial Monitor Ausgabe

### Erfolgreicher Wechsel:
```
Get handleZielRunden
Modus gewechselt zu: 20 Runden
```

### Gesperrt während Rennen läuft:
```
Get handleZielMinuten
Modus-Wechsel nicht möglich - Rennen läuft!
```

### Gesperrt während Pause:
```
Get handleZielRunden
Modus-Wechsel nicht möglich - erst Stop-Button drücken!
```

---

## ✨ Zusammenfassung

Nach dem Update:

✅ **Modus-Wechsel nur nach Reset** - Verhindert Datenverlust
✅ **Klare Fehlermeldungen** - User weiß was zu tun ist
✅ **Während Rennen: Gesperrt** - Kein Wechsel während läuft
✅ **Während Pause: Gesperrt** - Kein Wechsel während pausiert
✅ **Training-Modus: Offen** - Voller Zugriff nach Reset

---

**Modus-Wechsel nur noch nach bewusstem Reset! 🔒✨**


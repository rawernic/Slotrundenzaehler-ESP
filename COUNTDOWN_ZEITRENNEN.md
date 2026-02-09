# ⏱️ Countdown-Uhr im Zeitrennen-Modus

## ✅ Implementiert!

Die Uhr in der **Kopfzeile rechts** (Message-Feld) läuft jetzt im Zeitrennen-Modus **rückwärts** (Countdown) statt vorwärts.

---

## 🎯 Funktionsweise

### Vorher:
```
Zeitrennen: 5 Minuten
Kopfzeile rechts: 00:00 → 00:01 → 00:02 → ... → 05:00 ✅
                  (vorwärts zählen)
```

### Nachher:
```
Zeitrennen: 5 Minuten
Kopfzeile rechts: 05:00 → 04:59 → 04:58 → ... → 00:00 ✅
                  (rückwärts zählen = Countdown)
```

---

## 📊 Beispiel-Szenarien

### Szenario 1: 5-Minuten-Rennen

```
1. Start: Kopfzeile zeigt: 05:00
2. Nach 1 Sekunde: 04:59
3. Nach 1 Minute: 04:00
4. Nach 2 Minuten: 03:00
5. Nach 4:30 Minuten: 00:30
6. Nach 5 Minuten: 00:00 → Rennen beendet! 🏁
```

### Szenario 2: 10-Minuten-Rennen

```
1. Start: 10:00
2. Nach 2 Minuten: 08:00
3. Nach 5 Minuten: 05:00
4. Nach 9:30 Minuten: 00:30
5. Nach 10 Minuten: 00:00 → Rennen beendet! 🏁
```

### Szenario 3: 1-Minuten-Rennen (Sprint)

```
1. Start: 01:00
2. Nach 30 Sekunden: 00:30
3. Nach 50 Sekunden: 00:10
4. Nach 1 Minute: 00:00 → Rennen beendet! 🏁
```

---

## 🔧 Implementierung

### Backend (web_handlers.cpp)

**Vorher:**
```cpp
if (raceStatus.targetTime > 0) {
    message = getTimeString(raceStatus.runTime); // Vorwärts
    // ...
}
```

**Nachher:**
```cpp
if (raceStatus.targetTime > 0) {
    // Berechne verbleibende Zeit (Countdown)
    unsigned long remainingTime = 0;
    if (raceStatus.runTime < raceStatus.targetTime) {
        remainingTime = raceStatus.targetTime - raceStatus.runTime;
    }
    message = getTimeString(remainingTime); // Countdown!
    // ...
}
```

### Logik:
```
verbleibende Zeit = Zielzeit - verstrichene Zeit
remainingTime = targetTime - runTime

Beispiel:
- Zielzeit: 5 Minuten = 300.000 ms
- Verstrichene Zeit: 2 Minuten = 120.000 ms
- Verbleibend: 300.000 - 120.000 = 180.000 ms = 3:00
```

---

## 📋 Verhalten in verschiedenen Modi

| Modus | Kopfzeile rechts (Message) | Verhalten |
|-------|----------------------------|-----------|
| **Training** | 00:00 → 00:01 → 00:02... | ⬆️ Vorwärts (Stoppuhr) |
| **20 Runden** | 00:00 → 00:01 → 00:02... | ⬆️ Vorwärts (Stoppuhr) |
| **5 Minuten** | 05:00 → 04:59 → 04:58... | ⬇️ Rückwärts (Countdown) ✨ |
| **10 Minuten** | 10:00 → 09:59 → 09:58... | ⬇️ Rückwärts (Countdown) ✨ |

---

## 🎨 UI-Darstellung

```
╔═══════════════════════════════════════════════════════╗
║                    KOPFZEILE                          ║
║  Modus      [▶️]    [⏹]            Message           ║
║  05:00                              04:32 ⬅️ Countdown║
╚═══════════════════════════════════════════════════════╝
```

### Während 5-Minuten-Rennen läuft:
```
Modus (links): 05:00      Message (rechts): 04:32
     ↑                           ↑
  (Zielzeit)              (verbleibende Zeit)
```

---

## 🧪 Test-Szenarien

### Test 1: 5-Minuten-Rennen starten

1. ✅ "5 Minuten" wählen
2. ✅ Play drücken
3. ✅ Kopfzeile rechts: "05:00"
4. ✅ Nach 10 Sekunden: "04:50"
5. ✅ Nach 1 Minute: "04:00"
6. ✅ Countdown läuft rückwärts!

### Test 2: 10-Minuten-Rennen starten

1. ✅ "5 Minuten" → Popup → "10" eingeben
2. ✅ Play drücken
3. ✅ Kopfzeile rechts: "10:00"
4. ✅ Nach 3 Minuten: "07:00"
5. ✅ Countdown läuft rückwärts!

### Test 3: Pause während Countdown

1. ✅ 5-Minuten-Rennen, Zeit: "03:30"
2. ✅ Pause drücken
3. ✅ Zeit bleibt stehen: "03:30"
4. ✅ Play drücken
5. ✅ Countdown läuft weiter: "03:29", "03:28"...

### Test 4: Rennen endet bei 00:00

1. ✅ 5-Minuten-Rennen läuft
2. ✅ Countdown: "00:05", "00:04", "00:03"...
3. ✅ Bei "00:00": Rennen beendet!
4. ✅ Message: "((: the winner is ... :))"

### Test 5: Rundenrennen (nicht betroffen)

1. ✅ "20 Runden" wählen
2. ✅ Play drücken
3. ✅ Kopfzeile rechts: "00:00"
4. ✅ Zählt vorwärts: "00:01", "00:02"...
5. ✅ Wie bisher - kein Countdown!

---

## 🎯 Vorteile

✅ **Intuitive Zeitanzeige** - Sofort sichtbar wie viel Zeit noch bleibt
✅ **Countdown-Gefühl** - Spannung steigt mit rückwärtslaufender Uhr
✅ **Konsistent mit Zielzeit** - Modus zeigt Ziel, Message zeigt Verbleibend
✅ **Keine Verwirrung** - Man muss nicht mehr rechnen (Ziel - Verstrichene)
✅ **Standard bei Zeitrennen** - Countdown ist üblich bei Zeitrennen
✅ **Andere Modi unverändert** - Training und Runden zählen weiter vorwärts

---

## 📊 Kompilierung

```
✅ BUILD SUCCESS
✅ Keine Fehler/Warnungen
✅ RAM:   52.8% (43284 bytes)
✅ Flash: 38.4% (401589 bytes)
```

---

## 🚀 Deployment

```bash
cd "/Users/ralf/CLionProjects/SlotRundenzaehler ESP"
pio run -e esp12e -t upload
```

**Nach dem Flashen testen:**
1. ✅ "5 Minuten" wählen
2. ✅ Play drücken
3. ✅ Kopfzeile rechts zeigt: "05:00"
4. ✅ Zählt rückwärts: "04:59", "04:58"...
5. ✅ Bei "00:00" endet das Rennen

---

## 💡 Beispiel-Anzeigen

### 5-Minuten-Rennen nach 2:30 Minuten:
```
╔═══════════════════════════════════════╗
║ 05:00    [⏸]  [⏹]        02:30      ║
║  ↑                           ↑        ║
║ (Ziel)              (noch übrig)      ║
╚═══════════════════════════════════════╝
```

### 10-Minuten-Rennen nach 7:15 Minuten:
```
╔═══════════════════════════════════════╗
║ 10:00    [⏸]  [⏹]        02:45      ║
║  ↑                           ↑        ║
║ (Ziel)              (noch übrig)      ║
╚═══════════════════════════════════════╝
```

### Letzte 10 Sekunden:
```
╔═══════════════════════════════════════╗
║ 05:00    [⏸]  [⏹]        00:09      ║
║                              ↑        ║
║                        (Spannung!)    ║
╚═══════════════════════════════════════╝
```

---

## ✨ Zusammenfassung

Nach dem Update:

✅ **Zeitrennen-Modus: Countdown** - Uhr läuft rückwärts
✅ **Kopfzeile rechts** - Zeigt verbleibende Zeit
✅ **Intuitive Anzeige** - Keine Kopfrechnung mehr nötig
✅ **Training-Modus: Vorwärts** - Stoppuhr wie bisher
✅ **Runden-Modus: Vorwärts** - Stoppuhr wie bisher
✅ **Automatisch** - Keine Konfiguration nötig

---

**Die Uhr läuft jetzt im Zeitrennen-Modus rückwärts - perfekt für spannende Countdowns! ⏱️⬇️✨**


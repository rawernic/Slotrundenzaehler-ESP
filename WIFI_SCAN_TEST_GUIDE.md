# 🧪 WiFi-Scan Testanleitung

## Vorbereitung

1. **ESP flashen:**
   ```bash
   cd "/Users/ralf/CLionProjects/SlotRundenzaehler ESP"
   pio run -e esp12e -t upload
   ```

2. **Serial Monitor öffnen:**
   ```bash
   pio device monitor -e esp12e -b 115200
   ```

---

## Test 1: Config Portal Scan (Erste Einrichtung)

### Vorbedingung
ESP hat noch keine WiFi-Daten gespeichert (frisch geflasht)

### Schritte

1. **ESP einschalten**
   
   **Erwartete Serial-Ausgabe:**
   ```
   === SlotRundenzähler ESP8266 ===
   
   === WiFi Verbindung starten ===
   ℹ Keine gespeicherten WiFi-Daten gefunden
   ⚠ Keine WiFi-Verbindung möglich!
   → Starte Konfigurations-Portal
   Starte Config Portal...
   AP IP Adresse: 192.168.4.1
   Verbinde dich mit dem WiFi 'Rundenzaehler-Setup'
   Passwort: 12345678
   ```

2. **Mit iPad/iPhone/Android verbinden**
   - WiFi: `Rundenzaehler-Setup`
   - Passwort: `12345678`

3. **Browser öffnen**
   - URL: `http://192.168.4.1/wifi/config`
   - ⚠️ Nicht `https://`!

4. **Scan-Button klicken**
   - Button: "🔍 Netzwerke scannen"
   
   **Erwartete Serial-Ausgabe:**
   ```
   WiFi Config Page angefordert
   WiFi Scan angefordert
   Starte neuen WiFi Scan...
   WiFi Scan angefordert
   WiFi Scan angefordert
   WiFi Scan angefordert
   Scan abgeschlossen. 5 Netzwerke gefunden
   ```
   
   **Im Browser:**
   - Sofort: "Scanne nach Netzwerken..."
   - Loader-Animation erscheint
   - Nach 2-5 Sekunden: Liste mit Netzwerken
   - Statusmeldung: "✅ 5 Netzwerk(e) gefunden"

5. **Netzwerk auswählen**
   - Klick auf ein Netzwerk in der Liste
   - SSID wird automatisch ins Eingabefeld übernommen

6. **Verbinden**
   - Passwort eingeben
   - "💾 Speichern & Verbinden" klicken
   
   **Erwartete Serial-Ausgabe:**
   ```
   WiFi Save angefordert
   Versuche Verbindung zu: MeinWLAN
   Verbinde mit WiFi: MeinWLAN
   ..........
   WiFi verbunden!
   IP Adresse: 192.168.1.100
   WiFi-Konfiguration gespeichert:
   SSID: MeinWLAN
   WiFi erfolgreich verbunden!
   Starte in 2 Sekunden neu...
   ```
   
   **Im Browser:**
   - "Speichere Konfiguration und verbinde..."
   - "✅ Erfolgreich verbunden! IP: 192.168.1.100"
   - Automatische Weiterleitung zur Hauptseite

### ✅ Test erfolgreich wenn:
- Scan dauert nur 2-5 Sekunden
- Keine "Failed to fetch" Fehler
- Keine "Timeout" Fehler
- Netzwerke werden angezeigt
- Verbindung funktioniert

---

## Test 2: WLAN ändern (ESP bereits verbunden)

### Vorbedingung
ESP ist bereits mit einem WLAN verbunden

### Schritte

1. **Hauptseite öffnen**
   - URL: `http://192.168.1.100` (oder deine ESP-IP)
   - Oder: `http://rundenzaehler.local`

2. **Zur WiFi-Config navigieren**
   - URL: `http://192.168.1.100/wifi/config`

3. **Aktuellen Status prüfen**
   - Oben sollte stehen: "Aktuelle Verbindung: MeinWLAN (192.168.1.100)"

4. **Neues Netzwerk scannen**
   - Button: "🔍 Netzwerke scannen"
   - Sollte gleich funktionieren wie in Test 1
   
   **Erwartete Serial-Ausgabe:**
   ```
   WiFi Scan angefordert
   Starte neuen WiFi Scan...
   WiFi Scan angefordert
   WiFi Scan angefordert
   Scan abgeschlossen. X Netzwerke gefunden
   ```

5. **Neues WLAN auswählen und verbinden**
   - Gleicher Prozess wie Test 1

### ✅ Test erfolgreich wenn:
- Config-Seite lädt auch im verbundenen Zustand
- Aktuelles WLAN wird angezeigt
- Scan funktioniert ohne Fehler
- WLAN-Wechsel funktioniert

---

## Test 3: Stresstest (Mehrere Scans)

### Schritte

1. **Mehrmals hintereinander scannen**
   - Klicke 5x schnell nacheinander auf "🔍 Netzwerke scannen"
   
   **Erwartetes Verhalten:**
   - ESP sollte nicht abstürzen
   - Jeder Scan sollte funktionieren
   - Status wird korrekt aktualisiert

2. **Scan während Scan**
   - Starte Scan
   - Klicke sofort nochmal auf Scan-Button während erster noch läuft
   
   **Erwartetes Verhalten:**
   - Zweiter Scan wartet auf ersten oder gibt "scanning" Status zurück
   - Kein Absturz
   - Browser zeigt "Scan läuft..." oder "Scan in Bearbeitung..."

### ✅ Test erfolgreich wenn:
- Keine Abstürze
- Jeder Scan liefert Ergebnisse
- Keine Memory-Leaks (ESP bleibt stabil)

---

## Test 4: Fehler-Szenarien

### Szenario A: Zu weit vom Router entfernt

**Erwartetes Verhalten:**
- Scan läuft durch
- Zeigt "Keine Netzwerke gefunden"
- Option zum erneuten Scannen

### Szenario B: Falsches Passwort

**Schritte:**
1. Netzwerk auswählen
2. Falsches Passwort eingeben
3. Speichern klicken

**Erwartete Serial-Ausgabe:**
```
WiFi Save angefordert
Versuche Verbindung zu: MeinWLAN
Verbinde mit WiFi: MeinWLAN
....................
WiFi Verbindung fehlgeschlagen!
```

**Im Browser:**
- "❌ Verbindung fehlgeschlagen - Bitte Passwort prüfen"
- Button wird wieder aktiv
- Man kann es nochmal versuchen

### Szenario C: Vom ESP-Setup getrennt

**Schritte:**
1. Öffne Config-Seite
2. Trenne WiFi-Verbindung zu "Rundenzaehler-Setup"
3. Versuche zu scannen

**Erwartetes Verhalten:**
- "Fehler beim Scannen: Keine Verbindung zum ESP"
- Klare Anweisung: "Bitte mit 'Rundenzaehler-Setup' verbinden!"

### ✅ Test erfolgreich wenn:
- Fehler werden klar kommuniziert
- System bleibt stabil
- Man kann nach Fehler weitermachen

---

## Test 5: Verschiedene Geräte

### iPad
- [ ] Scan funktioniert
- [ ] Verbinden funktioniert
- [ ] Keine Layout-Probleme

### iPhone
- [ ] Scan funktioniert
- [ ] Verbinden funktioniert
- [ ] Keine Layout-Probleme

### Android Phone
- [ ] Scan funktioniert
- [ ] Verbinden funktioniert
- [ ] Keine Layout-Probleme

### Laptop (Chrome)
- [ ] Scan funktioniert
- [ ] Verbinden funktioniert

### Laptop (Safari)
- [ ] Scan funktioniert
- [ ] Verbinden funktioniert

### Laptop (Firefox)
- [ ] Scan funktioniert
- [ ] Verbinden funktioniert

---

## Performance-Messung

### Timing

| Aktion | Alte Version | Neue Version | Ziel |
|--------|--------------|--------------|------|
| Scan-Start Response | 3-10s | <100ms | ✅ |
| Scan-Completion | 3-10s | 2-5s | ✅ |
| Total bis Anzeige | 3-10s | 2-5s | ✅ |

### Metrics

**Messen im Serial Monitor:**
```
WiFi Scan angefordert              <- T0
Starte neuen WiFi Scan...          <- T0 + ~50ms
WiFi Scan angefordert              <- T0 + 500ms (erster Poll)
WiFi Scan angefordert              <- T0 + 1000ms
...
Scan abgeschlossen. X Netzwerke    <- T0 + 2000-5000ms (je nach Umgebung)
```

**Sollte sein:**
- Erster Response: < 100ms
- Poll-Intervall: ~500ms
- Total: 2-5 Sekunden (abhängig von Anzahl Netzwerke in Reichweite)

---

## Checkliste

### Vor dem Test
- [ ] Code kompiliert ohne Fehler/Warnungen
- [ ] ESP geflasht
- [ ] Serial Monitor läuft (115200 Baud)
- [ ] Test-Gerät (iPad/iPhone/Android) bereit

### Während Test
- [ ] Serial-Ausgabe beobachten
- [ ] Browser Console auf Fehler prüfen (F12)
- [ ] Timing beachten

### Nach jedem Test
- [ ] ESP Zustand prüfen (läuft noch?)
- [ ] Memory-Usage prüfen (Serial Monitor)
- [ ] Ergebnis dokumentieren

---

## Bekannte Probleme (falls auftreten)

### "WiFi Scan läuft ewig"
- Mögliche Ursache: ESP hängt
- Lösung: ESP neu starten (Reset-Button oder Stromtrennung)

### "Keine Netzwerke gefunden" obwohl welche da sind
- Mögliche Ursache: 5 GHz statt 2.4 GHz
- Lösung: Router 2.4 GHz prüfen

### "Browser zeigt alte Ergebnisse"
- Mögliche Ursache: Browser-Cache
- Lösung: Seite neu laden (Cmd/Ctrl + Shift + R)

---

## Report Template

Nach Tests ausfüllen:

```
# Test-Report WiFi-Scan

Datum: _______________
Tester: _______________
ESP-Version: _______________

## Test 1: Config Portal Scan
Status: ☐ Bestanden ☐ Fehlgeschlagen
Notizen: _______________

## Test 2: WLAN ändern
Status: ☐ Bestanden ☐ Fehlgeschlagen
Notizen: _______________

## Test 3: Stresstest
Status: ☐ Bestanden ☐ Fehlgeschlagen
Notizen: _______________

## Test 4: Fehler-Szenarien
Status: ☐ Bestanden ☐ Fehlgeschlagen
Notizen: _______________

## Test 5: Geräte-Kompatibilität
iPad: ☐ OK ☐ Problem
iPhone: ☐ OK ☐ Problem
Android: ☐ OK ☐ Problem
Laptop: ☐ OK ☐ Problem

## Performance
Scan-Duration: _____ Sekunden
Timeouts: ☐ Ja ☐ Nein
Fehler: ☐ Ja ☐ Nein

## Gesamt-Bewertung
☐ Alles funktioniert perfekt
☐ Kleinere Probleme
☐ Größere Probleme

Kommentare: _______________
```

---

Viel Erfolg beim Testen! 🧪✅


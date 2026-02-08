# WiFi-Konfiguration zur Laufzeit

## Übersicht

Der SlotRundenzähler ESP unterstützt die **komplette WiFi-Konfiguration zur Laufzeit** - ohne neu flashen zu müssen! 

Du kannst WiFi-Daten jederzeit über dein **iPad, iPhone, Android-Handy oder Laptop** eingeben und ändern.

---

## 🔄 Wie funktioniert die Auto-Detection?

### Beim Start

1. **ESP prüft gespeicherte WiFi-Daten**
   - Sind Daten vorhanden? → Verbinde damit
   - Keine Daten oder Verbindung schlägt fehl? → **Config Portal starten**

2. **Config Portal Modus**
   - ESP öffnet eigenes WiFi: `Rundenzaehler-Setup` (Passwort: `12345678`)
   - Du kannst dich mit diesem WiFi verbinden
   - Über eine Webseite kannst du dann dein richtiges WLAN konfigurieren

3. **Automatischer Neustart**
   - Nach erfolgreicher WLAN-Konfiguration startet der ESP neu
   - Verbindet sich automatisch mit deinem WLAN
   - Config Portal ist nicht mehr nötig

---

## 📱 Schritt-für-Schritt Anleitung

### Erste Einrichtung

1. **ESP einschalten**
   - Beim ersten Start hat der ESP noch keine WiFi-Daten
   - Serial Monitor zeigt: `"⚠ Keine WiFi-Verbindung möglich! → Starte Konfigurations-Portal"`

2. **Mit Setup-WiFi verbinden**
   - Öffne WiFi-Einstellungen auf deinem Gerät (iPad/iPhone/Android/Laptop)
   - Suche nach: `Rundenzaehler-Setup`
   - Passwort eingeben: `12345678`
   - Verbindung herstellen

3. **Config-Seite öffnen**
   - Browser öffnen
   - Adresse eingeben: `http://192.168.4.1/wifi/config`
   - ⚠️ Wichtig: `http://` nicht `https://`!

4. **Netzwerk scannen**
   - Klick auf: `🔍 Netzwerke scannen`
   - Warte 2-5 Sekunden
   - Deine verfügbaren WLANs werden angezeigt

5. **WLAN auswählen und verbinden**
   - Klick auf dein WLAN in der Liste
   - Passwort eingeben
   - Klick auf `💾 Speichern & Verbinden`

6. **Fertig!**
   - ESP verbindet sich und zeigt die IP-Adresse
   - Du wirst automatisch zur Hauptseite weitergeleitet
   - ESP startet neu und ist ab jetzt immer mit deinem WLAN verbunden

---

## 🔧 WLAN ändern (zur Laufzeit)

Du kannst das WLAN jederzeit ändern, z.B. wenn du:
- In ein anderes Netzwerk wechselst
- Ein neues WLAN-Passwort hast
- Bei einem Freund bist und dessen WLAN nutzen willst

### Option 1: Über die Weboberfläche (wenn ESP schon verbunden ist)

1. Öffne im Browser: `http://[ESP-IP]/wifi/config`
   - Oder: `http://rundenzaehler.local/wifi/config`
2. Neues WLAN auswählen und Passwort eingeben
3. Speichern → ESP startet neu mit neuem WLAN

### Option 2: Config Portal erzwingen

Wenn du die ESP-IP nicht mehr weißt oder er nicht mehr erreichbar ist:

**Methode A: WiFi-Config löschen per Code**

Temporär in `src/main.cpp` in die `setup()` Funktion einfügen:

```cpp
void setup() {
    Serial.begin(115200);
    Serial.println("\n\n=== SlotRundenzähler ESP8266 ===\n");
    
    // WiFi-Config zurücksetzen (NUR TEMPORÄR!)
    clearWiFiConfig();
    Serial.println("✅ WiFi-Config gelöscht!");
    delay(2000);
    
    // ...restlicher Code bleibt...
}
```

Dann flashen, ESP startet im Config Portal Modus.

**⚠️ WICHTIG: Diese Zeilen danach wieder entfernen und nochmal flashen!**

**Methode B: Reset-Button verwenden (falls vorhanden)**

Wenn du einen speziellen Reset-Button für WiFi eingebaut hast:
- Button gedrückt halten beim Einschalten
- Hält für 5 Sekunden gedrückt
- Config Portal startet

---

## 🌐 Netzwerk-Modi

### AP-Modus (Access Point / Config Portal)

```
SSID: Rundenzaehler-Setup
Passwort: 12345678
IP-Adresse: 192.168.4.1
```

**Wann aktiv?**
- Keine WiFi-Daten gespeichert
- Gespeicherte WiFi-Daten funktionieren nicht mehr
- Nach manuellem Reset der WiFi-Config

### Station-Modus (Normal-Betrieb)

```
Verbunden mit deinem WLAN
IP-Adresse: Von deinem Router vergeben (z.B. 192.168.1.100)
mDNS Name: rundenzaehler.local
```

**Wann aktiv?**
- WiFi erfolgreich konfiguriert
- ESP startet mit gespeicherten Daten
- Normal-Betrieb

### AP+Station-Modus (Hybrid)

Im Config Portal läuft der ESP im Hybrid-Modus:
- **AP-Modus:** Für Config-Zugriff (`192.168.4.1`)
- **Station-Modus:** Versucht gleichzeitig mit WLAN zu verbinden

---

## 🛠️ Technische Details

### Gespeicherte Daten

WiFi-Credentials werden im **EEPROM** gespeichert:
- SSID (max. 32 Zeichen)
- Passwort (max. 64 Zeichen)
- Bleiben auch nach Neustart erhalten
- Überleben Power-Loss

### Speicher-Layout (EEPROM)

```
Adresse 0-31:   SSID (32 Bytes)
Adresse 32-95:  Passwort (64 Bytes)
Adresse 96:     Magic Byte (0x42 = Daten gültig)
```

### WiFi-Scan

Der ESP scannt nach verfügbaren 2.4 GHz Netzwerken:
- **Asynchroner Scan:** Keine Blockierung des Systems
- **Polling:** Browser fragt mehrmals nach bis Ergebnisse da sind
- **Timeout:** Max. 10 Sekunden
- **Sortierung:** Nach Signalstärke (stärkste zuerst)

### Verbindungs-Timeout

Beim Verbinden wartet der ESP:
- **Config Portal:** 15 Sekunden
- **Startup:** 20 Sekunden
- Bei Timeout → Config Portal starten

---

## 📊 Status-API

### `GET /wifi/status`

Gibt den aktuellen WiFi-Status zurück:

```json
{
  "connected": true,
  "ssid": "MeinWLAN",
  "ip": "192.168.1.100",
  "rssi": -45,
  "mode": "STA"
}
```

Oder im AP-Modus:

```json
{
  "connected": false,
  "mode": "AP",
  "ap_ssid": "Rundenzaehler-Setup",
  "ap_ip": "192.168.4.1"
}
```

### `GET /wifi/scan`

Startet/liefert WiFi-Scan:

**Während Scan läuft:**
```json
{
  "status": "scanning",
  "message": "Scan läuft..."
}
```

**Nach Scan:**
```json
{
  "status": "complete",
  "networks": [
    {
      "ssid": "MeinWLAN",
      "rssi": -45,
      "encryption": "secured"
    }
  ]
}
```

### `POST /wifi/save`

Speichert WiFi-Credentials:

**Request:**
```
POST /wifi/save
Content-Type: application/x-www-form-urlencoded

ssid=MeinWLAN&password=GeheimesPasswort
```

**Response bei Erfolg:**
```json
{
  "success": true,
  "message": "Erfolgreich verbunden",
  "ssid": "MeinWLAN",
  "ip": "192.168.1.100"
}
```

**Response bei Fehler:**
```json
{
  "success": false,
  "message": "Verbindung fehlgeschlagen"
}
```

---

## 🔍 Debug-Ausgabe

### Erfolgreiche Verbindung

```
=== SlotRundenzähler ESP8266 ===

=== WiFi Verbindung starten ===
Gespeicherte WiFi-Daten gefunden: MeinWLAN
Verbinde mit WiFi: MeinWLAN
..........
✓ WiFi erfolgreich verbunden
IP Adresse: 192.168.1.100
Wi-Fi Channel: 6
MAC Address: XX:XX:XX:XX:XX:XX
mDNS gestartet: http://rundenzaehler.local
```

### Config Portal Modus

```
=== WiFi Verbindung starten ===
ℹ Keine gespeicherten WiFi-Daten gefunden
⚠ Keine WiFi-Verbindung möglich!
→ Starte Konfigurations-Portal
Starte Config Portal...
AP IP Adresse: 192.168.4.1
Verbinde dich mit dem WiFi 'Rundenzaehler-Setup'
Passwort: 12345678
Dann öffne http://192.168.4.1/wifi/config
```

### Scan-Vorgang

```
WiFi Config Page angefordert
WiFi Scan angefordert
Starte neuen WiFi Scan...
WiFi Scan angefordert
WiFi Scan angefordert
Scan abgeschlossen. 5 Netzwerke gefunden
```

### Speichern & Verbinden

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

---

## ❓ Häufige Fragen

### Kann ich mehrere WLANs speichern?

Aktuell: **Nein.** Es kann nur ein WLAN gespeichert werden.

Aber: Du kannst es jederzeit zur Laufzeit ändern!

### Funktioniert es mit 5 GHz WLAN?

**Nein.** Der ESP8266 unterstützt nur **2.4 GHz**.

Stelle sicher, dass dein Router ein 2.4 GHz Netzwerk bereitstellt.

### Was passiert wenn das WLAN nicht mehr verfügbar ist?

Der ESP versucht weiterhin zu verbinden. Du hast zwei Optionen:

1. **WLAN wieder verfügbar machen** → ESP verbindet sich automatisch
2. **WiFi-Config löschen** → Config Portal startet beim nächsten Boot

### Kann ich das Setup-WiFi umbenennen?

Ja! In `src/web_handlers.cpp` die Zeile ändern:

```cpp
WiFi.softAP("Rundenzaehler-Setup", "12345678");
```

Zu z.B.:

```cpp
WiFi.softAP("MeinEigenerName", "NeuesPasswort123");
```

### Ist die Verbindung sicher?

- **Config Portal:** Nur durch Passwort geschützt
- **Übertragung:** Unverschlüsselt (HTTP)
- **Empfehlung:** Nur in vertrauenswürdigen Netzwerken verwenden

Das Passwort wird im EEPROM gespeichert, aber nicht verschlüsselt.

---

## 🎯 Zusammenfassung

✅ **WiFi zur Laufzeit konfigurierbar** - kein Flashen nötig
✅ **Automatischer Config Portal** - startet wenn keine Verbindung möglich
✅ **Mobile-freundlich** - funktioniert auf iPad, iPhone, Android
✅ **Netzwerk-Scan** - zeigt verfügbare WLANs an
✅ **Persistente Speicherung** - Daten bleiben erhalten
✅ **Einfaches Ändern** - WLAN jederzeit wechselbar
✅ **Status-API** - aktueller Verbindungsstatus abrufbar

---

Viel Erfolg! 🚀


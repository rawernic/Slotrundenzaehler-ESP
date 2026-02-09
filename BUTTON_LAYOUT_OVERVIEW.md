# 🎯 Neue Button-Anordnung - Schnellübersicht

## ✅ Fertig implementiert!

Audio- und WiFi-Buttons sind jetzt in der **Fußleiste**.

---

## 📐 Layout

```
╔═══════════════════════════════════════════════════════════╗
║                      KOPFZEILE                            ║
║  Modus       [▶]    [⏹]                 Message          ║
║              (zentriert)                                  ║
╚═══════════════════════════════════════════════════════════╝

╔═══════════════════════════════════════════════════════════╗
║                    DATEN-BEREICH                          ║
║                                                           ║
║   Lane 1              vs              Lane 2             ║
║   Runden                              Runden              ║
║   Zeiten                              Zeiten              ║
║                                                           ║
╚═══════════════════════════════════════════════════════════╝

╔═══════════════════════════════════════════════════════════╗
║                      FUßLEISTE                            ║
║                                                           ║
║  [👤 Fahrer1]  [⏰ 5 Min]  [🔄 20 Runden]  [⚡ Schnellste]║
║                                                           ║
║  [∞ Training]  [👤 Fahrer2]  [🔊 Audio]  [📶 WiFi]      ║
║                                  🔴/🟢       🔴/🟢         ║
║                               (Status-Indikatoren)        ║
╚═══════════════════════════════════════════════════════════╝
```

---

## 🎛️ Button-Funktionen

### Kopfzeile (3 Elemente):
| Element | Funktion |
|--------|----------|
| Modus | Status-Anzeige (Text) |
| ▶ | Play/Pause (zentriert) |
| ⏹ | Stop/Reset (zentriert) |
| Message | Status-Nachricht (rechts) |

### Fußleiste (8 Buttons):

#### Obere Reihe:
| Button | Icon | Funktion |
|--------|------|----------|
| **Fahrer1** | 👤 | Name Fahrer 1 ändern |
| **5 Minuten** | ⏰ | Zeitrennen-Modus |
| **20 Runden** | 🔄 | Rundenrennen-Modus |
| **Schnellste** | ⚡ | Bestzeit anzeigen |

#### Untere Reihe:
| Button | Icon | Funktion | Status |
|--------|------|----------|--------|
| **Training** | ∞ | Trainings-Modus | - |
| **Fahrer2** | 👤 | Name Fahrer 2 ändern | - |
| **Audio** | 🔊 | Audio an/aus | 🔴/🟢 |
| **WiFi** | 📶 | WiFi konfigurieren | 🔴/🟢 |

---

## 🔊 Audio-Button Status

```
┌──────────┐         ┌──────────┐
│ 🔴       │  Click  │ 🟢       │
│ volume_  │  ───►   │ volume_  │
│   off    │         │   up     │
│  Audio   │         │  Audio   │
└──────────┘         └──────────┘
   Aus                   An
```

## 📶 WiFi-Button Status

```
┌──────────┐                    ┌──────────┐
│ 🔴       │  Verbindung wird  │ 🟢       │
│  wifi    │  ───────────────►  │  wifi    │
│  WiFi    │    hergestellt     │  WiFi    │
└──────────┘                    └──────────┘
Nicht verbunden              Verbunden
                           (zeigt SSID im Tooltip)

Status wird automatisch alle 30 Sekunden aktualisiert
```

---

## 📱 iPad/Mobile Layout

Buttons passen sich automatisch an:
- ✅ 2 Reihen à 4 Buttons
- ✅ Touch-optimierte Größe
- ✅ Responsive auf allen Bildschirmgrößen
- ✅ Vollbild-Modus kompatibel

---

## 🚀 Schnellstart

```bash
# Flashen
pio run -e esp12e -t upload

# Öffnen auf iPad
http://rundenzaehler.local

# Audio aktivieren
Fußleiste → 🔊 Audio Button antippen

# WiFi konfigurieren
Fußleiste → 📶 WiFi Button antippen
```

---

**Alles an seinem Platz! ✨**


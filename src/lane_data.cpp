#include "lane_data.h"
#include "espnow_comm.h"

// Globale Instanzen
LaneData lane1;
LaneData lane2;
RaceStatus raceStatus;

//////////////////////////////////////////////////////////////////////////////////////////
// LaneData Implementation
//////////////////////////////////////////////////////////////////////////////////////////

void LaneData::reset() {
    for (int k = 0; k < MAX_LAPS; k++) {
        laps[k] = 0;
    }
    for (int k = 0; k < MAX_LAP_PARTS; k++) {
        lapParts[k] = 0;
    }
    totalTime = 0;
    lapCount = 0;
    fastestLap = 0;
    averageLap = 0;
    previousTime = 0;
    newFastestLap = false;
    newLapRecorded = false;
}

void LaneData::recordLap(unsigned long currentTime) {
    unsigned long lapTime = currentTime - previousTime;

    if (previousTime == 0) {
        previousTime = currentTime;
        return;
    }
    if (lapTime < MIN_RUNDEN_ZEIT) return;

    previousTime = currentTime;

    // Rundenzeiten verschieben
    for (int k = MAX_LAPS - 1; k > 0; k--) {
        laps[k] = laps[k - 1];
    }
    laps[0] = lapTime;

    // Lap-Parts zurücksetzen
    for (int k = 0; k < MAX_LAP_PARTS; k++) {
        lapParts[k] = 0;
    }

    totalTime += lapTime;
    lapCount++;
    averageLap = totalTime / lapCount;

    // Flag setzen dass eine neue Runde gemessen wurde
    newLapRecorded = true;

    // Prüfe ob neue schnellste Runde
    if (fastestLap == 0 || fastestLap > lapTime) {
        fastestLap = lapTime;
        newFastestLap = true;  // Flag setzen für Sound
        Serial.print("Neue schnellste Runde! ");
        Serial.println(lapTime);
    }

    // Hinweis: Rennende wird in web_handlers.cpp geprüft, damit der Gewinner ermittelt werden kann
}

void LaneData::recordLapPart(unsigned long time) {
    // Zwischenzeiten verschieben
    for (int k = MAX_LAP_PARTS - 1; k > 0; k--) {
        lapParts[k] = lapParts[k - 1];
    }
    lapParts[0] = time;
}

//////////////////////////////////////////////////////////////////////////////////////////
// RaceStatus Implementation
//////////////////////////////////////////////////////////////////////////////////////////

void RaceStatus::reset() {
    paused = true;
    raceFinished = false;
    targetLaps = 0;
    targetTime = 0;
    startTime = 0;
    runTime = 0;
}

void RaceStatus::togglePlayPause() {
    if (!paused) {
        paused = true;
    } else {
        startTime = millis();
        paused = false;
        raceFinished = false;  // Reset beim Neustart
    }
}

//////////////////////////////////////////////////////////////////////////////////////////
// Hilfsfunktionen
//////////////////////////////////////////////////////////////////////////////////////////

String getTimeString(unsigned long millis_) {
    unsigned long allSeconds = millis_ / 1000;
    int runHours = allSeconds / 3600;
    int secsRemaining = allSeconds % 3600;
    int runMinutes = secsRemaining / 60;
    int runSeconds = secsRemaining % 60;

    char buf[30];
    sprintf(buf, "%02d:%02d:%02ds", runHours, runMinutes, runSeconds);
    return buf;
}

String getSecString(unsigned long millis_) {
    unsigned long allSeconds = millis_ / 1000;
    int milliSecs = millis_ % 1000;

    char buf[30];
    sprintf(buf, "%lu.%03ds", allSeconds, milliSecs);
    return buf;
}

//////////////////////////////////////////////////////////////////////////////////////////
// Lane Time Offset
//////////////////////////////////////////////////////////////////////////////////////////

void setLaneTimeOffset(int lane, unsigned long offset) {
    if (lane == 1) {
        lane1.previousTime = offset;
    } else if (lane == 2) {
        lane2.previousTime = offset;
    }
}

//////////////////////////////////////////////////////////////////////////////////////////
// Interrupt Service Routines
//////////////////////////////////////////////////////////////////////////////////////////

// Entprellung: Zeitpunkt des letzten gültigen Impulses pro Lane
static volatile unsigned long lastTriggerLane1 = 0;
static volatile unsigned long lastTriggerLane2 = 0;
static const unsigned long DEBOUNCE_TIME_MS = 1000;  // 1 Sekunde Entprellzeit

// Letzte Durchfahrt pro Lane - unabhängig vom Rennstatus, für ESP-NOW Rundenzeit
static volatile unsigned long lastPassLane1 = 0;
static volatile unsigned long lastPassLane2 = 0;

// Stoerimpuls-Filter: Nach der steigenden Flanke muss der Eingang mindestens
// GLITCH_CHECK_US lang HIGH bleiben. Kurze Spitzen (Uebersprechen von der
// anderen Sensorleitung beim Durchfahren, Stoerungen von Motor oder WLAN-
// Sendeburst) sind nur wenige Mikrosekunden lang und loesten bisher eine
// Phantom-Runde aus. Eine echte Durchfahrt haelt den Pegel deutlich laenger.
// Prellt eine echte Flanke, loest die naechste Flanke den Interrupt erneut aus.
// Schleifschlitten ca. 1,5 cm, hoechstens ca. 10 km/h (2,8 m/s) -> der Strahl
// ist mindestens ca. 5 ms unterbrochen; 1 ms laesst also reichlich Reserve.
static const unsigned long GLITCH_CHECK_US = 1000;

// Verworfene Stoerimpulse und fast gleichzeitige Ausloesungen beider Spuren
// (zur Diagnose, Ausgabe in reportSensorStats() im Loop)
static volatile uint32_t glitchCount[2] = {0, 0};
static volatile uint32_t nearSimultaneous = 0;
static const unsigned long NEAR_SIMULTANEOUS_MS = 30;

static bool IRAM_ATTR pulseIsStable(uint8_t pin) {
    const unsigned long start = micros();
    while (micros() - start < GLITCH_CHECK_US) {
        if (digitalRead(pin) == LOW) return false;
    }
    return true;
}

// Rundenzeit immer messen und per ESP-NOW senden - egal in welchem Modus (Pause, Training, Rennen)
static inline void IRAM_ATTR broadcastRawLap(byte lane, volatile unsigned long &lastPass, unsigned long currentTime) {
    if (lastPass > 0 && currentTime - lastPass >= MIN_RUNDEN_ZEIT) {
        broadcastEspNowData(lane, currentTime - lastPass);
    }
    lastPass = currentTime;
}

IRAM_ATTR void ZeitMessung_1() {
    unsigned long currentTime = millis();

    // Entprellung: Ignoriere Impulse innerhalb von 1 Sekunde
    if (currentTime - lastTriggerLane1 < DEBOUNCE_TIME_MS) return;

    // Stoerimpuls? Dann weder zaehlen noch die Entprellzeit starten
    if (!pulseIsStable(SENSOR_1_PIN)) {
        glitchCount[0]++;
        return;
    }
    if (lastTriggerLane2 > 0 && currentTime - lastTriggerLane2 < NEAR_SIMULTANEOUS_MS) {
        nearSimultaneous++;
    }
    lastTriggerLane1 = currentTime;

    broadcastRawLap(1, lastPassLane1, currentTime);

    // Rennauswertung nur wenn das Rennen läuft
    if (raceStatus.paused) return;

    lane1.recordLap(currentTime);

    // Rückstandsberechnung
    if (lane1.lapCount > lane2.lapCount) {
        // Lane 1 liegt vorne - setze neuen Startzeitpunkt für Rückstandsmessung
        // Lane 1 hat keinen Rückstand
        lane1.lapParts[0] = 0;
        lane1.lapParts[1] = 0;
    } else {
        // Lane 1 liegt zurück oder hat ausgeglichen - berechne Rückstand
        unsigned long oldGap = lane1.lapParts[0];
        unsigned long newGap = (unsigned long)abs((long)(currentTime - lane2.previousTime));
        lane1.lapParts[0] = newGap;

        // Delta berechnen (Veränderung des Rückstands)
        if (oldGap > 0) {
            lane1.lapParts[1] = (unsigned long)abs((long)(newGap - oldGap));
        }

        // Lane 2 hat keinen Rückstand (sie liegt vorne oder ist gleichauf)
        lane2.lapParts[0] = 0;
        lane2.lapParts[1] = 0;
    }
}

IRAM_ATTR void ZeitMessung_2() {
    unsigned long currentTime = millis();

    // Entprellung: Ignoriere Impulse innerhalb von 1 Sekunde
    if (currentTime - lastTriggerLane2 < DEBOUNCE_TIME_MS) return;

    // Stoerimpuls? Dann weder zaehlen noch die Entprellzeit starten
    if (!pulseIsStable(SENSOR_2_PIN)) {
        glitchCount[1]++;
        return;
    }
    if (lastTriggerLane1 > 0 && currentTime - lastTriggerLane1 < NEAR_SIMULTANEOUS_MS) {
        nearSimultaneous++;
    }
    lastTriggerLane2 = currentTime;

    broadcastRawLap(2, lastPassLane2, currentTime);

    // Rennauswertung nur wenn das Rennen läuft
    if (raceStatus.paused) return;

    lane2.recordLap(currentTime);

    // Rückstandsberechnung
    if (lane2.lapCount > lane1.lapCount) {
        // Lane 2 liegt vorne - setze neuen Startzeitpunkt für Rückstandsmessung
        // Lane 2 hat keinen Rückstand
        lane2.lapParts[0] = 0;
        lane2.lapParts[1] = 0;
    } else {
        // Lane 2 liegt zurück oder hat ausgeglichen - berechne Rückstand
        unsigned long oldGap = lane2.lapParts[0];
        unsigned long newGap = (unsigned long)abs((long)(currentTime - lane1.previousTime));
        lane2.lapParts[0] = newGap;

        // Delta berechnen (Veränderung des Rückstands)
        if (oldGap > 0) {
            lane2.lapParts[1] = (unsigned long)abs((long)(newGap - oldGap));
        }

        // Lane 1 hat keinen Rückstand (sie liegt vorne oder ist gleichauf)
        lane1.lapParts[0] = 0;
        lane1.lapParts[1] = 0;
    }
}

//////////////////////////////////////////////////////////////////////////////////////////
// Diagnose der Lichtschranken (aus dem Loop aufrufen)
//////////////////////////////////////////////////////////////////////////////////////////

void reportSensorStats() {
    static uint32_t lastGlitch[2] = {0, 0};
    static uint32_t lastNear = 0;

    for (int i = 0; i < 2; i++) {
        const uint32_t n = glitchCount[i];
        if (n != lastGlitch[i]) {
            Serial.printf("Lane %d: Stoerimpuls verworfen (gesamt %lu)\n", i + 1, (unsigned long)n);
            lastGlitch[i] = n;
        }
    }
    const uint32_t near = nearSimultaneous;
    if (near != lastNear) {
        // Echt moeglich (Kopf-an-Kopf), gehaeuft aber ein Hinweis auf Uebersprechen
        Serial.printf("Beide Spuren innerhalb %lu ms ausgeloest (gesamt %lu)\n",
                      NEAR_SIMULTANEOUS_MS, (unsigned long)near);
        lastNear = near;
    }
}

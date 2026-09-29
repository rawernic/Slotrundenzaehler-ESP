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
    for (int k = MAX_LAPS - 1; k >= 0; k--) {
        laps[k + 1] = laps[k];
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

#include "uart_comm.h"
#include "cutting_logic.h" // <-- The new S-Curve/Pneumatic slicing engine!
#include "motor_ctrl.h"
#include "config.h"
#include <ArduinoJson.h>

void initUART() {
    SERIAL_UI.begin(UI_BAUD);
    // Give the ESP32-P4 a moment to wake up, then announce we are ready
    delay(100);
    sendEvent("BOOT", "RUMBA32 Core Ready");
}

void processUARTCommands() {
    if (SERIAL_UI.available()) {
        StaticJsonDocument<512> doc;
        DeserializationError error = deserializeJson(doc, SERIAL_UI);

        if (error) {
            sendEvent("ERROR", "JSON Parse Failed");
            return;
        }

        const char* cmd = doc["cmd"];

        // 1. Manual Jog (from Diagnostics/Manual Screen)
        if (strcmp(cmd, "SET_MOTOR") == 0) {
            const char* motorStr = doc["motor"];
            const char* dirStr = doc["dir"];
            float speed = doc["speed"];

            rumba_motor_t m = MOTOR_CARRIAGE;
            if (strcmp(motorStr, "FEED") == 0) m = MOTOR_FEED;
            else if (strcmp(motorStr, "THICKNESS") == 0) m = MOTOR_THICKNESS;
            else if (strcmp(motorStr, "CONVEYOR") == 0) m = MOTOR_CONVEYOR;
            else if (strcmp(motorStr, "DEFLECT") == 0) m = MOTOR_DEFLECT;
            else if (strcmp(motorStr, "CHAIN") == 0) m = MOTOR_CHAIN;

            rumba_dir_t d = DIR_STOP;
            if (strcmp(dirStr, "FORWARD") == 0) d = DIR_FORWARD;
            else if (strcmp(dirStr, "REVERSE") == 0) d = DIR_REVERSE;

            setMotor(m, speed, d);
        }

        // 2. Start Automatic Slicing (from Operate Screen START button)
        else if (strcmp(cmd, "RUN_RECIPE") == 0) {
            // Pull the requested thickness and speed, or use safe defaults
            uint16_t thickness = doc["thickness"] | 15; // e.g., 15 tenths = 1.5mm
            float conv_speed = doc["conv_speed"] | 0.35f;
            
            startSingleSlice(thickness, conv_speed);
        }

        // 3. Stop Everything (from STOP button or UI UI E-Stop)
        else if (strcmp(cmd, "STOP_RECIPE") == 0 || strcmp(cmd, "EMERGENCY_STOP") == 0) {
            stopSlicingImmediately();
        }
    }
}

void sendStatus(bool isCutting) {
    StaticJsonDocument<256> doc;
    doc["type"] = "status";
    doc["cutting"] = isCutting;
    serializeJson(doc, SERIAL_UI);
    SERIAL_UI.println();
}

void sendEvent(const char* event_type, const char* msg) {
    StaticJsonDocument<128> doc;
    doc["evt"] = event_type;
    if (strlen(msg) > 0) doc["msg"] = msg;
    serializeJson(doc, SERIAL_UI);
    SERIAL_UI.println();
}
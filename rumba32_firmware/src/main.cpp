#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include "config.h"
#include "motor_ctrl.h"
#include "uart_comm.h"
#include "cutting_logic.h"

// --- Global PWM Driver (Externed in motor_ctrl.h) ---
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(PCA9685_ADDR);

void setup() {
    // 1. Initialize Communications (Sends BOOT signal to ESP32-P4)
    initUART();
    
    // 2. Initialize Hardware I2C for PCA9685
    Wire.setSDA(PIN_I2C_SDA);
    Wire.setSCL(PIN_I2C_SCL);
    Wire.begin();

    pwm.begin();
    pwm.setOscillatorFrequency(27000000);
    pwm.setPWMFreq(PCA9685_FREQ); 

    // 3. Initialize Motors & Cutting Engine
    initMotors(&pwm);
    initCuttingLogic();

    // 4. Setup Safety & Sense Pins
    pinMode(PIN_ESTOP, INPUT_PULLUP);
    pinMode(PIN_SAFETY_LOOP, INPUT_PULLUP);
    pinMode(PIN_BLADE_SENSE, INPUT_PULLUP); 
    pinMode(PIN_GREEN_BUTTON, INPUT_PULLUP); 

    // 5. Setup Endstops (NPN Hall Effect)
    pinMode(PIN_HOME_SENSOR, INPUT_PULLUP);
    pinMode(PIN_FEED_START, INPUT_PULLUP);
    pinMode(PIN_FEED_END, INPUT_PULLUP);
    pinMode(PIN_THICK_START, INPUT_PULLUP);
    pinMode(PIN_THICK_END, INPUT_PULLUP);

    // 6. Setup Relays/Contactors
    pinMode(PIN_HEATER_BLADE, OUTPUT);
    digitalWrite(PIN_HEATER_BLADE, LOW); // Ensure blade is off at boot
}

void loop() {
    // --- A. HARDWARE SAFETY CHECK ---
    // Immediate halt if E-Stop active or Red Button Loop is open
    if (digitalRead(PIN_ESTOP) == LOW || digitalRead(PIN_SAFETY_LOOP) == LOW) {
        stopAllMotors();
        digitalWrite(PIN_HEATER_BLADE, LOW); // Kill blade
        
        // Force PCA9685 to 0% duty cycle as hard redundancy
        for (uint8_t i = 0; i < 16; i++) {
            pwm.setPWM(i, 0, 4096); 
        }
        
        // Reset state machine so it doesn't resume when E-stop is released
        initCuttingLogic(); 
        return; 
    }

    // --- B. COMMAND PROCESSING ---
    // Listens for JSON from ESP32-P4 (e.g., SET_MOTOR, RUN_RECIPE)
    processUARTCommands();

    // --- C. AUTOMATION ENGINE ---
    // Handles sinusoidal math, double solenoids, and timing non-blockingly
    processSlicingTask();

    // --- D. STATUS BROADCAST (Every 500ms) ---
    static uint32_t last_stat = 0;
    if (millis() - last_stat > 500) {
        last_stat = millis();
        
        // Read the optoisolated blade contactor state
        bool contactor_active = (digitalRead(PIN_BLADE_SENSE) == LOW);
        
        // Broadcast to UI so your screen shows "Blade Spinning"
        sendStatus(contactor_active);
    }
}
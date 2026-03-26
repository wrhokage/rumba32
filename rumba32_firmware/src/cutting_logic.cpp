#include "cutting_logic.h"
#include "motor_ctrl.h"
#include "config.h"
#include "uart_comm.h" // Needed to send the SLICE_DONE event back to ESP32
#include <math.h>      // Required for sin() and PI

// --- State Machine Definitions ---
enum CuttingState {
    IDLE,
    BLADE_START,
    FEEDING,
    SLICING_STROKE,
    DEFLECT_DOWN,
    DEFLECT_UP,
    CYCLE_COMPLETE
};

static CuttingState currentState = IDLE;
static uint32_t stepStartTime = 0;
static uint16_t savedThickness = 0;
static float savedConvSpeed = 0.0f;

// --- Core Control Functions ---

void initCuttingLogic() {
    currentState = IDLE;
}

void startSingleSlice(uint16_t thickness_tenths, float conveyor_speed) {
    if (currentState != IDLE) return; // Don't interrupt an active slice

    savedThickness = thickness_tenths;
    savedConvSpeed = conveyor_speed;
    
    currentState = BLADE_START; // Kick off the state machine
}

void stopSlicingImmediately() {
    currentState = IDLE;
    stopAllMotors();
    digitalWrite(PIN_HEATER_BLADE, LOW); // Instantly cut blade power
    
    // Ensure both pneumatic solenoids are de-energized
    pwm.setPWM(CH_DEFLECT_FWD, 0, 4096);
    pwm.setPWM(CH_DEFLECT_REV, 0, 4096);
}

// --- The Non-Blocking Engine (Called every loop) ---

void processSlicingTask() {
    if (currentState == IDLE) return;

    switch (currentState) {
        case BLADE_START:
            // 1. Turn on Slicer via Heater Pin
            digitalWrite(PIN_HEATER_BLADE, HIGH);
            
            // Start conveyor belt if requested
            if (savedConvSpeed > 0.1f) {
                setMotor(MOTOR_CONVEYOR, savedConvSpeed, DIR_FORWARD);
            }
            
            stepStartTime = millis();
            currentState = FEEDING;
            break;

        case FEEDING:
            // 2. Move Feed motor based on thickness (Calibrated: 50ms per 0.1mm)
            setMotor(MOTOR_FEED, 0.5f, DIR_FORWARD);
            if (millis() - stepStartTime > (savedThickness * 50)) {
                stopMotor(MOTOR_FEED);
                
                // Start the chain right before the carriage moves
                setMotor(MOTOR_CHAIN, 0.6f, DIR_FORWARD); 
                currentState = SLICING_STROKE;
                stepStartTime = millis();
            }
            break;

        case SLICING_STROKE:
            {
                // 3a. Check for Home Sensor FIRST (Safety & completion)
                if (digitalRead(PIN_HOME_SENSOR) == LOW) {
                    stopMotor(MOTOR_CARRIAGE);
                    stopMotor(MOTOR_CHAIN);
                    currentState = DEFLECT_DOWN;
                    stepStartTime = millis();
                    break;
                }

                // 3b. Calculate Sinusoidal Speed Profile (Update I2C every 20ms)
                static uint32_t lastSpeedUpdate = 0;
                uint32_t now = millis();
                
                if (now - lastSpeedUpdate > 20) {
                    lastSpeedUpdate = now;
                    
                    uint32_t elapsed = now - stepStartTime;
                    float expected_duration = 1500.0f; // Calibrate: Expected stroke time in ms
                    
                    float progress = (float)elapsed / expected_duration;
                    if (progress > 1.0f) progress = 1.0f; // Cap at 1.0 to prevent negative speeds

                    // Calculate sine multiplier (0.0 -> 1.0 -> 0.0)
                    float sine_curve = sin(progress * PI);

                    // Map to physical PWM speeds
                    // min_speed ensures enough torque to hit the endstop without stalling
                    float min_speed = 0.2f;
                    float max_speed = 0.9f;
                    float dynamic_speed = min_speed + (sine_curve * (max_speed - min_speed));

                    setMotor(MOTOR_CARRIAGE, dynamic_speed, DIR_FORWARD);
                }
            }
            break;

       case DEFLECT_DOWN:
            // 4. Fire Solenoid A (Down) to drop meat to conveyor
            pwm.setPWM(CH_DEFLECT_FWD, 4096, 0); // Coil A ON (100% duty)
            pwm.setPWM(CH_DEFLECT_REV, 0, 4096); // Coil B OFF
            
            if (millis() - stepStartTime > 300) { // 300ms pulse is usually enough to shift the spool
                currentState = DEFLECT_UP;
                stepStartTime = millis();
            }
            break;

        case DEFLECT_UP:
            // 5. Fire Solenoid B (Up) to return to initial position
            pwm.setPWM(CH_DEFLECT_FWD, 0, 4096); // Coil A OFF
            pwm.setPWM(CH_DEFLECT_REV, 4096, 0); // Coil B ON
            
            if (millis() - stepStartTime > 300) {
                pwm.setPWM(CH_DEFLECT_REV, 0, 4096); // Both OFF (Double solenoid stays put)
                currentState = CYCLE_COMPLETE;
            }
            break;

        case CYCLE_COMPLETE:
            // 6. Finish up and notify UI
            sendEvent("SLICE_DONE", "Cycle Finished");
            digitalWrite(PIN_HEATER_BLADE, LOW); // Turn off blade
            stopMotor(MOTOR_CONVEYOR);           // Stop belt
            currentState = IDLE;
            break;
    }
}
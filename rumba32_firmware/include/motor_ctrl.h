#ifndef MOTOR_CTRL_H
#define MOTOR_CTRL_H

#include <Arduino.h>
#include <Adafruit_PWMServoDriver.h>

// --- Expose the global PWM object for the Pneumatic Solenoids ---
extern Adafruit_PWMServoDriver pwm;

// --- Enums ---
typedef enum {
    MOTOR_CARRIAGE,
    MOTOR_FEED,
    MOTOR_THICKNESS,
    MOTOR_CONVEYOR,
    MOTOR_DEFLECT, // Kept so ESP32-P4 manual jog commands still parse cleanly
    MOTOR_CHAIN
} rumba_motor_t;

typedef enum {
    DIR_FORWARD,
    DIR_REVERSE,
    DIR_STOP
} rumba_dir_t;

// --- Core Motor Functions ---
void initMotors(Adafruit_PWMServoDriver* driver);
void setMotor(rumba_motor_t motor, float speed, rumba_dir_t dir);
void stopMotor(rumba_motor_t motor);
void stopAllMotors();

#endif
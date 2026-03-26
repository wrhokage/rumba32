#include "motor_ctrl.h"
#include "config.h"

// Initialize driver pointer if needed (already set up in main)
void initMotors(Adafruit_PWMServoDriver* driver) {
    // Left blank intentionally as we use the extern 'pwm' object directly
}

void setMotor(rumba_motor_t motor, float speed, rumba_dir_t dir) {
    // Convert float (0.0 to 1.0) into 12-bit PWM duty cycle (0 to 4095)
    uint16_t duty = (uint16_t)(speed * 4095.0f);
    uint8_t ch_fwd = 255, ch_rev = 255;
    
    switch (motor) {
        case MOTOR_CARRIAGE:  ch_fwd = CH_CARRIAGE_FWD; ch_rev = CH_CARRIAGE_REV; break;
        case MOTOR_FEED:      ch_fwd = CH_FEED_FWD;     ch_rev = CH_FEED_REV;     break;
        case MOTOR_THICKNESS: ch_fwd = CH_THICK_FWD;    ch_rev = CH_THICK_REV;    break;
        case MOTOR_CONVEYOR:  ch_fwd = CH_CONV_FWD;     ch_rev = CH_CONV_REV;     break;
        case MOTOR_DEFLECT:   ch_fwd = CH_DEFLECT_FWD;  ch_rev = CH_DEFLECT_REV;  break;
        case MOTOR_CHAIN:     ch_fwd = CH_CHAIN_FWD;    ch_rev = CH_CHAIN_REV;    break;
        default: return;
    }

    // Safety: If unused channels are set to 255, don't write to them
    if (ch_fwd == 255 || ch_rev == 255) return;

    if (dir == DIR_FORWARD) {
        pwm.setPWM(ch_fwd, 0, duty);
        pwm.setPWM(ch_rev, 0, 4096); // 4096 is the PCA9685 command for "Fully OFF"
    } 
    else if (dir == DIR_REVERSE) {
        pwm.setPWM(ch_fwd, 0, 4096);
        pwm.setPWM(ch_rev, 0, duty);
    } 
    else { // DIR_STOP
        pwm.setPWM(ch_fwd, 0, 4096);
        pwm.setPWM(ch_rev, 0, 4096);
    }
}

void stopMotor(rumba_motor_t motor) {
    setMotor(motor, 0.0f, DIR_STOP);
}

void stopAllMotors() {
    stopMotor(MOTOR_CARRIAGE);
    stopMotor(MOTOR_FEED);
    stopMotor(MOTOR_THICKNESS);
    stopMotor(MOTOR_CONVEYOR);
    stopMotor(MOTOR_DEFLECT);
    stopMotor(MOTOR_CHAIN);
}
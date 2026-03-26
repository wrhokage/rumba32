#ifndef CONFIG_H
#define CONFIG_H

#include "pins_RUMBA32_CUSTOM.h"

// --- System Communication ---
#define SERIAL_UI          Serial1
#define UI_BAUD            115200

// --- PCA9685 PWM Expander Settings ---
#define PCA9685_ADDR       0x40
#define PCA9685_FREQ       1000   // 1kHz frequency for BTS7960 and solenoids

// --- PCA9685 Channel Mapping ---
// These channels align with the physical connections on your 16-channel board
#define CH_CARRIAGE_FWD    0      // S-Curve Carriage Forward
#define CH_CARRIAGE_REV    1      // Carriage Reverse
#define CH_FEED_FWD        2      // Feed Meat Forward
#define CH_FEED_REV        3      // Retract Meat
#define CH_THICK_FWD       4      // Adjust Thickness +
#define CH_THICK_REV       5      // Adjust Thickness -
#define CH_CONV_FWD        6      // Conveyor Belt Forward
#define CH_CONV_REV        7      // Unused (Conveyor is 1-way)
#define CH_DEFLECT_FWD     8      // Solenoid A (Drop Meat)
#define CH_DEFLECT_REV     9      // Solenoid B (Retract)
#define CH_CHAIN_FWD       10     // Chain Catch Forward
#define CH_CHAIN_REV       11     // Unused (Chain is 1-way)

#endif
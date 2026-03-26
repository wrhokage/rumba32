#ifndef PINS_RUMBA32_CUSTOM_H
#define PINS_RUMBA32_CUSTOM_H

#include <Arduino.h>

// --- Communications ---
#define PIN_I2C_SDA         PB7
#define PIN_I2C_SCL         PB6
#define PIN_UART_TX         PA9   // USART1 TX (To ESP32-P4)
#define PIN_UART_RX         PA10  // USART1 RX (To ESP32-P4)

// --- Safety & Control Buttons ---
#define PIN_SAFETY_LOOP     PA0   // X_MIN Header (Red Button NC)
#define PIN_ESTOP           PA1   // X_MAX Header (E-Stop NC)
#define PIN_GREEN_BUTTON    PC5   // NO Pushbutton (Start)

// --- Relays & Opto-Isolators ---
#define PIN_HEATER_BLADE    PE5   // HEATER1 - Slicer Blade Power Trigger
#define PIN_BLADE_SENSE     PB1   // HEATER2 - Opto Collector (Verifies blade is actually on)

// --- Endstops (NPN Hall Effect) ---
#define PIN_HOME_SENSOR     PA8   // Y_MIN Header - Carriage Home
#define PIN_FEED_START      PA11  // Y_MAX Header
#define PIN_FEED_END        PA12  // Z_MIN Header
#define PIN_THICK_START     PA13  // Z_MAX Header
#define PIN_THICK_END       PA14  // E0_DET Header

// --- Motor Enable Pins (Optional depending on your BTS7960 wiring) ---
// If you hardwire the BTS7960 enables to 3.3V/5V, you don't need to drive these in software.
// Kept here for complete documentation based on your CSV.
#define PIN_CARRIAGE_EN     PA2   // X_STEP Header
#define PIN_FEED_EN         PA4   // Y_STEP Header
#define PIN_THICK_EN        PA6   // Z_STEP Header
#define PIN_CONV_EN         PB0   // E0_STEP Header
#define PIN_SOLENOID_EN     PB2   // E1_STEP Header
#define PIN_CHAIN_EN        PB4   // E2_STEP Header

#endif
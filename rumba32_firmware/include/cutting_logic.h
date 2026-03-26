#ifndef CUTTING_LOGIC_H
#define CUTTING_LOGIC_H

#include <Arduino.h>

void initCuttingLogic();
void processSlicingTask(); 
void stopSlicingImmediately();
void startSingleSlice(uint16_t thickness_tenths, float conveyor_speed);

#endif
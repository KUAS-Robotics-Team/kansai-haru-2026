#ifndef CONVEYOR_CONTROL_H
#define CONVEYOR_CONTROL_H

#include <Arduino.h>

// Adjustable speed variables
extern int conveyorHalfSpeed;
extern int conveyorHighSpeed;

// Main update function (call inside loop)
void updateConveyor();

#endif
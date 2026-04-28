#ifndef SERVO_CONTROL_H
#define SERVO_CONTROL_H

#include <Arduino.h>

// initialize servo pins and internal state
void initServos();

// should be called frequently (e.g. every loop) to process PS4 triggers
void updateServos();

#endif // SERVO_CONTROL_H

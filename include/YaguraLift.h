#ifndef YAGURALIFT_H
#define YAGURALIFT_H

#include <Arduino.h>

// Call when a new encoder angle for motor 5 arrives
void updateYaguraEncoder(int32_t newEncoderValue);

// Call from main loop to run the yagura control (Up/Down hold behaviour)
void updateYagura();

#endif

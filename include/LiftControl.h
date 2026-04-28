#ifndef LIFTCONTROL_H
#define LIFTCONTROL_H

#include <Arduino.h>

// Manual control settings (available when SIMPLE_MANUAL_CONTROL is 1)
// You can adjust these from other files if desired.
extern int liftSpeed;
extern int liftDirection;

// Call this whenever you receive new encoder data from CAN
void updateLiftEncoder(int32_t newEncoderValue);

// Call this in your main loop to drive the lift.  Depending on the
// compile‑time flag SIMPLE_MANUAL_CONTROL the function either sends a
// constant current while the Square/Cross buttons are held (the
// behaviour your partner's snippet showed) or it runs a position
// controller that uses encoder updates to move a fixed number of
// rotations each time Square is pressed.
void updateLift();

#endif
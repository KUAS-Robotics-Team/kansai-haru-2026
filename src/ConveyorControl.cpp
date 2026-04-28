#include "ConveyorControl.h"
#include "PS4ControllerHandler.h"
#include "CANBusHandler.h"

// ================= SETTINGS =================

// Change these values for tuning
int conveyorHalfSpeed = 15000;
int conveyorHighSpeed = 8000;
int conveyorReverseSpeed = 8000;  // Speed while moving backward (Circle button held)

// Change to -1 if direction is wrong
int conveyorDirection = -1; // ← Fix direction here

void updateConveyor()
{
    int16_t conveyorCurrent = 0;

    if (PS4.isConnected())
    {
        if (PS4.Circle()) // Circle button held: move backward
        {
            conveyorCurrent = conveyorReverseSpeed * -1;  // negative for reverse
        }
        else if (PS4.L1()) // L1 button
        {
            conveyorCurrent = conveyorHalfSpeed;
        }
        else if (PS4.R1()) // R1 button
        {
            conveyorCurrent = conveyorHighSpeed;
        }
        // else: no button pressed, stop (conveyorCurrent = 0)
    }

    // Apply direction
    conveyorCurrent *= conveyorDirection;

    // Build frame
    byte frame1FF[8] = {0};

    // Motor 0x206 → bytes 2–3
    frame1FF[2] = (conveyorCurrent >> 8) & 0xFF;
    frame1FF[3] = conveyorCurrent & 0xFF;

    sendCANMessage(0x1FF, frame1FF, 8);
}
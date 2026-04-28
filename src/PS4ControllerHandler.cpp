#include "PS4ControllerHandler.h"
#include "MotorControl.h"
#include "ESPNowHandler.h"




int forwardSetpoint = 0;
int sidewaysSetpoint = 0;
int turnSetpoint = 0;

void checkPS4(int speed) {
    if (PS4.isConnected()) {
        forwardSetpoint = map(PS4.LStickY(), -127, 127, -speed, speed);
        sidewaysSetpoint = map(PS4.LStickX(), -127, 127, speed, -speed);
        turnSetpoint = map(PS4.RStickX(), -127, 127, -speed, speed);
        
        if (PS4.Up()) {
            sendFlagState(1);  // Send '1' when Up is pressed (Open)
        } else if (PS4.Down()) {
            sendFlagState(0);  // Send '0' when Down is pressed (Close)
        }
    }

    
}

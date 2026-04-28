#include "MotorRPMReader.h"
#include "config.h"
#include "CANBusHandler.h"
#include "LiftControl.h"  // for updateLiftEncoder
#include "YaguraLift.h"   // for updateYaguraEncoder

MotorRPM motorRPMData = {0, 0, 0, 0, 0, 0, 0, 0};

void updateMotorRPM()
{
    unsigned long rxId;
    unsigned char len = 0;
    unsigned char rxBuf[8];

    if (!digitalRead(canInt))
    {
        CAN0.readMsgBuf(&rxId, &len, rxBuf);

        short rpm = (rxBuf[2] << 8) | rxBuf[3];
        int angle = (rxBuf[0] << 8) | rxBuf[1];

        switch (rxId)
        {
        case 0x201:
            motorRPMData.M1 = rpm;
            break;

        case 0x202:
            motorRPMData.M2 = rpm;
            break;

        case 0x203:
            motorRPMData.M3 = rpm;
            break;

        case 0x204:
            motorRPMData.M4 = rpm;
            break;

        case 0x205:
            motorRPMData.M5 = rpm;
            // the first two bytes of the CAN payload are the encoder angle for motor 5
            updateYaguraEncoder(angle);
            break;

        case 0x206:
            motorRPMData.M6 = rpm;
            break;

        case 0x207:
            motorRPMData.M7 = rpm;
            // the first two bytes of the CAN payload are the encoder angle
            updateLiftEncoder(angle);
            break;

        case 0x208:
            motorRPMData.M8 = rpm;
            break;

        default:
            return;
        }
    }
}
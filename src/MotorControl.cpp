#include "MotorControl.h"
#include "PS4ControllerHandler.h"

void driveWithPid(int forwardSetpoint, int sidewaysSetpoint, int turnSetpoint)
{

    updateMotorRPM();

    float setpointM1 = -(sidewaysSetpoint + forwardSetpoint - turnSetpoint);
    float setpointM2 = -(sidewaysSetpoint - forwardSetpoint - turnSetpoint);
    float setpointM3 = sidewaysSetpoint - forwardSetpoint + turnSetpoint;
    float setpointM4 = sidewaysSetpoint + forwardSetpoint + turnSetpoint;

    float controlM1 = computePid(setpointM1, motorRPMData.M1);
    float controlM2 = computePid(setpointM2, motorRPMData.M2);
    float controlM3 = computePid(setpointM3, motorRPMData.M3);
    float controlM4 = computePid(setpointM4, motorRPMData.M4);

    short speedM1 = (short)controlM1;
    short speedM2 = (short)controlM2;
    short speedM3 = (short)controlM3;
    short speedM4 = (short)controlM4;


    byte data[8] = {speedM1 >> 8, speedM1, speedM2 >> 8, speedM2, speedM3 >> 8, speedM3, speedM4 >> 8, speedM4};

    sendCANMessage(0x200, data, 8);

   /* Serial.print("Setpoints: ");
    Serial.print(setpointM1);
    Serial.print(", ");
    Serial.print(setpointM2);
    Serial.print(", ");
    Serial.print(setpointM3); 
    Serial.print(", ");
    Serial.println(setpointM4);

    Serial.print("Measured RPMs: ");
    Serial.print(motorRPMData.M1);
    Serial.print(", ");
    Serial.print(motorRPMData.M2);
    Serial.print(", ");
    Serial.print(motorRPMData.M3);
    Serial.print(", ");
    Serial.println(motorRPMData.M4);

    Serial.print("PID Outputs: ");
    Serial.print(controlM1);
    Serial.print(", ");
    Serial.print(controlM2);
    Serial.print(", ");
    Serial.print(controlM3);
    Serial.print(", ");
    Serial.println(controlM4);*/
    
}

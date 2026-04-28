#include <Arduino.h>
#include "config.h"
#include "PS4ControllerHandler.h"
#include "BluetoothUtils.h"
#include "MotorControl.h"
#include "CANBusHandler.h"
#include "DisplayHandler.h"
#include "MotorRPMReader.h"
#include <ESPNowHandler.h>
#include "ConveyorControl.h"
#include "LiftControl.h"
#include "YaguraLift.h"
#include "ServoControl.h"  // added for L2/R2 servos

// LiftControl variables
int liftSpeed = 5000;
int liftDirection = 1;

void setup()
{
  Serial.begin(115200);

  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, HIGH);
  delay(50);
  digitalWrite(buzzerPin, LOW);

  if (!initDisplay())
  {
    // Serial.println("Display Initialization Failed!");
  }
  else
  {
    display.setTextSize(1);
    showMessage("System  up");
  }

  if (!initCAN())
  {
    //  Serial.println("CAN Initialization Failed!");
  }

  PS4.begin();
  Serial.print("This device MAC is: ");
  printDeviceAddress();
  // Serial.println("Ready.");
  initESPNow();
  // servo outputs for yagura doors
  initServos();
  // setupGripper();
  delay(1000);
}

void loop()
{
  updateMotorRPM();
  static unsigned long lastBatteryCheck = 0;
  unsigned long currentMillis = millis();
  checkPS4(maxSpeed);
  driveWithPid(forwardSetpoint, sidewaysSetpoint, turnSetpoint);
  updateConveyor();
  updateLift();
  updateYagura();
  updateServos();  // process L2/R2 servo toggles

  if (currentMillis - lastBatteryCheck >= 5000)
  {
    lastBatteryCheck = currentMillis;
    char batteryMessage[30];
    int batteryLevel = map(PS4.Battery(), 0, 15, 0, 100);
    snprintf(batteryMessage, sizeof(batteryMessage), "PS4  Bat: %d%%", batteryLevel);
    showMessage(batteryMessage);
  }
}
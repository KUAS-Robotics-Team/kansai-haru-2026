#include "ServoControl.h"
#include <ESP32Servo.h>
#include "PS4ControllerHandler.h"
#include "config.h"  // grab pin definitions

// servo pin numbers come from config.h (LEFT_SERVO_PIN, RIGHT_SERVO_PIN)

// angles for open/closed positions
#define SERVO_OPEN_ANGLE 0
#define SERVO_CLOSED_ANGLE 60

static Servo leftServo;
static Servo rightServo;

// tracking toggle state and previous button state
static bool leftClosed = false;
static bool rightClosed = false;
static bool l2Prev = false;
static bool r2Prev = false;

void initServos()
{
    // attach servos to pins; ESP32Servo automatically configures the PWM
    leftServo.attach(LEFT_SERVO_PIN);
    rightServo.attach(RIGHT_SERVO_PIN);

    leftServo.write(SERVO_OPEN_ANGLE);
    rightServo.write(SERVO_OPEN_ANGLE);

    Serial.println("Servos initialized: Left on pin " + String(LEFT_SERVO_PIN) + ", Right on pin " + String(RIGHT_SERVO_PIN));
}

void updateServos()
{
    static unsigned long lastDebug = 0;
    unsigned long now = millis();
    if (now - lastDebug >= 500)  // print every 500ms to avoid spam
    {
        lastDebug = now;
        Serial.print("PS4 connected: ");
        Serial.print(PS4.isConnected() ? "YES" : "NO");
        Serial.print(" | L2: ");
        Serial.print(PS4.L2());
        Serial.print(" | R2: ");
        Serial.println(PS4.R2());
    }

    if (!PS4.isConnected())
        return;

    // the API returns 0-1 for triggers; consider pressed if > 0
    bool l2Now = PS4.R2() > 0;
    bool r2Now = PS4.L2() > 0;

    // toggle left servo when L2 goes from unpressed to pressed
    if (l2Now && !l2Prev)
    {
        leftClosed = !leftClosed;
        leftServo.write(leftClosed ? SERVO_CLOSED_ANGLE : SERVO_OPEN_ANGLE);
        Serial.print("Left servo toggled to: ");
        Serial.println(leftClosed ? SERVO_CLOSED_ANGLE : SERVO_OPEN_ANGLE);
    }

    // toggle right servo when R2 goes from unpressed to pressed
    if (r2Now && !r2Prev)
    {
        rightClosed = !rightClosed;
        rightServo.write(rightClosed ? SERVO_CLOSED_ANGLE : SERVO_OPEN_ANGLE);
        Serial.print("Right servo toggled to: ");
        Serial.println(rightClosed ? SERVO_CLOSED_ANGLE : SERVO_OPEN_ANGLE);
    }

    l2Prev = l2Now;
    r2Prev = r2Now;
}

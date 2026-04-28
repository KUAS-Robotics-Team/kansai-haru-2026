#include "YaguraLift.h"
#include "PS4ControllerHandler.h"
#include "CANBusHandler.h"

// Simplified Yagura lift: manual control while buttons held, hold with PID on release
// Uses Up/Down D-pad buttons, sends to motor 5 via CAN ID 0x1FF

#define RAISE_CURRENT 6000
#define LOWER_CURRENT -1500
#define HOLD_TOLERANCE 500

// PID for hold mode
#define HOLD_KP 1.2
#define HOLD_KI 0.001
#define HOLD_KD 0.06
#define HOLD_INTEGRAL_LIMIT 3000

#define ENCODER_PER_REV 8192

// state
static int32_t yaguraEncoder = 0;
static int32_t yaguraTarget = 0;
static bool yaguraInitialized = false;
static bool upLast = false;
static bool downLast = false;
static bool yaguraHold = false;

// PID state
static int32_t yaguraIntegral = 0;
static int32_t yaguraLastError = 0;

void updateYaguraEncoder(int32_t newEncoderValue)
{
    yaguraEncoder = newEncoderValue & (ENCODER_PER_REV - 1);  // raw angle

    if (!yaguraInitialized)
    {
        yaguraTarget = yaguraEncoder;
        yaguraInitialized = true;
    }
}

void updateYagura()
{
    if (!yaguraInitialized)
        return;

    bool upNow = PS4.Up();
    bool downNow = PS4.Down();

    int16_t motorCurrent = 0;

    // Up held: raise
    if (upNow)
    {
        motorCurrent = RAISE_CURRENT;
        yaguraHold = false;
    }
    // Down held: lower
    else if (downNow)
    {
        motorCurrent = LOWER_CURRENT;
        yaguraHold = false;
    }
    // Button released: latch and hold
    else if ((!upNow && upLast) || (!downNow && downLast))
    {
        yaguraTarget = yaguraEncoder;
        yaguraHold = true;
    }

    // Hold PID
    if (yaguraHold && !upNow && !downNow)
    {
        int32_t error = yaguraTarget - yaguraEncoder;

        // integrate with anti-windup
        yaguraIntegral += error;
        if (yaguraIntegral > HOLD_INTEGRAL_LIMIT) yaguraIntegral = HOLD_INTEGRAL_LIMIT;
        if (yaguraIntegral < -HOLD_INTEGRAL_LIMIT) yaguraIntegral = -HOLD_INTEGRAL_LIMIT;

        int32_t derivative = error - yaguraLastError;
        yaguraLastError = error;

        int32_t output = (int32_t)(HOLD_KP * error + HOLD_KI * yaguraIntegral + HOLD_KD * derivative);
        motorCurrent = (int16_t)output;

        // clamp
        if (motorCurrent > 1000) motorCurrent = 1000;
        if (motorCurrent < -1000) motorCurrent = -1000;

        if (abs(error) < HOLD_TOLERANCE)
        {
            motorCurrent = 0;
            yaguraIntegral = 0;
        }
    }
    else if (!yaguraHold)
    {
        // reset PID state
        yaguraIntegral = 0;
        yaguraLastError = 0;
    }

    upLast = upNow;
    downLast = downNow;

    // Build and send CAN frame for motor 5 (bytes 0-1)
    // NOTE: motor 6 uses bytes 2-3 and motor 7 uses bytes 4-5 in this 0x1FF frame.
    byte frame[8] = {0};
    frame[0] = (motorCurrent >> 8) & 0xFF;
    frame[1] = motorCurrent & 0xFF;
    sendCANMessage(0x1FF, frame, 8);
}
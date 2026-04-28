#include "LiftControl.h"
#include "PS4ControllerHandler.h"
#include "CANBusHandler.h"

// ------------------ CONFIGURATION ------------------

// Set this to 1 if you want the lift to behave like your
// partner's snippet (direct current control while button is
// held). 0 enables the original position‑control algorithm
// that uses the encoder.
#define SIMPLE_MANUAL_CONTROL 0

// constants used by the manual mode
// current applied while Square is held (raising)
#define RAISE_CURRENT 10000

// current applied when Cross is held (lowering)
#define LOWER_CURRENT -2000

// how close to target before we stop applying current
#define HOLD_TOLERANCE 500

// PID parameters for hold mode
#define HOLD_KP 0.6    // proportional gain
#define HOLD_KI 0.001  // integral gain
#define HOLD_KD 0.05   // derivative gain
#define HOLD_INTEGRAL_LIMIT 6000  // anti‑windup clamp

// M3508 motor constants (used by encoder)
#define ENCODER_PER_REV 8192
#define GEAR_RATIO 19

// =====================================================

static int32_t currentEncoder = 0;
static int32_t targetPosition = 0;

static bool initialized = false;
static bool squareLastState = false;  // detect when button is released
static bool crossLastState = false;   // detect when Cross is released
static bool inHoldMode = false;       // true when actively holding a position

// PID state for holding
static int32_t holdIntegral = 0;
static int32_t lastHoldError = 0;

// the CAN payload delivers a single‑turn angle (0…ENCODER_PER_REV-1).
// to support multiple rotations we keep an accumulator that is updated
// by integrating the delta between successive readings while taking care
// of the wrap‑around at 0/8191.

void updateLiftEncoder(int32_t newEncoderValue)
{
    // static state for multi‑turn tracking
    static int32_t encoderAccumulator = 0;    // total counts since startup
    static int16_t prevAngle = 0;             // last raw 0‑8191 sample
    static bool firstSample = true;

    // convert the 16‑bit incoming value to our expected range just once
    int16_t angle = newEncoderValue & (ENCODER_PER_REV - 1);

    if (firstSample)
    {
        // initialise the accumulator at zero but remember where we started
        prevAngle = angle;
        encoderAccumulator = 0;
        firstSample = false;
    }
    else
    {
        // compute delta with wrap handling
        int32_t delta = angle - prevAngle;
        if (delta > ENCODER_PER_REV/2)
            delta -= ENCODER_PER_REV;
        else if (delta < -ENCODER_PER_REV/2)
            delta += ENCODER_PER_REV;

        encoderAccumulator += delta;
        prevAngle = angle;
    }

    currentEncoder = encoderAccumulator;

    if (!initialized)
    {
        // hold the current position (zero at startup) as the first target
        targetPosition = currentEncoder;
        initialized = true;
    }
}

void updateLift()
{
#if SIMPLE_MANUAL_CONTROL
    // manual mode doesn't require encoder samples
#else
    if (!initialized)
        return;
#endif

#if SIMPLE_MANUAL_CONTROL
    // simple direct current control while button is held
    int16_t motorCurrent = 0;

    if (PS4.Square()) // move one direction while held
    {
        motorCurrent = liftSpeed * liftDirection;
    }
    else if (PS4.Cross()) // move opposite direction while held
    {
        motorCurrent = -liftSpeed * liftDirection;
    }
    else // no button, stop
    {
        motorCurrent = 0;
    }

    // build and send frame exactly like partner's snippet
    byte frame[8] = {0};
    frame[4] = (motorCurrent >> 8) & 0xFF;
    frame[5] = motorCurrent & 0xFF;
    sendCANMessage(0x1FF, frame, 8);

#else
    // --- new control scheme ---
    // Square held: manual raise
    // Square released: hold position
    // Cross held: manual lower
    // Cross released: hold position
    
    bool squareNow = PS4.Square();
    bool crossNow = PS4.Cross();
    
    int16_t motorCurrent = 0;

    // Square button: manual raise (while held)
    if (squareNow)
    {
        motorCurrent = RAISE_CURRENT;
        inHoldMode = false;  // actively raising, not holding
    }
    // Cross button: manual lower (while held)
    else if (crossNow)
    {
        motorCurrent = LOWER_CURRENT;  // apply downward current
        inHoldMode = false;  // actively lowering, not holding
    }
    // Button released: enter hold mode at current position
    else if ((!squareNow && squareLastState) || (!crossNow && crossLastState))
    {
        // Either Square or Cross was just released - latch current position as hold target
        targetPosition = currentEncoder;
        inHoldMode = true;
    }

    // If we're in hold mode and not actively being commanded, run the PID
    if (inHoldMode && !squareNow && !crossNow)
    {
        int32_t error = targetPosition - currentEncoder;

        // integrate with anti‑windup
        holdIntegral += error;
        if (holdIntegral > HOLD_INTEGRAL_LIMIT) holdIntegral = HOLD_INTEGRAL_LIMIT;
        if (holdIntegral < -HOLD_INTEGRAL_LIMIT) holdIntegral = -HOLD_INTEGRAL_LIMIT;

        int32_t derivative = error - lastHoldError;
        lastHoldError = error;

        // compute PID output
        int32_t output = (int32_t)(HOLD_KP * error + HOLD_KI * holdIntegral + HOLD_KD * derivative);
        motorCurrent = (int16_t)output;

        // limit current even during hold
        if (motorCurrent > 1000)
            motorCurrent = 1000;
        if (motorCurrent < -1000)
            motorCurrent = -1000;

        // stop if we reach target and clear integral term
        if (abs(error) < HOLD_TOLERANCE)
        {
            motorCurrent = 0;
            holdIntegral = 0;
        }
    }
    else if (!inHoldMode)
    {
        // reset PID when not holding to avoid windup
        holdIntegral = 0;
        lastHoldError = 0;
    }

    squareLastState = squareNow;
    crossLastState = crossNow;

    // Build and send CAN frame
    byte frame[8] = {0};
    frame[4] = (motorCurrent >> 8) & 0xFF;
    frame[5] = motorCurrent & 0xFF;
    sendCANMessage(0x1FF, frame, 8);
#endif
}
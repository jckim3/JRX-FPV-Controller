#include "rc_channels.h"
#include "gamepad.h"
#include "rc_model.h"

uint16_t rcChannels[RC_CHANNEL_COUNT];

static void RC_MapAirplane(void);
static void RC_MapCar(void);
static void RC_MapHelicopter(void);
static void RC_MapCustom(void);

static uint8_t flightMode = 0;
static uint8_t aux1State = 0;

/* Initialization */

void RC_Init(void)
{
    RC_SetFailsafe();
}

/* Failsafe */

void RC_SetFailsafe(void)
{
	flightMode = 0;
	aux1State = 0;
    for (uint8_t i = 0; i < RC_CHANNEL_COUNT; i++)
    {
        rcChannels[i] = RC_MIN;
    }

    rcChannels[CH_ROLL]     = RC_MID;
    rcChannels[CH_PITCH]    = RC_MID;
    rcChannels[CH_YAW]      = RC_MID;
    rcChannels[CH_THROTTLE] = RC_MIN;
    rcChannels[CH_ARM]      = RC_MIN;
}

/* Joystick axis mapping */

uint16_t RC_MapAxis(uint8_t value,
                    uint8_t center,
                    uint8_t reverse)
{
    int32_t delta = (int32_t)value - center;
    int32_t output;

    if (delta >= -RC_DEADZONE &&
        delta <= RC_DEADZONE)
    {
        return RC_MID;
    }

    if (delta < 0)
    {
        output = RC_MID +
            delta * (RC_MID - RC_MIN) / center;
    }
    else
    {
        output = RC_MID +
            delta * (RC_MAX - RC_MID) / (255 - center);
    }

    if (reverse)
        output = RC_MIN + RC_MAX - output;

    return (uint16_t)output;
}
/* Throttle mapping */

uint16_t RC_MapThrottle(uint8_t value)
{
    return RC_MIN +
        ((uint32_t)(255 - value) *
        (RC_MAX - RC_MIN)) / 255;
}

/* Update RC channels */

void RC_Update(void)
{
    if (!Gamepad_IsConnected())
    {
        RC_SetFailsafe();
        return;
    }

    switch (RC_Model_GetType())
    {
        case RC_MODEL_AIRPLANE:
            RC_MapAirplane();
            break;

        case RC_MODEL_CAR:
            RC_MapCar();
            break;

        case RC_MODEL_HELICOPTER:
            RC_MapHelicopter();
            break;

        case RC_MODEL_CUSTOM:
            RC_MapCustom();
            break;

        default:
            RC_SetFailsafe();
            break;
    }
}

static void RC_MapCustom(void)
{
    // Primary Channels
    rcChannels[CH_ROLL] =
        RC_MapAxis(gamepad.RX, 128, 0);

    rcChannels[CH_PITCH] =
        RC_MapAxis(gamepad.RY, 128, 1);

    rcChannels[CH_YAW] =
        RC_MapAxis(gamepad.LX, 121, 0);

    // Motor output disabled
    rcChannels[CH_THROTTLE] = RC_MIN;
    rcChannels[CH_ARM] = RC_MIN;


    // Triangle: Flight Mode
    if (Gamepad_JustPressed(PS4_TRIANGLE))
    {
        flightMode = (flightMode + 1) % 3;
    }

    switch (flightMode)
    {
        case 0:
            rcChannels[CH_FLIGHT_MODE] = RC_MIN;
            break;

        case 1:
            rcChannels[CH_FLIGHT_MODE] = RC_MID;
            break;

        case 2:
            rcChannels[CH_FLIGHT_MODE] = RC_MAX;
            break;
    }


    // Circle: Beeper
    rcChannels[CH_BEEPER] =
        Gamepad_IsPressed(PS4_CIRCLE)
        ? RC_MAX : RC_MIN;


    // Square: Reserved
    rcChannels[CH_TURTLE] = RC_MIN;


    // Cross: AUX1 Toggle
    if (Gamepad_JustPressed(PS4_CROSS))
    {
        aux1State = !aux1State;
    }

    rcChannels[CH_AUX1] =
        aux1State ? RC_MAX : RC_MIN;


    // L2: Analog AUX2
    rcChannels[CH_AUX2] = RC_MIN +
        ((uint32_t)gamepad.L2 *
        (RC_MAX - RC_MIN)) / 255;


    // R2: Analog AUX3
    rcChannels[CH_AUX3] = RC_MIN +
        ((uint32_t)gamepad.R2 *
        (RC_MAX - RC_MIN)) / 255;


    // L3: Momentary AUX4
    rcChannels[CH_AUX4] =
        Gamepad_IsPressed(PS4_L3)
        ? RC_MAX : RC_MIN;


    // R3: Momentary AUX5
    rcChannels[CH_AUX5] =
        Gamepad_IsPressed(PS4_R3)
        ? RC_MAX : RC_MIN;
}

static void RC_MapAirplane(void)
{
    RC_SetFailsafe();
}


static void RC_MapCar(void)
{
    RC_SetFailsafe();
}


static void RC_MapHelicopter(void)
{
    RC_SetFailsafe();
}

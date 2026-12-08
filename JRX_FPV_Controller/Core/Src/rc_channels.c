#include "rc_channels.h"
#include "gamepad.h"

uint16_t rcChannels[RC_CHANNEL_COUNT];

/* Initialization */

void RC_Init(void)
{
    RC_SetFailsafe();
}

/* Failsafe */

void RC_SetFailsafe(void)
{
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

    // Mode 2 / AETR
    rcChannels[CH_ROLL] =
        RC_MapAxis(gamepad.RX, 128, 0);

    rcChannels[CH_PITCH] =
        RC_MapAxis(gamepad.RY, 128, 1);

    rcChannels[CH_YAW] =
        RC_MapAxis(gamepad.LX, 121, 0);

    // Keep throttle at minimum for now
    rcChannels[CH_THROTTLE] = RC_MIN;

    // Always disarmed during development
    rcChannels[CH_ARM] = RC_MIN;
}

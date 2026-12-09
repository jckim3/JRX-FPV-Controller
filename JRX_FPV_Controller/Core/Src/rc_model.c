#include "rc_model.h"
#include "rc_safety.h"
#include "rc_channels.h"
#include "gamepad.h"

RC_ModelType_t rcModelType = RC_MODEL_CUSTOM;


void RC_Model_Init(void)
{
    rcModelType = RC_MODEL_CUSTOM;
}


uint8_t RC_Model_SetType(RC_ModelType_t type)
{
    if ((uint32_t)type >= RC_MODEL_COUNT)
        return 0;

    // Model change is allowed only when disarmed
    if (rcSafetyState != RC_DISARMED)
        return 0;

    RC_SetFailsafe();
    RC_Safety_Init();

    rcModelType = type;

    return 1;
}


RC_ModelType_t RC_Model_GetType(void)
{
    return rcModelType;
}


const char* RC_Model_GetName(void)
{
    switch (rcModelType)
    {
        case RC_MODEL_AIRPLANE:
            return "AIRPLANE";

        case RC_MODEL_CAR:
            return "CAR";

        case RC_MODEL_HELICOPTER:
            return "HELICOPTER";

        case RC_MODEL_CUSTOM:
            return "CUSTOM";

        default:
            return "UNKNOWN";
    }
}

void RC_Model_Update(void)
{
    static uint8_t previousDPad = 8;

    if (!Gamepad_IsConnected())
    {
        previousDPad = 8;
        return;
    }

    uint8_t dpad = Gamepad_GetDPad();

    if (dpad == previousDPad)
        return;

    previousDPad = dpad;

    switch (dpad)
    {
        case 0:
            RC_Model_SetType(RC_MODEL_AIRPLANE);
            break;

        case 2:
            RC_Model_SetType(RC_MODEL_CAR);
            break;

        case 4:
            RC_Model_SetType(RC_MODEL_HELICOPTER);
            break;

        case 6:
            RC_Model_SetType(RC_MODEL_CUSTOM);
            break;
    }
}

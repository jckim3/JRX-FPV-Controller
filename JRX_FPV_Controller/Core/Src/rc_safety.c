#include "rc_safety.h"
#include "gamepad.h"
#include "main.h"

RC_SafetyState_t rcSafetyState = RC_DISARMED;

static uint32_t cscStartTick = 0;
static uint8_t cscReady = 0;

static uint32_t disarmStartTick = 0;
static uint8_t disarmPending = 0;


void RC_Safety_Init(void)
{
    rcSafetyState = RC_DISARMED;
    cscStartTick = 0;
    cscReady = 0;

    disarmStartTick = 0;
    disarmPending = 0;
}


uint8_t RC_IsCSCDetected(void)
{
    if (!Gamepad_IsConnected())
        return 0;

    return (gamepad.LX >= CSC_HIGH &&
            gamepad.LY >= CSC_HIGH &&
            gamepad.RX <= CSC_LOW  &&
            gamepad.RY >= CSC_HIGH);
}


void RC_Safety_Update(void)
{
    if (!Gamepad_IsConnected())
    {
        RC_Safety_Init();
        return;
    }

    uint8_t csc = RC_IsCSCDetected();

    // Require CSC release after startup/reconnection
    if (!cscReady)
    {
        if (!csc)
            cscReady = 1;

        return;
    }

    switch (rcSafetyState)
    {
        case RC_DISARMED:

            if (csc)
            {
                cscStartTick = HAL_GetTick();
                rcSafetyState = RC_ARM_PENDING;
            }
            break;


        case RC_ARM_PENDING:

            if (!csc)
            {
                rcSafetyState = RC_DISARMED;
            }
            else if ((HAL_GetTick() - cscStartTick)
                     >= CSC_HOLD_MS)
            {
                rcSafetyState = RC_ARM_REQUESTED;
            }
            break;


        case RC_ARM_REQUESTED:

            if (Gamepad_IsPressed(PS4_L1) &&
                Gamepad_IsPressed(PS4_R1))
            {
                if (!disarmPending)
                {
                    disarmPending = 1;
                    disarmStartTick = HAL_GetTick();
                }

                if ((HAL_GetTick() - disarmStartTick)
                    >= DISARM_HOLD_MS)
                {
                    RC_Safety_Init();
                }
            }
            else
            {
                disarmPending = 0;
            }

            break;


        default:

            RC_Safety_Init();
            break;
    }
}

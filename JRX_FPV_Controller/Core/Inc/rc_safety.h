#ifndef INC_RC_SAFETY_H_
#define INC_RC_SAFETY_H_

#include <stdint.h>

#define CSC_HIGH       200U
#define CSC_LOW         60U
#define CSC_HOLD_MS   2000U
#define DISARM_HOLD_MS  2000U

typedef enum
{
    RC_DISARMED = 0,
    RC_ARM_PENDING,
    RC_ARM_REQUESTED

} RC_SafetyState_t;

extern RC_SafetyState_t rcSafetyState;

void RC_Safety_Init(void);
void RC_Safety_Update(void);

uint8_t RC_IsCSCDetected(void);

#endif

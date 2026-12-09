#ifndef INC_RC_MODEL_H_
#define INC_RC_MODEL_H_

#include <stdint.h>

typedef enum
{
    RC_MODEL_AIRPLANE = 0,
    RC_MODEL_CAR,
    RC_MODEL_HELICOPTER,
    RC_MODEL_CUSTOM,

    RC_MODEL_COUNT

} RC_ModelType_t;

extern RC_ModelType_t rcModelType;

void RC_Model_Init(void);

uint8_t RC_Model_SetType(RC_ModelType_t type);

RC_ModelType_t RC_Model_GetType(void);

const char* RC_Model_GetName(void);

void RC_Model_Update(void);

#endif

#ifndef INC_GAMEPAD_H_
#define INC_GAMEPAD_H_

#include <stdint.h>

typedef struct
{
    uint8_t LX;
    uint8_t LY;
    uint8_t RX;
    uint8_t RY;

    uint8_t L2;
    uint8_t R2;

    uint8_t Buttons1;
    uint8_t Buttons2;
    uint8_t Buttons3;

    uint32_t LastReportTick;
    uint32_t ReportCount;

} Gamepad_t;

extern Gamepad_t gamepad;

void Gamepad_Init(void);
uint8_t Gamepad_IsConnected(void);

#endif

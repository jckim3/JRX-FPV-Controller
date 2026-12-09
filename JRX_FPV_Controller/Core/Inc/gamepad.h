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

// PS4 Button Masks
#define PS4_SQUARE    0x000010UL
#define PS4_CROSS     0x000020UL
#define PS4_CIRCLE    0x000040UL
#define PS4_TRIANGLE  0x000080UL

#define PS4_L1        0x000100UL
#define PS4_R1        0x000200UL
#define PS4_L2        0x000400UL
#define PS4_R2        0x000800UL

#define PS4_SHARE     0x001000UL
#define PS4_OPTIONS   0x002000UL
#define PS4_L3        0x004000UL
#define PS4_R3        0x008000UL

#define PS4_PS        0x010000UL
#define PS4_TOUCHPAD  0x020000UL

uint32_t Gamepad_GetButtons(void);
uint8_t Gamepad_IsPressed(uint32_t button);
uint8_t Gamepad_GetDPad(void);

extern Gamepad_t gamepad;

void Gamepad_Init(void);
uint8_t Gamepad_IsConnected(void);


void Gamepad_Update(void);

uint8_t Gamepad_JustPressed(uint32_t button);
uint8_t Gamepad_JustReleased(uint32_t button);

#endif

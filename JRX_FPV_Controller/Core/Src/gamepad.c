#include "gamepad.h"
#include "usbh_hid.h"
#include "main.h"
#include <string.h>

Gamepad_t gamepad;

void Gamepad_Init(void)
{
    memset(&gamepad, 0, sizeof(gamepad));

    gamepad.LX = 128;
    gamepad.LY = 128;
    gamepad.RX = 128;
    gamepad.RY = 128;

    gamepad.Buttons1 = 0x08;
}

uint8_t Gamepad_IsConnected(void)
{
    if (gamepad.ReportCount == 0)
        return 0;

    if (HAL_GetTick() - gamepad.LastReportTick >= 500)
        return 0;

    return 1;
}

void USBH_HID_EventCallback(USBH_HandleTypeDef *phost)
{
    if (phost == NULL || phost->pActiveClass == NULL)
        return;

    HID_HandleTypeDef *hid =
        (HID_HandleTypeDef *)phost->pActiveClass->pData;

    if (hid == NULL || hid->pData == NULL)
        return;

    uint32_t length =
        USBH_LL_GetLastXferSize(phost, hid->InPipe);

    if (length < 10)
        return;

    uint8_t *data = hid->pData;

    if (data[0] != 0x01)
        return;

    // Analog Sticks
    gamepad.LX = data[1];
    gamepad.LY = data[2];
    gamepad.RX = data[3];
    gamepad.RY = data[4];

    // Buttons
    gamepad.Buttons1 = data[5];
    gamepad.Buttons2 = data[6];
    gamepad.Buttons3 = data[7] & 0x03;

    // Analog Triggers
    gamepad.L2 = data[8];
    gamepad.R2 = data[9];

    // Communication Status
    gamepad.LastReportTick = HAL_GetTick();
    gamepad.ReportCount++;
}

uint32_t Gamepad_GetButtons(void)
{
    return ((uint32_t)(gamepad.Buttons1 & 0xF0)) |
           ((uint32_t)gamepad.Buttons2 << 8) |
           ((uint32_t)gamepad.Buttons3 << 16);
}

uint8_t Gamepad_IsPressed(uint32_t button)
{
    if (!Gamepad_IsConnected())
        return 0;

    return (Gamepad_GetButtons() & button) != 0;
}

uint8_t Gamepad_GetDPad(void)
{
    return gamepad.Buttons1 & 0x0F;
}

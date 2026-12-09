#include "nextion.h"
#include <stdio.h>
#include <string.h>

/* Private variables */

static UART_HandleTypeDef *nextionUart = NULL;

static uint8_t rxByte;
static uint8_t rxBuffer[7];
static uint8_t rxIndex = 0;

static volatile NextionTouchEvent_t touchEvent;
static volatile uint8_t touchPending = 0;

static volatile uint8_t currentPage = 0xFF;

/* Initialization */

void Nextion_Init(UART_HandleTypeDef *huart)
{
    nextionUart = huart;

    rxIndex = 0;
    touchPending = 0;

    HAL_UART_Receive_IT(nextionUart, &rxByte, 1);
}

/* Send command */

void Nextion_SendCommand(const char *cmd)
{
    if (nextionUart == NULL || cmd == NULL)
        return;

    uint8_t endBytes[3] = {0xFF, 0xFF, 0xFF};

    HAL_UART_Transmit(
        nextionUart,
        (uint8_t *)cmd,
        strlen(cmd),
        100);

    HAL_UART_Transmit(
        nextionUart,
        endBytes,
        3,
        100);
}

/* Set number */

void Nextion_SetNumber(const char *obj, int32_t value)
{
    char cmd[64];

    snprintf(cmd, sizeof(cmd),
             "%s.val=%ld", obj, (long)value);

    Nextion_SendCommand(cmd);
}

/* Set text */

void Nextion_SetText(const char *obj, const char *text)
{
    char cmd[128];

    snprintf(cmd, sizeof(cmd),
             "%s.txt=\"%s\"", obj, text);

    Nextion_SendCommand(cmd);
}

/* Set text color */

void Nextion_SetColor(const char *obj, uint16_t color)
{
    char cmd[64];

    snprintf(cmd, sizeof(cmd),
             "%s.pco=%u", obj, (unsigned)color);

    Nextion_SendCommand(cmd);
}

/* Get touch event */

uint8_t Nextion_GetTouchEvent(NextionTouchEvent_t *event)
{
    if (event == NULL)
        return 0;

    uint32_t primask = __get_PRIMASK();

    __disable_irq();

    uint8_t pending = touchPending;

    if (pending)
    {
        event->PageID = touchEvent.PageID;
        event->ComponentID = touchEvent.ComponentID;
        event->Event = touchEvent.Event;

        touchPending = 0;
    }

    __set_PRIMASK(primask);

    return pending;
}

/* UART receive callback */

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart != nextionUart)
        return;

    if (rxIndex == 0)
    {
        if (rxByte == 0x65 || rxByte == 0x66)
        {
            rxBuffer[rxIndex++] = rxByte;
        }
    }
    else
    {
        rxBuffer[rxIndex++] = rxByte;

        uint8_t packetLength =
            (rxBuffer[0] == 0x65) ? 7 : 5;

        if (rxIndex >= packetLength)
        {
            if (rxBuffer[packetLength - 3] == 0xFF &&
                rxBuffer[packetLength - 2] == 0xFF &&
                rxBuffer[packetLength - 1] == 0xFF)
            {
                if (rxBuffer[0] == 0x65)
                {
                    touchEvent.PageID = rxBuffer[1];
                    touchEvent.ComponentID = rxBuffer[2];
                    touchEvent.Event = rxBuffer[3];

                    touchPending = 1;
                }
                else if (rxBuffer[0] == 0x66)
                {
                    currentPage = rxBuffer[1];
                }
            }

            rxIndex = 0;
        }
    }

    HAL_UART_Receive_IT(huart, &rxByte, 1);
}

uint8_t Nextion_GetCurrentPage(void)
{
    return currentPage;
}

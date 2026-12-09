#ifndef INC_NEXTION_H_
#define INC_NEXTION_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

typedef struct
{
    uint8_t PageID;
    uint8_t ComponentID;
    uint8_t Event;

} NextionTouchEvent_t;

void Nextion_Init(UART_HandleTypeDef *huart);

void Nextion_SendCommand(const char *cmd);

void Nextion_SetNumber(const char *obj, int32_t value);

void Nextion_SetText(const char *obj, const char *text);

void Nextion_SetColor(const char *obj, uint16_t color);

uint8_t Nextion_GetTouchEvent(NextionTouchEvent_t *event);

uint8_t Nextion_GetCurrentPage(void);

#endif

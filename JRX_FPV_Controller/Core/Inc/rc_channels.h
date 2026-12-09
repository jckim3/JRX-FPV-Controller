#ifndef INC_RC_CHANNELS_H_
#define INC_RC_CHANNELS_H_

#include <stdint.h>

#define RC_CHANNEL_COUNT    16

#define RC_MIN              172
#define RC_MID              992
#define RC_MAX              1811

#define RC_DEADZONE         5

// AETR Channel Mapping
#define CH_ROLL             0
#define CH_PITCH            1
#define CH_THROTTLE         2
#define CH_YAW              3
#define CH_ARM              4
#define CH_FLIGHT_MODE  5
#define CH_BEEPER       6
#define CH_TURTLE       7
#define CH_AUX1         8
#define CH_AUX2         9
#define CH_AUX3        10
#define CH_AUX4        11
#define CH_AUX5        12

extern uint16_t rcChannels[RC_CHANNEL_COUNT];

void RC_Init(void);
void RC_Update(void);
void RC_SetFailsafe(void);

uint16_t RC_MapAxis(uint8_t value,uint8_t center,uint8_t reverse);
uint16_t RC_MapThrottle(uint8_t value);

#endif

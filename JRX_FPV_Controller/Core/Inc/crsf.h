#ifndef INC_CRSF_H_
#define INC_CRSF_H_

#include <stdint.h>

#define CRSF_CHANNEL_COUNT    16U
#define CRSF_PAYLOAD_SIZE     22U
#define CRSF_PACKET_SIZE      26U

#define CRSF_ADDRESS_TX       0xEEU
#define CRSF_TYPE_RC_CHANNELS 0x16U
#define CRSF_CRC_POLY         0xD5U

void CRSF_Init(void);
uint8_t CRSF_CalculateCRC(const uint8_t *data, uint16_t length);
void CRSF_PackChannels(const uint16_t *channels,uint8_t *payload);
void CRSF_BuildPacket(const uint16_t *channels, uint8_t *packet);

#endif

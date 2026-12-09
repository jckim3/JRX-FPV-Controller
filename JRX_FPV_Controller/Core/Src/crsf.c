#include "crsf.h"

void CRSF_Init(void)
{
    // Reserved for initialization
}

uint8_t CRSF_CalculateCRC(const uint8_t *data,
                          uint16_t length)
{
    uint8_t crc = 0;

    for (uint16_t i = 0; i < length; i++)
    {
        crc ^= data[i];

        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (crc & 0x80)
            {
                crc = (crc << 1) ^ CRSF_CRC_POLY;
            }
            else
            {
                crc <<= 1;
            }
        }
    }

    return crc;
}

void CRSF_PackChannels(const uint16_t *channels,
                       uint8_t *payload)
{
    uint32_t bitBuffer = 0;
    uint8_t bitCount = 0;
    uint8_t byteIndex = 0;

    for (uint8_t i = 0; i < CRSF_CHANNEL_COUNT; i++)
    {
        // Extract 11 bits
        uint32_t value = channels[i] & 0x07FFU;

        // Append channel bits
        bitBuffer |= value << bitCount;
        bitCount += 11;

        // Extract complete bytes
        while (bitCount >= 8)
        {
            payload[byteIndex++] =
                (uint8_t)(bitBuffer & 0xFFU);

            bitBuffer >>= 8;
            bitCount -= 8;
        }
    }
}

void CRSF_BuildPacket(const uint16_t *channels,
                      uint8_t *packet)
{
    packet[0] = CRSF_ADDRESS_TX;
    packet[1] = CRSF_PAYLOAD_SIZE + 2;
    packet[2] = CRSF_TYPE_RC_CHANNELS;

    // Pack 16 channels into 22 bytes
    CRSF_PackChannels(channels, &packet[3]);

    // CRC: Type + Payload
    packet[25] = CRSF_CalculateCRC(
        &packet[2],
        CRSF_PAYLOAD_SIZE + 1);
}

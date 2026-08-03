#include "checksum.h"

/* A tiny CRC-8 checksum, the kind of thing that shows up all over
 * firmware (validating a packet, a flash sector, an I2C read).
 * Nothing here is special - it's just real C code to compile and test. */
uint8_t crc8(const uint8_t *data, size_t len)
{
    uint8_t crc = 0x00;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 0x80) {
                crc = (uint8_t)((crc << 1) ^ 0x07);
            } else {
                crc = (uint8_t)(crc << 1);
            }
        }
    }
    return crc;
}

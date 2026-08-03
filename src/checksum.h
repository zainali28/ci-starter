#ifndef CHECKSUM_H
#define CHECKSUM_H

#include <stdint.h>
#include <stddef.h>

uint8_t crc8(const uint8_t *data, size_t len);

#endif /* CHECKSUM_H */

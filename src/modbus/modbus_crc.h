#ifndef MODBUS_CRC_H
#define MODBUS_CRC_H

#include <stdint.h>
#include <stddef.h>

uint16_t modbus_crc_calculate(const uint8_t *data, size_t len);

#endif // MODBUS_CRC_H

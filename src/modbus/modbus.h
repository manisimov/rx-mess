#ifndef MODBUS_H
#define MODBUS_H

#include <stdint.h>
#include <stddef.h>

// Returns size of output buffer. Zero if there is nothing to transmit
size_t modbus_process_adu(uint8_t *buffer, size_t size);

#endif // MODBUS_H

#include "modbus.h"

size_t modbus_process_adu(uint8_t *buffer, size_t size) {
    buffer[0] = 0xdd;
    buffer[1] = 0xaa;
    return 2;
}

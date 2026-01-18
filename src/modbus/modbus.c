#include "modbus.h"
#include "adc.h"

size_t modbus_process_adu(uint8_t *buffer, size_t size) {

    uint16_t val = adc_get_value();
    buffer[0] = val & 0xFF;
    buffer[1] = (val >> 8) & 0xFF;
    return 2;
}

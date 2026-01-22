#include "modbus.h"
#include "modbus_crc.h"
#include "adc.h"
#include "leds.h"

#include <string.h>

static uint8_t tmp_buffer[256];

static size_t process_pdu(uint8_t *buffer, size_t size);
static uint16_t bytes_to_uint16(const uint8_t *bytes);
static void uint16_to_bytes(uint8_t *dst, uint16_t val);
static size_t read_input_registers(uint8_t *dst, uint16_t starting, uint16_t number);
static uint16_t get_input_register(uint16_t reg);

size_t modbus_process_adu(uint8_t *buffer, size_t size) {
    // [1] - check CRC
    uint16_t crc_calculated = modbus_crc_calculate(buffer, size - 2);
    uint16_t crc_from_msg = buffer[size - 2] | (buffer[size - 1] << 8);
    size_t pdu_size = 0;
    size_t adu_size = 0;

    if (crc_calculated == crc_from_msg) {
        leds_toggle(LEDS_LED11);
        pdu_size = process_pdu(buffer + 1, size - 3); // without address and crc
        crc_calculated = modbus_crc_calculate(buffer, pdu_size + 1);
        adu_size = pdu_size + 3;
        buffer[adu_size - 2] = crc_calculated & 0xFF;
        buffer[adu_size - 1] = (crc_calculated >> 8) & 0xFF;
    }

    /* uint16_t val = adc_get_value(); */
    /* buffer[0] = val & 0xFF; */
    /* buffer[1] = (val >> 8) & 0xFF; */

    return adu_size;
}

static size_t process_pdu(uint8_t *buffer, size_t size) {
    uint8_t function_code = buffer[0];
    size_t res_bytes = 0;
    uint16_t number_of_registers;
    uint16_t register_number;

    switch (function_code) {
        case 4:
            register_number = bytes_to_uint16(buffer + 1);
            number_of_registers = bytes_to_uint16(buffer + 3);
            size_t bytes_to_write = read_input_registers(tmp_buffer, register_number, number_of_registers);
            buffer[1] = bytes_to_write;
            memcpy(buffer + 2, tmp_buffer, bytes_to_write);
            res_bytes = bytes_to_write + 2; // data + function_code + bytes_count
            break;
        default:
            break;
    }

    return res_bytes;
}

static size_t read_input_registers(uint8_t *dst, uint16_t starting, uint16_t number) {
    uint16_t i = 0;

    for (uint16_t reg = starting; i < number; reg++) {
        uint16_t val = get_input_register(reg);
        uint16_to_bytes(dst + i * 2, val);
        i++;
    }

    return i * 2;
}

static uint16_t bytes_to_uint16(const uint8_t *bytes) {
    return ((uint16_t)bytes[0] << 8) | (uint16_t)bytes[1];
}

static void uint16_to_bytes(uint8_t *dst, uint16_t val) {
    *dst = val >> 8;
    *(dst + 1) = val & 0xFF;
}

// Read register values here
static uint16_t get_input_register(uint16_t reg) {
    if (reg == 0) {
        return 6;
    } else if (reg == 1) {
        return 5;
    }

    return reg + 2;
}

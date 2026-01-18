#include "adc.h"

#include "iodefine.h"
#include "interrupt_handlers.h"
#include "cpu.h"

#include <stdint.h>

#define FILTER_SIZE (5)

static volatile uint32_t dummy = 0;
static volatile uint16_t val = 0;
static uint16_t adc_value;

static uint16_t filter_values[FILTER_SIZE];

void adc_init(void) {
    SYSTEM.MSTPCRA.BIT.MSTPA17 = 0;
    // wait 10 ms
    for (int i = 0; i < 100000; i++) {
        dummy++;
    }
    S12AD.ADANS.WORD |= 1 << 4; // AN4
}

void adc_task(void) {
    uint16_t new_value;
    S12AD.ADCSR.BIT.ADST = 1;
    while (S12AD.ADCSR.BIT.ADST) {
        dummy++;
    }
    new_value = S12AD.ADDRE;
    for (int i = 1; i < FILTER_SIZE; i++) {
        filter_values[i - 1] = filter_values[i];
    }
    filter_values[FILTER_SIZE - 1] = new_value;

    uint32_t acc = 0;
    for (int i = 0; i < FILTER_SIZE; i++) {
        acc += filter_values[i];
    }

    // todo check acc / FILTER_SIZE is less than 0xffff
    adc_value = (acc / FILTER_SIZE) & 0xFFFFU;
}

uint16_t adc_get_value(void) {
    return adc_value;
}

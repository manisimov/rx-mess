#ifndef ADC_H
#define ADC_H

#include <stdint.h>

void adc_init(void);
void adc_task(void);
uint16_t adc_get_value(void);

#endif // ADC_H

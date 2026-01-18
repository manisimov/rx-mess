#ifndef CLOCKTIME_H
#define CLOCKTIME_H

#include <stdint.h>

#define CLOCKTIME_10mS (1UL)
#define CLOCKTIME_1S (100UL * CLOCKTIME_10mS)
#define CLOCKTIME_1M (60 * CLOCKTIME_1S)
#define CLOCKTIME_1H (60 * CLOCKTIME_1M)

void clocktime_init(void);
uint64_t clocktime_now(void);
void clocktime_10ms_inc(void);
int clocktime_is_elapsed(uint64_t base_time, uint64_t delay);

#endif // CLOCKTIME_H

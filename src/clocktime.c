#include "clocktime.h"

#include <stdint.h>

static uint64_t time_value; // elapsed time in 10 ms

void clocktime_init(void) {
    time_value = 0;
}

uint64_t clocktime_now(void) {
    return time_value;
}

void clocktime_10ms_inc(void) {
    time_value++;
}

int clocktime_is_elapsed(uint64_t base_time, uint64_t delay) {
    int res = 0;

    if (base_time + delay <= time_value)
        res = 1;

    return res;
}

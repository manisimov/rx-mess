#include "iodefine.h"
#include "interrupt_handlers.h"
#include "cpu.h"
#include <stdint.h>

#define INTERRUPT_NUMBER (1)
#define INTERRUPT_TIME (10) //10 ms - change main_loop_timer_init to make another value
//#define WAIT_TIME ()

void toogle_led_pin_11(void);

static uint32_t interrupt_counter = 0;

static void expired_interrupt(void) {
    // todo counter > number of interrupts
    /* if (interrupt_counter != 0) { */
    /*     // todo goto fail */
    /* } */
    interrupt_counter++;
}

void INT_Excep_MTU0_TGIA0(void)
{
    expired_interrupt();
}

void main_loop_timer_init(void) {
    interrupt_counter = 0;
    /* MTU0 timer settings */
    /* For 10ms:
     * PCLK = 48 * 10^6,
     * Time between two PCLK ticks. tpclk = 1/(48*10^6) = 2.0833333333333335e-08
     * Number of ticks in 10ms. n = 480000.
     * Prescaler is 64, so timer value is 480000/64 = 7500 = 0x1d4c
     */
    SYSTEM.MSTPCRA.BIT.MSTPA9 = 0;  // Enable clocks
    MTU0.TCR.BIT.TPSC = 3;          // PCLK prescaler /64
    MTU0.TGRA = 0x1d4c;             // Max value of counter.
    MTU0.TCR.BIT.CCLR = 1;          // Clear source is TGRA.
    MTU0.TIER.BIT.TGIEA = 1;        // Enable TGRA interrupt.
    IPR(MTU0, TGIA0) = 1;
    IEN(MTU0, TGIA0) = 1;

}

void main_loop_timer_start(void) {
    MTUA.TSTR.BIT.CST0 = 1;         // Start the timer.
}

void main_loop_timer_wait(void) {
    volatile static int dummy = 0;
    // todo check if already expired
    while (interrupt_counter < INTERRUPT_NUMBER) {
        // wait for a while until interrupt sets interrupt_counter
        for (int i = 0; i < 10; i++)
            dummy++;
    }

    // restart counter - todo critical section
    interrupt_counter = 0;
}

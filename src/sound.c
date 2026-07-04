#include "sound.h"
#include "iodefine.h"
#include "interrupt_handlers.h"
#include "clocktime.h"
#include "sound_sample.h"

#include "leds.h"

static uint64_t timer;

void INT_Excep_MTU1_TGIA1(void) {
    static int counter = 0;

    /* if (counter > 8000) { */
    /*     leds_toggle(LEDS_LED7); */
    /*     counter = 0; */
    /* } */
    uint8_t sample = sound_file[counter];

#if 0 // disable sound for now
    MTU8.TGRA = sample;
    MTU8.TGRB = sample;
#endif

    counter++;
    if (counter >= sizeof(sound_file)) {
        counter = 0;
    }
}

void sound_init(void) {
    // ****************************
    // ******* PWM timers *********
    // ****************************
    // Enable clocks
    MSTP(MTU8) = 0;
    // Enable clocks
    MSTP(MTU9) = 0;
    // Make MTU9 and MTU8 synchronous
    MTUB.TSYR.BIT.SYNC2 = 1;
    MTUB.TSYR.BIT.SYNC3 = 1;

    // Clear source. MTU9 is cleared by its own TGRA.
    MTU9.TCR.BIT.CCLR = 1;
    //
    MTU9.TGRA = 255;
    // MTU8 operates in PWM mode 2
    MTU8.TMDR.BIT.MD = 3;
    // MTU8 is cleared by MTU9
    MTU8.TCR.BIT.CCLR = 3;

    MTU8.TGRA = 0;
    MTU8.TGRB = 0;

    // Output pins negated
    MTU8.TIOR.BIT.IOB = 5;
    MTU8.TIOR.BIT.IOA = 5;

    // ****************************
    // ******* Sample rate timer***
    // ****************************
    // Enable clocks
    MSTP(MTU1) = 0;
    MTU1.TCR.BIT.TPSC = 3;          // PCLK prescaler /64
    MTU1.TGRA = 93;                 // Max value of counter.
    MTU1.TCR.BIT.CCLR = 1;          // Clear source is TGRA.
    MTU1.TIER.BIT.TGIEA = 1;        // Enable TGRA interrupt.
    IPR(MTU1, TGIA1) = 1;
    IEN(MTU1, TGIA1) = 1;
}

void sound_start(void) {
    // Start MTU9
    MTUB.TSTR.BIT.CST3 = 1;
    // Start MTU8
    MTUB.TSTR.BIT.CST2 = 1;
    // Stat MTU1 sample rate timer
    MTUA.TSTR.BIT.CST1 = 1;

    timer = clocktime_now();
}

void sound_task(void) {
    static int phase = 0;

    if (clocktime_is_elapsed(timer, 2* CLOCKTIME_10mS)) {
        //leds_toggle(LEDS_LED10);
        if (phase == 0) {
            //MTU8.TGRA = 250;
            //MTU8.TGRB = 250;
            phase = 1;
        } else {
            //MTU8.TGRA = 10;
            //MTU8.TGRB = 10;
            phase = 0;
        }
        timer = clocktime_now();
    }


}

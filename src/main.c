#include "iodefine.h"
#include "interrupt_handlers.h"
#include "cpu.h"

#include "main_loop_timer.h"
#include "buttons.h"
#include "leds.h"
#include "clocktime.h"
#include "adc.h"
#include "uart.h"
#include "sound.h"
#include "display.h"
#include "usbd.h"


void uc_init(void)
{
    /* Clocking = 12MHz                                   */
    /* I Clock  = 96MHz, B Clock = 24MHz,                 */
    /* P Clock  = 48MHz                                   */
    SYSTEM.SCKCR.LONG = 0x00020100;
    /* Test pin as output */
    PORTE.DDR.BIT.B6 = 1;
}

void set_test_pin(void)
{
    PORTE.DR.BIT.B6 = 1;
}

void clear_test_pin(void)
{
    PORTE.DR.BIT.B6 = 0;
}

void toogle_test_pin(void)
{
    int value;

    value = PORTE.DR.BIT.B6;
    if(value == 0)
    {
        PORTE.DR.BIT.B6 = 1;
    }
    else
    {
        PORTE.DR.BIT.B6 = 0;
    }
}

void main(void)
{
    uint64_t timer;

    uc_init();
    main_loop_timer_init();
    clocktime_init();

    buttons_init();
    leds_init();
    adc_init();
    uart_init();
    sound_init();
    display_init();


    timer = clocktime_now();
    int current_led = LEDS_LED4;
    int clockwise = 0;
    uint16_t delay = 6;

    main_loop_timer_start();
    uart_start();
    sound_start();
    display_start();
    usbd_init();
    while (1) {
        // [1] system tasks
        buttons_task();
        adc_task();
        uart_task();
        sound_task();
        display_task();

        // [2] main App
        if (buttons_is_pressed(BUTTON_LEFT)) {
            clockwise = 0;
        }

        if (buttons_is_pressed(BUTTON_MIDDLE)) {
        }

        if (buttons_is_pressed(BUTTON_RIGHT)) {
            clockwise = 1;
        }

        if (clocktime_is_elapsed(timer, CLOCKTIME_1S)) {
            leds_toggle(LEDS_LED10);
            timer = clocktime_now();
        }
        /* delay = adc_get_value() / 40; */
        /* if (clocktime_is_elapsed(timer, delay)) { */

        /*     if (clockwise) */
        /*         current_led++; */
        /*     else */
        /*         current_led--; */
        /*     if (current_led == LEDS_SIZE) { */
        /*         current_led = LEDS_LED4; */
        /*     } else if (current_led < 0) { */
        /*         current_led = LEDS_SIZE - 1; */
        /*     } */

        /*     timer = clocktime_now(); */
        /* } */

        /* for (int i = 0; i < LEDS_SIZE; i++) { */
        /*     if (i == current_led) { */
        /*         leds_on(i); */
        /*     } else { */
        /*         leds_off(i); */
        /*     } */
        /* } */

        // [3] timing tasks
        clocktime_10ms_inc();
        main_loop_timer_wait();
    }
}

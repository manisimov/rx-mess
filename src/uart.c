#include "uart.h"

#include "iodefine.h"
#include "interrupt_handlers.h"
#include "cpu.h"
#include "clocktime.h"
#include "adc.h"
#include "leds.h"
#include "modbus.h"

#include <stdint.h>
#include <string.h>
#include <stddef.h>

#define MODBUS_ADDRESS (1U);
#define ADU_MAX_SIZE (256U)

static uint64_t timer;
static uint64_t startup_timer;
static int is_startup;

static volatile int dummy;

typedef enum {
    STATUS_INIT = 0,
    STATUS_RECEIVING,
    STATUS_ADU_PROCESSING,
    STATUS_TRANSMITTING,
    STATUS_TRANSMISSION_END,
    STATUS_ERROR
} status_t;

struct modbus_t {
    uint8_t address;
    uint8_t buffer[256];
    size_t received_bytes;
    size_t expected_size;
    size_t bytes_to_transmit;
    size_t transmit_index;
    status_t status;
};
static struct modbus_t modbus;

static void enable_receiver(void) {
    modbus.received_bytes = 0;
    modbus.expected_size = ADU_MAX_SIZE;

    SCI2.SCR.BIT.RE = 1;
    SCI2.SCR.BIT.RIE = 1;
}

static void disable_receiver(void) {
    SCI2.SCR.BIT.RIE = 0;
    SCI2.SCR.BIT.RE = 0;
}

static void enable_transmitter(void) {
    SCI2.SCR.BIT.TIE = 1;
    SCI2.SCR.BIT.TE = 1;
}

static void disable_transmitter(void) {
    SCI2.SCR.BIT.TIE = 0;
    SCI2.SCR.BIT.TEIE = 0;
    SCI2.SCR.BIT.TE = 0;
}

// Interrupt on error
void INT_Excep_SCI2_ERI2(void) {

}

// Interrupt on successful receive
void INT_Excep_SCI2_RXI2(void) {

    // todo check status
    uint8_t r_byte;
    r_byte = SCI2.RDR;
    leds_toggle(LEDS_LED4);
    modbus.buffer[modbus.received_bytes] = r_byte;

    // Guess size of the message.
    if (modbus.received_bytes == 1) {
        // function code byte
        if (r_byte == 0x04) {
            modbus.expected_size = 8;
        }
    }

    modbus.received_bytes++;
    if (modbus.received_bytes >= modbus.expected_size) {
        disable_receiver();
        modbus.status = STATUS_ADU_PROCESSING;
    }
}

void  INT_Excep_SCI2_TXI2(void) {
    uint8_t t_byte;

    leds_toggle(LEDS_LED5);
    t_byte = modbus.buffer[modbus.transmit_index];
    SCI2.TDR = t_byte;
    modbus.transmit_index++;
    if (modbus.transmit_index >= modbus.bytes_to_transmit) {
        // this was the last one. Disable this interrupt and enable transmit end interrupt
        SCI2.SCR.BIT.TIE = 0;
        SCI2.SCR.BIT.TEIE = 1;
    }
}

// Transmission end interrupt
void  INT_Excep_SCI2_TEI2(void) {
    disable_transmitter();
    modbus.status = STATUS_RECEIVING;
    enable_receiver();
}

void uart_init(void) {
    SYSTEM.MSTPCRB.BIT.MSTPB29 = 0; // enable clocks

    SCI2.SCR.BYTE = 0; // 
    PORT5.ICR.BIT.B2 = 1; // enable P52 input buffer
    SCI2.SMR.BYTE = 0;

    IOPORT.PFFSCI.BIT.SCI2S = 1; // set P52 as Rx, P50 as Tx
    // for bit rate B : 19200
    // PCLK = 48 * 10^6
    SCI2.BRR = 77;
    // Wait for at least one bit interval
    for (int i = 0; i < 100000; i ++) {
        dummy++;
    }

    memset(&modbus, 0, sizeof(struct modbus_t));
    modbus.address = MODBUS_ADDRESS;
    modbus.status = STATUS_INIT;
}

void uart_start(void) {
    IPR(SCI2, RXI2) = 1;
    IEN(SCI2, RXI2) = 1;

    IPR(SCI2, TXI2) = 1;
    IEN(SCI2, TXI2) = 1;

    IPR(SCI2, TEI2) = 1;
    IEN(SCI2, TEI2) = 1;

    timer = clocktime_now();
    modbus.status = STATUS_RECEIVING;
    enable_receiver();
}

void uart_task(void) {
    uint8_t byte;
    size_t transmit_size;

    if (modbus.status == STATUS_ADU_PROCESSING) {
        transmit_size = modbus_process_adu(modbus.buffer, modbus.received_bytes);
        if (transmit_size > 0) {
            modbus.bytes_to_transmit = transmit_size;
            modbus.transmit_index    = 0;
            modbus.status = STATUS_TRANSMITTING;
            enable_transmitter();
        } else {
            modbus.status = STATUS_RECEIVING;
            enable_receiver();
        }
    }
}

#include "usbd.h"
#include "iodefine.h"

unsigned short test;

void __attribute__ ((interrupt)) INT_Excep_USB0_USBI0(void)  {
    test = USB0.INTSTS0.WORD;
    USB0.INTSTS0.BIT.VBINT = 0;
}

void usbd_init(void) {
    PORT2.DDR.BIT.B5 = 0;
    PORT2.ICR.BIT.B5 = 1;
    PORT2.DDR.BIT.B2 = 0;
    PORT2.ICR.BIT.B2 = 1;
    PORT1.DDR.BIT.B6 = 0;
    PORT1.ICR.BIT.B6 = 1;


    SYSTEM.MSTPCRB.BIT.MSTPB19 = 0; // enable clocks
    IOPORT.PFKUSB.BIT.USBE = 1;
    IOPORT.PFKUSB.BIT.USBMD = 0;
    
    IR(USB0, USBI0) = 0;  // clear interrupt request
    IPR(USB0, USBI0) = 6; // interrupt priority
    IEN(USB0, USBI0) = 1; // interrupt enable

    USB0.SYSCFG.BIT.USBE = 0;
    USB0.SYSCFG.BIT.SCKE = 1;
    // while !USB0.SYSCFG.BIT.SCKE ???
    USB0.SYSCFG.BIT.USBE = 1;
    USB0.D0FIFOSEL.WORD = 0u;
    USB0.D1FIFOSEL.WORD = 0u;

    USB0.SYSCFG.BIT.DPRPU = 1; // Enable pull-up on D+
    USB0.INTENB0.BIT.VBSE = 1;
    USB0.INTENB0.BIT.DVSE = 1;

}

void usbd_task(void) {
    
}

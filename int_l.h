//interrupt.h
//---------------------------------------------------------
// Header File
//---------------------------------------------------------
#include <LPC21xx.h>  // Provides LPC21xx register definitions and IRQ support.
//---------------------------------------------------------
// External Interrupt Function Prototypes
//---------------------------------------------------------
void InitEINT0(void);
// Initializes External Interrupt 0.
// Configures the pin function, interrupt mode, polarity and VIC.
void eint0_isr(void)__irq;
// Declaration of the EINT0 Interrupt Service Routine.
// __irq tells the Keil ARM compiler that this is an IRQ handler.



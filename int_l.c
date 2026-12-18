//interrupt.c
//---------------------------------------------------------
// Header Files
//---------------------------------------------------------
#include <LPC21xx.h>  // Contains LPC21xx register definitions.
#include "types.h"    // Contains user-defined data types.
//---------------------------------------------------------
// Macro Definitions
//---------------------------------------------------------
#define EINT0_PIN_FUNC  1   // Function selection value for EINT0.
#define EINT0_VIC_CHNO  14  // VIC channel number assigned to EINT0.
//---------------------------------------------------------
// External Variable Declaration
//---------------------------------------------------------
extern volatile u32 menu_flag;
// menu_flag is declared in another source file (main.c).
// volatile is used because this variable can be modified by an ISR.
//---------------------------------------------------------
// External Interrupt 0 ISR
//---------------------------------------------------------
void eint0_isr(void)__irq
{
    menu_flag = 1;
    // Set the flag when an external interrupt occurs.
    // The main program checks this flag to enter the menu.
    EXTINT = (1 << 0);
    // Clear the EINT0 interrupt flag.
    // Writing 1 to bit 0 clears the interrupt.
    VICVectAddr = 0;
    // Inform the VIC (Vectored Interrupt Controller)
    // that the interrupt service routine has completed.
}
//---------------------------------------------------------
// External Interrupt 0 Initialization
//---------------------------------------------------------
void InitEINT0(void)
{
    // Configure P0.1 as EINT0.
    PINSEL0 &= ~(3U << 2);
    // Clear bits 3:2 of PINSEL0.
    // These bits control the function of pin P0.1.
    PINSEL0 |= (3U << 2);
    // Set bits 3:2 to 11.
    // Selects EINT0 function on P0.1 for LPC214x.
    // Configure falling-edge triggered interrupt.
    EXTMODE |= (1 << 0);
    // Set bit 0 to 1.
    // Selects edge-sensitive mode for EINT0.
    EXTPOLAR &= ~(1 << 0);
    // Clear bit 0.
    // Selects falling-edge detection for EINT0.
    // Configure VIC (Vectored Interrupt Controller).
    VICIntEnable = (1 << EINT0_VIC_CHNO);
    // Enable VIC interrupt channel 14 (EINT0).
    VICVectCntl0 = (1 << 5) | EINT0_VIC_CHNO;
    // Enable vectored interrupt slot 0.
    // Assign EINT0 (channel 14) to this slot.
    VICVectAddr0 = (unsigned long)eint0_isr;
    // Store the address of the EINT0 ISR in vector slot 0.
}


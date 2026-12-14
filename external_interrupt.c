
// eint_interrupt.c

#include <LPC21xx.h>
#include "types.h"

// Define EINT0 interrupt channel number
#define EINT0_CH 14

// Declare EINT0 Interrupt Service Routine
void eint0_isr(void) __irq;

// External variable to access EditMode from another file
extern volatile u8 EditMode;

// Flag to indicate edit request
volatile u8 edit_request = 0;

// Function to initialize External Interrupt 0
void Init_EINT(void)
{
    // Configure P0.16 pin as EINT0
    PINSEL0 &= ~(3 << 2);
    PINSEL0 |= (3 << 2);

    // Clear any pending EINT0 interrupt
    EXTINT = (1 << 0);

    // Configure EINT0 as edge-sensitive interrupt
    EXTMODE |= (1 << 0);

    // Configure EINT0 for falling-edge detection
    EXTPOLAR &= ~(1 << 0);

    // Configure EINT0 as IRQ interrupt
    VICIntSelect &= ~(1 << EINT0_CH);

    // Register EINT0 ISR address in VIC vector address register
    VICVectAddr0 = (unsigned int)eint0_isr;

    // Enable slot 0 and assign EINT0 interrupt channel
    VICVectCntl0 = (1 << 5) | EINT0_CH;

    // Enable EINT0 interrupt in VIC
    VICIntEnable = (1 << EINT0_CH);
}

// EINT0 Interrupt Service Routine
void eint0_isr(void) __irq
{
    // Set edit request flag when external interrupt occurs
    edit_request = 1;

    // Clear the pending EINT0 interrupt flag
    EXTINT = 1 << 0;

    // Inform VIC that interrupt servicing is completed
    VICVectAddr = 0;
}

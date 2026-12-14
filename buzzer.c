
// buzzer.c

#include <LPC21xx.h>
#include "buzzer.h"
#include "delay.h"
#include "defines.h"

// Function to initialize the buzzer
void Buzzer_Init(void)
{
    // Configure buzzer pin as output
    IODIR0 |= (1 << BUZZER);

    // Initially turn OFF the buzzer
    IOCLR0 = (1 << BUZZER);
}

// Function to turn ON the buzzer
void Buzzer_On(void)
{
    // Set the buzzer pin HIGH
    IOSET0 = (1 << BUZZER);
}

// Function to turn OFF the buzzer
void Buzzer_Off(void)
{
    // Clear the buzzer pin LOW
    IOCLR0 = (1 << BUZZER);
}

// Function to generate a single beep
void Buzzer_Beep(void)
{
    // Turn ON the buzzer
    Buzzer_On();

    // Set buzzer ON duration based on hardware or simulation
    #ifdef HARDWARE
        delay_ms(500);  // 500 ms delay for hardware
    #else
        delay_ms(100);  // 100 ms delay for simulation
    #endif

    // Turn OFF the buzzer
    Buzzer_Off();

    // Set buzzer OFF duration based on hardware or simulation
    #ifdef HARDWARE
        delay_ms(500);  // 500 ms delay for hardware
    #else
        delay_ms(100);  // 100 ms delay for simulation
    #endif
}

// Function to generate three consecutive beeps
void Buzzer_Alert(void)
{
    // Generate first beep
    Buzzer_Beep();

    // Generate second beep
    Buzzer_Beep();

    // Generate third beep
    Buzzer_Beep();
}

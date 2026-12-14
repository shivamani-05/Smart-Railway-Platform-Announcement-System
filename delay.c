
// Function to generate delay in microseconds
void delay_us(unsigned int tdly)
{
    // Multiply delay by 12 to generate approximate microsecond delay
    tdly *= 12;

    // Execute loop until delay count reaches zero
    while(tdly--);
}

// Function to generate delay in milliseconds
void delay_ms(unsigned int tdly)
{
    // Multiply delay by 12000 to generate approximate millisecond delay
    tdly *= 12000;

    // Execute loop until delay count reaches zero
    while(tdly--);
}

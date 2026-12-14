
// kpm.c

#include <LPC21xx.h>
#include "types.h"
#include "keypad_defines.h"
#include "defines.h"
#include "keypad.h"
#include "lcd_defines.h"
#include "lcd.h"

// Lookup table containing keypad characters
u8 kpmLUT[4][4] =
{
    {'7','8','9','B'},
    {'4','5','6','/'},
    {'1','2','3','-'},
    {'C','0','E','+'}
};

// Function to initialize the keypad
void Init_KPM(void)
{
    // Configure keypad row pins as output
    WRITENIBBLE(IODIR1,ROW0,15);
}

// Function to check whether any column key is pressed
u32 colscan(void)
{
    // Check all four column pins
    if(READNIBBLE(IOPIN1,COL0) < 15)
        return 0;
    else
        return 1;
}

// Function to identify the pressed row
u32 rowcheck(void)
{
    u32 rno;

    // Scan each row one by one
    for(rno=0;rno<4;rno++)
    {
        // Make the selected row LOW
        WRITENIBBLE(IOPIN1,ROW0,(~(1<<rno)));

        // Check whether any key is pressed in the selected row
        if(colscan() == 0)
            break;
    }

    // Clear all row pins
    IOCLR1 = 15 << ROW0;

    // Return the detected row number
    return rno;
}

// Function to identify the pressed column
u32 colcheck(void)
{
    u32 cno;

    // Scan each column to identify the pressed key
    for(cno=0;cno<4;cno++)
    {
        // Check whether the selected column is LOW
        if(READBIT(IOPIN1,(cno+COL0)) == 0)
            break;
    }

    // Return the detected column number
    return cno;
}

// Function to scan the keypad and identify the pressed key
u32 keyscan(void)
{
    u32 row;
    u32 col;
    u32 key;

    // Wait until a key is pressed
    while(colscan());

    // Get the pressed key row number
    row = rowcheck();

    // Get the pressed key column number
    col = colcheck();

    // Get the corresponding character from lookup table
    key = kpmLUT[row][col];

    // Wait until the pressed key is released
    while(!colscan());

    // Return the pressed key character
    return key;
}

// Function to read a numeric value from the keypad
u32 readnum(void)
{
    u32 num = 0;
    u8 key;

    while(1)
    {
        // Read the pressed keypad key
        key = keyscan();

        // Check whether the pressed key is a digit
        if(key >= '0' && key <= '9')
        {
            // Append the digit to the number
            num = (num * 10) + (key - 48);
        }
        else
        {
            // Stop reading when a non-numeric key is pressed
            break;
        }
    }

    // Return the entered number
    return num;
}

// Function to read a number from keypad and display it on LCD
u32 ReadNumLCD(u8 p)
{
    u32 num = 0;
    u8 key;
    u8 digits = 0;
    u8 pos = p;

    // Move LCD cursor to the second line
    CmdLCD(GOTO_LINE2_POS0);

    while(1)
    {
        // Read the pressed keypad key
        key = keyscan();

        // Check whether the pressed key is a digit
        if(key >= '0' && key <= '9')
        {
            // Append the entered digit to the number
            num = (num * 10) + (key - '0');

            // Display the entered digit at the current LCD position
            LCD_CharXY(1,pos,key);

            // Move to the next LCD position
            pos++;
            digits++;
        }

        // Check whether BACKSPACE key is pressed
        else if(key == KEY_BACKSPACE)
        {
            if(digits > 0)
            {
                // Remove the last entered digit
                num = num / 10;

                digits--;

                // Move cursor to the previous position
                pos--;

                // Clear the previous digit on LCD
                LCD_CharXY(1,pos,' ');

                // Move LCD cursor to the previous position
                LCD_GotoXY(1,pos);
            }
        }

        // Check whether CLEAR key is pressed
        else if(key == KEY_CLEAR)
        {
            // Reset the entered number and digit count
            num = 0;
            digits = 0;
            pos = 0;

            // Clear the second LCD line
            CmdLCD(GOTO_LINE2_POS0);
            StrLCD("                ");
        }

        // Check whether ENTER key is pressed
        else if(key == KEY_ENTER)
        {
            // Stop reading the number
            break;
        }
    }

    // Return the final entered number
    return num;
}

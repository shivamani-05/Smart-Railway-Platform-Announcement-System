
// train_info_display.c

#include "delay.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "train_info.h"
#include "buzzer.h"

// Static variables to maintain train display and scrolling information
static int pos = 10;
static int first = 1;
static u32 lastTrainNo = 0xFFFFFFFF;
static u8 scrollMode = 0;

// Function to calculate the length of a string
int my_strlen(char *str)
{
    int len = 0;

    // Count characters until null character is reached
    while(*str)
    {
        len++;
        str++;
    }

    // Return total string length
    return len;
}

// Function to forcefully refresh the train display
void ForceTrainRefresh(void)
{
    // Reset train display parameters
    ResetTrainDisplay();

    // Reset last displayed train number
    lastTrainNo = 0;
}

// Function to reset train display parameters
void ResetTrainDisplay(void)
{
    // Reset scrolling position
    pos = 10;

    // Enable initial display
    first = 1;

    // Reset scrolling mode
    scrollMode = 0;
}

// Function to display train information on LCD
void DisplayTrain(u32 trainNo,char *trainName,char *dest,u8 platform,
                  u8 arrHour,u8 arrMin,u8 depHour,u8 depMin)
{
    // Character array to store scrolling text
    char disp[11] = "          ";

    char *scrollText;
    int len;
    int i;
    int index;

    // Check whether the train number has changed
    if(lastTrainNo != trainNo)
    {
        lastTrainNo = trainNo;

        // Reset display for the new train
        ResetTrainDisplay();

        // Clear LCD
        CmdLCD(CLEAR_LCD);
    }

    // Select train name or destination based on scrolling mode
    if(scrollMode == 0)
    {
        scrollText = trainName;
    }
    else
    {
        scrollText = dest;
    }

    // Calculate length of selected scrolling text
    len = my_strlen(scrollText);

    // Display train details initially
    if(first)
    {
        // Display train number
        LCD_GotoXY(0,0);
        U32LCD(trainNo);

        // Display separator symbol
        LCD_CharXY(0,5,'<');

        // Display platform number
        LCD_CharXY(1,0,'P');
        LCD_GotoXY(1,1);
        U32LCD(platform);

        // Display arrival time
        LCD_CharXY(1,3,'A');
        LCD_CharXY(1,4,(arrHour/10)+'0');
        LCD_CharXY(1,5,(arrHour%10)+'0');
        LCD_CharXY(1,6,':');
        LCD_CharXY(1,7,(arrMin/10)+'0');
        LCD_CharXY(1,8,(arrMin%10)+'0');

        // Display departure time
        LCD_CharXY(1,10,'D');
        LCD_CharXY(1,11,(depHour/10)+'0');
        LCD_CharXY(1,12,(depHour%10)+'0');
        LCD_CharXY(1,13,':');
        LCD_CharXY(1,14,(depMin/10)+'0');
        LCD_CharXY(1,15,(depMin%10)+'0');

        // Mark initial display as completed
        first = 0;
    }

    // Prepare characters for scrolling display
    for(i=0; i<10; i++)
    {
        // Calculate character index based on scrolling position
        index = i - pos;

        // Check whether index is within string length
        if(index >= 0 && index < len)
        {
            disp[i] = scrollText[index];
        }
        else
        {
            // Fill empty positions with spaces
            disp[i] = ' ';
        }
    }

    // Terminate the display string
    disp[10] = '\0';

    // Display scrolling text on LCD
    LCD_StringXY(0,6,disp);

    // Provide delay between scrolling steps
    #ifdef HARDWARE
        delay_ms(500);
    #else
        delay_ms(500);
    #endif

    // Move scrolling position towards left
    pos--;

    // Check whether the complete text has scrolled
    if(pos < -len)
    {
        // Reset scrolling position
        pos = 10;

        // Switch between train name and destination
        if(scrollMode == 0)
        {
            scrollMode = 1;
        }
        else
        {
            scrollMode = 0;
        }

        // Clear previous scrolling text
        LCD_StringXY(0,6,"          ");
    }
}

// Function to display the welcome screen
void WelcomeScreen(void)
{
    // Message to be displayed on the LCD
    char msg[] =
        "Smart Railway Platform Clock Announcement Controller";

    // Character array for scrolling message
    char disp[17] = "          ";

    int pos = 16;
    int len;
    int i;
    int index;
    int count = 0;

    // Calculate message length
    len = my_strlen(msg);

    // Clear LCD display
    CmdLCD(CLEAR_LCD);

    // Display welcome message
    LCD_GotoXY(0,0);
    StrLCD("   Welcome To   ");

    // Scroll welcome message across LCD
    while(count < 70)
    {
        // Clear display buffer with spaces
        for(i=0; i<16; i++)
        {
            disp[i] = ' ';
        }

        // Add null character at the end of string
        disp[16] = '\0';

        // Prepare characters for scrolling
        for(i=0; i<16; i++)
        {
            // Calculate character index
            index = i - pos;

            // Check whether index is within message length
            if(index >= 0 && index < len)
            {
                disp[i] = msg[index];
            }
            else
            {
                disp[i] = ' ';
            }
        }

        // Display scrolling message on second LCD line
        LCD_StringXY(1,0,disp);

        // Provide delay between scrolling steps
        #ifdef HARDWARE
            delay_ms(400);
        #else
            delay_ms(500);
        #endif

        // Move scrolling position towards left
        pos--;

        // Increment scrolling counter
        count++;
    }

    // Clear LCD after displaying welcome message
    CmdLCD(CLEAR_LCD);
}

// Function to check whether a train is approaching
void CheckTrainApproaching(u8 currentHour,u8 currentMin,u8 arrHour,u8 arrMin)
{
    u32 currentTotal;
    u32 arrivalTotal;
    u32 difference;

    // Static flag to prevent repeated buzzer alerts
    static u8 buzzerDone = 0;

    // Convert current time into total minutes
    currentTotal = currentHour * 60 + currentMin;

    // Convert train arrival time into total minutes
    arrivalTotal = arrHour * 60 + arrMin;

    // Handle arrival time when it falls on the next day
    if(arrivalTotal < currentTotal)
    {
        arrivalTotal += 24 * 60;
    }

    // Calculate remaining time until train arrival
    difference = arrivalTotal - currentTotal;

    // Check whether train arrives in exactly 5 minutes
    if(difference == 5)
    {
        // Generate alert only once
        if(buzzerDone == 0)
        {
            Buzzer_Alert();

            // Mark buzzer alert as completed
            buzzerDone = 1;
        }
    }

    // Reset buzzer flag when arrival time is more than 5 minutes away
    if(difference > 5)
    {
        buzzerDone = 0;
    }
}

// Function to display train platform, arrival and departure details
void DisplayTrainDetails(u8 platform,
                         u8 arrHour,
                         u8 arrMin,
                         u8 depHour,
                         u8 depMin)
{
    // Display platform label
    LCD_CharXY(1,0,'P');

    // Display platform number
    LCD_GotoXY(1,1);
    U32LCD(platform);

    // Display arrival label
    LCD_CharXY(1,3,'A');

    // Display arrival hour and minute
    LCD_CharXY(1,4,(arrHour/10)+'0');
    LCD_CharXY(1,5,(arrHour%10)+'0');
    LCD_CharXY(1,6,':');
    LCD_CharXY(1,7,(arrMin/10)+'0');
    LCD_CharXY(1,8,(arrMin%10)+'0');

    // Display departure label
    LCD_CharXY(1,10,'D');

    // Display departure hour and minute
    LCD_CharXY(1,11,(depHour/10)+'0');
    LCD_CharXY(1,12,(depHour%10)+'0');
    LCD_CharXY(1,13,':');
    LCD_CharXY(1,14,(depMin/10)+'0');
    LCD_CharXY(1,15,(depMin%10)+'0');
}

// Function to display RTC time and train delay on LCD
void DisplayTrainRTC(u8 hour,u8 min,u8 sec,u16 delayMin)
{
    // Display hours
    LCD_CharXY(1,0,(hour/10)+'0');
    LCD_CharXY(1,1,(hour%10)+'0');
    LCD_CharXY(1,2,':');

    // Display minutes
    LCD_CharXY(1,3,(min/10)+'0');
    LCD_CharXY(1,4,(min%10)+'0');
    LCD_CharXY(1,5,':');

    // Display seconds
    LCD_CharXY(1,6,(sec/10)+'0');
    LCD_CharXY(1,7,(sec%10)+'0');

    // Display delay label
    LCD_StringXY(1,9,"DY:");

    // Display hundreds digit of delay minutes
    LCD_CharXY(1,12,(delayMin/100)+'0');

    // Display tens digit of delay minutes
    LCD_CharXY(1,13,((delayMin/10)%10)+'0');

    // Display units digit of delay minutes
    LCD_CharXY(1,14,(delayMin%10)+'0');

    // Display minutes indicator
    LCD_StringXY(1,15,"M");
}

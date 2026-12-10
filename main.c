
// main.c

#include "lcd.h"
#include "lcd_defines.h"
#include "keypad.h"
#include "rtc.h"
#include "external_interrupt.h"
#include "menu.h"
#include "delay.h"
#include "train_info.h"
#include "train_database.h"
#include "led.h"
#include "buzzer.h"
#include <LPC21xx.h>

// Variables to store RTC time and date information
u32 hour,min,sec,date,month,year;

// Variables used to control LCD display switching
u8 displayMode = 0;
u8 trainSecondDisplay = 0;
u8 lastSec = 60;
u8 infoLastSec = 60;
u8 trainDisplayTime = 0;
u8 TrainInfoTimer = 0;
u8 TrainInfoActive = 0;

// External variable used to detect external interrupt request
extern volatile u8 edit_request;

// Constants representing days of the week
#define SUN 0
#define MON 1
#define TUE 2
#define WED 3
#define THU 4
#define FRI 5
#define SAT 6

int main()
{
    TB *train;          // Pointer to store current train details
    u16 now;            // Stores current time in minutes
    u16 dep;            // Stores train departure time in minutes

    // Initialize all hardware peripherals
    RTC_Init();
    InitLCD();
    Init_KPM();
    Init_EINT();
    InitLED();
    Buzzer_Init();

    // Display welcome message when the system starts
    WelcomeScreen();

    // Set initial RTC time, date and day
    SetRTCTimeInfo(9,24,45);
    SetRTCDateInfo(15,9,2026);
    SetRTCDay(MON);

    while(1)
    {
        // Check whether an external interrupt requested edit mode
        if(edit_request)
        {
            edit_request = 0;
            EditMode = 1;

            // Display menu to edit train information
            PrintMenu();

            // Activate temporary display if train information was changed
            if(TrainInfoChanged)
            {
                TrainInfoActive = 1;
                TrainInfoTimer = 0;
            }

            // Clear LCD and reset train display variables
            CmdLCD(CLEAR_LCD);

            displayMode = 0;
            trainSecondDisplay = 0;
            trainDisplayTime = 0;
            lastSec = 60;

            ResetTrainDisplay();
        }

        // Read current time from RTC
        GetRTCTimeInfo(&hour,&min,&sec);

        // Check whether the updated train information display is active
        if(TrainInfoActive)
        {
            // Execute timer logic whenever the RTC seconds value changes
            if(sec != infoLastSec)
            {
                infoLastSec = sec;
                TrainInfoTimer++;

                // Stop the temporary display after two seconds
                if(TrainInfoTimer >= 2)
                {
                    TrainInfoActive = 0;
                    TrainInfoChanged = 0;
                    TrainInfoTimer = 0;
                }
            }
        }

        // Convert current hour and minute into total minutes
        now = hour * 60 + min;

        // Check whether the current train needs to be updated
        if(ForceDisplay)
        {
            TB *nextTrain;

            train = CurrentTrain;

            // Check whether a current train is available
            if(train != 0)
            {
                // Calculate departure time including delay
                dep = train->depHour * 60
                    + train->depMin
                    + train->delayMin;

                // Check whether the train departure time has arrived
                if(now >= dep)
                {
                    // Find the next scheduled train
                    nextTrain = GetNextTrain(CurrentTrain);

                    // Switch to the next train if available
                    if(nextTrain != 0)
                    {
                        CurrentTrain = nextTrain;
                        ForceDisplay = 1;
                        train = nextTrain;

                        // Reset LCD display for the next train
                        ResetTrainDisplay();
                        CmdLCD(CLEAR_LCD);

                        displayMode = 0;
                        trainSecondDisplay = 0;
                        trainDisplayTime = 0;
                        lastSec = sec;
                    }
                    else
                    {
                        // Stop train display if no next train exists
                        ForceDisplay = 0;
                        CurrentTrain = 0;
                        train = 0;

                        // Reset display variables and clear LCD
                        ResetTrainDisplay();
                        CmdLCD(CLEAR_LCD);

                        displayMode = 0;
                        trainSecondDisplay = 0;
                        trainDisplayTime = 0;
                        lastSec = sec;
                    }
                }
            }
        }
        else
        {
            // Search for a train based on the current RTC time
            train = GetCurrentTrain(hour,min);

            // Activate train display when a matching train is found
            if(train != 0)
            {
                CurrentTrain = train;
                ForceDisplay = 1;
            }
        }

        // Update train status LEDs when the system is not in edit mode
        if(EditMode == 0)
        {
            UpdateTrainStatusLED(hour,min,train);
        }

        // Check whether train information is available for display
        if(train != 0)
        {
            // Initialize LCD when switching from RTC display to train display
            if(displayMode == 0)
            {
                CmdLCD(CLEAR_LCD);
                ResetTrainDisplay();

                displayMode = 1;
                trainSecondDisplay = 0;
                trainDisplayTime = 0;
                lastSec = sec;
            }

            // Display a delay notification when train delay information is updated
            if(ShowDelayMessage)
            {
                CmdLCD(CLEAR_LCD);

                // Display train number and train name
                LCD_GotoXY(0,0);
                U32LCD(train->trainNo);

                LCD_CharXY(0,5,':');
                LCD_StringXY(0,6,train->trainName);

                // Display train delay duration
                LCD_StringXY(1,0,"Delay:");
                U32LCD(DelayDisplayMinute);
                StrLCD(" Min");

                // Keep the delay message visible for a short duration
                #ifdef HARDWARE
                delay_ms(1000);
                #else
                delay_ms(500);
                #endif

                // Clear delay notification and restore normal display
                ShowDelayMessage = 0;
                ResetTrainDisplay();
                CmdLCD(CLEAR_LCD);

                trainSecondDisplay = 0;
                trainDisplayTime = 0;
                lastSec = sec;

                continue;
            }

            // Display basic train information on the LCD
            DisplayTrain(train->trainNo,
                         train->trainName,
                         train->destination,
                         train->platform,
                         train->arrHour,
                         train->arrMin,
                         train->depHour,
                         train->depMin);

            // Check whether the train is approaching
            CheckTrainApproaching(hour,
                                  min,
                                  train->arrHour,
                                  train->arrMin);

            // Check for a change in RTC seconds to control display timing
            if(sec != lastSec)
            {
                lastSec = sec;
                trainDisplayTime++;

                // Switch between train details and RTC information every five seconds
                if(trainDisplayTime >= 5)
                {
                    trainDisplayTime = 0;

                    // Toggle between the two LCD display modes
                    if(trainSecondDisplay == 0)
                        trainSecondDisplay = 1;
                    else
                        trainSecondDisplay = 0;

                    // Clear the second LCD line before displaying new information
                    CmdLCD(GOTO_LINE2_POS0);
                    StrLCD("                ");
                }
            }

            // Display platform, arrival time and departure time
            if(trainSecondDisplay == 0)
            {
                DisplayTrainDetails(train->platform,
                                    train->arrHour,
                                    train->arrMin,
                                    train->depHour,
                                    train->depMin);
            }
            else
            {
                // Display RTC time along with train delay information
                DisplayTrainRTC(hour,min,sec,train->delayMin);
            }
        }
        else
        {
            // Reset display when switching from train information to RTC mode
            if(displayMode == 1)
            {
                CmdLCD(CLEAR_LCD);
                ResetTrainDisplay();

                displayMode = 0;
                trainSecondDisplay = 0;
                trainDisplayTime = 0;
                lastSec = sec;
            }

            // Display current RTC time when no train is available
            DisplayRTCTime(hour,min,sec);

            // Read and display current RTC date
            GetRTCDateInfo(&date,&month,&year);
            DisplayRTCDate(date,month,year);

            // Read and display current day of the week
            GetRTCDay(&day);
            DisplayRTCDay(day);
        }
    }
}

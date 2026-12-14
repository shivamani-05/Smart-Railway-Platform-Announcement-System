
// train_db.c

#include "train_database.h"

// Train database containing train number, name, destination,
// platform number, arrival time, departure time and delay details
TB traindb[MAX] =
{
    {12345,"andhra express","kadapa",1,9,30,9,40,0,0},
    {12723,"telangana express","hazrat nizamuddin",2,10,30,10,40,0,0},
    {12704,"falaknuma express","Vishakapatnam",3,11,00,11,10,0,0}
};

// Flag to indicate whether delay message should be displayed
u8 ShowDelayMessage = 0;

// Stores the minute at which delay information is displayed
u16 DelayDisplayMinute = 0;

// Pointer to store the currently selected train
TB *CurrentTrain = 0;

// Flag to force train information display
u8 ForceDisplay = 0;

// Flag to indicate platform change
volatile u8 PlatformChanged = 0;

// Flag to indicate train information change
u8 TrainInfoChanged = 0;

// Function to find a train using its train number
TB *FindTrain(u32 trainNo)
{
    s32 i;

    // Search for the given train number in the database
    for(i=0;i<MAX;i++)
    {
        // Check whether the train number matches
        if(traindb[i].trainNo == trainNo)
        {
            // Return the address of the matching train record
            return &traindb[i];
        }
    }

    // Return NULL if the train is not found
    return 0;
}

// Function to identify the currently running or approaching train
TB *GetCurrentTrain(u8 hour,u8 min)
{
    u16 now;
    u16 arr;
    u16 dep;
    s32 i;

    // Convert current time into total minutes
    now = hour * 60 + min;

    // Search through all train records
    for(i=0;i<MAX;i++)
    {
        // Calculate arrival time including delay
        arr = traindb[i].arrHour * 60
            + traindb[i].arrMin
            + traindb[i].delayMin;

        // Calculate departure time including delay
        dep = traindb[i].depHour * 60
            + traindb[i].depMin
            + traindb[i].delayMin;

        // Check whether the train has a delay
        if(traindb[i].delayMin > 0)
        {
            // If delayed, check whether departure time is not yet reached
            if(now < dep)
            {
                // Return the current train record
                return &traindb[i];
            }
        }
        else
        {
            // Check whether current time is within the train arrival window
            if((now >= (arr - 5)) && (now < dep))
            {
                // Return the current train record
                return &traindb[i];
            }
        }
    }

    // Return NULL if no current train is found
    return 0;
}

// Function to get the next train from the database
TB *GetNextTrain(TB *current)
{
    s32 i;

    // Check whether the current train pointer is valid
    if(current == 0)
        return 0;

    // Search for the current train in the database
    for(i=0;i<MAX;i++)
    {
        // Compare the address of each train record
        if(&traindb[i] == current)
        {
            // Check whether another train record exists
            if(i + 1 < MAX)
            {
                // Return the address of the next train record
                return &traindb[i + 1];
            }

            // Return NULL if the current train is the last train
            return 0;
        }
    }

    // Return NULL if the current train is not found
    return 0;
}

#include "time.h"
#include <xc.h>
#include <pic16f887.h>

// Initialize time with starting values
void time_init(time_t *time, uint8_t hours, uint8_t minutes, uint8_t seconds)
{
    time->hours = hours;
    time->minutes = minutes;
    time->seconds = seconds;
    time->milliseconds = 0;
}

// Call this function from your 1ms timer interrupt for each time instance
void time_update_1ms(time_t *time)
{
    time->milliseconds++;
    
    if(time->milliseconds >= 1000)
    {
        time->milliseconds = 0;
        time->seconds++;
        
        if(time->seconds >= 60)
        {
            time->seconds = 0;
            time->minutes++;
            
            if(time->minutes >= 60)
            {
                time->minutes = 0;
                time->hours++;
                
                if(time->hours >= 24)
                {
                    time->hours = 0;
                }
            }
        }
    }
}

// Set new time
void time_set(time_t *time, uint8_t hours, uint8_t minutes, uint8_t seconds)
{
    time->hours = hours;
    time->minutes = minutes;
    time->seconds = seconds;
    time->milliseconds = 0;
}

// Add time functions
void time_add_seconds(time_t *time, uint8_t seconds)
{
    time->seconds += seconds;
    
    while(time->seconds >= 60)
    {
        time->seconds -= 60;
        time_add_minutes(time, 1);
    }
}

void time_add_minutes(time_t *time, uint8_t minutes)
{
    time->minutes += minutes;
    
    while(time->minutes >= 60)
    {
        time->minutes -= 60;
        time_add_hours(time, 1);
    }
}

void time_add_hours(time_t *time, uint8_t hours)
{
    time->hours = (time->hours + hours) % 24;
}

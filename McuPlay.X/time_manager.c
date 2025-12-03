#include "time_manager.h"
#include <xc.h>

// All the possible alarms
static alarm alarms[4];

void TIME_Init(uint8_t time_hours, uint8_t time_minutes, uint8_t time_seconds)
{
    // Set current time
    time_init(&system_time, time_hours, time_minutes, time_seconds);
    
    // Initialize all alarms as disabled with no callbacks
    for(uint8_t i = 0; i < 4; i++)
    {
        time_set(&alarms[i].time, 0, 0, 0);
        alarms[i].enabled = 0;
        alarms[i].triggered = 0;
        alarms[i].callback = 0;  // NULL pointer
    }
}

void TIME_SetAlarm(uint8_t alarm_idx, uint8_t hours, uint8_t minutes, uint8_t seconds, alarm_callback_t callback){
    if(alarm_idx >= 4) return;
    
    time_set(&alarms[alarm_idx].time, hours, minutes, seconds);
    alarms[alarm_idx].enabled = 1;
    alarms[alarm_idx].triggered = 0;
    alarms[alarm_idx].callback = callback;
}

static void checkAlarms()
{
    for(uint8_t i = 0; i < 4; i++)
    {
        if(alarms[i].enabled && !alarms[i].triggered)
        {
            if(system_time.hours == alarms[i].time.hours &&
               system_time.minutes == alarms[i].time.minutes &&
               system_time.seconds == alarms[i].time.seconds)
            {
                alarms[i].triggered = 1;
                
                // Call the callback function if it exists
                if(alarms[i].callback != 0)
                {
                    alarms[i].callback();
                }
            }
        }
    }
}


void TIME_call_1ms(){
    time_update_1ms(&system_time);
}

void TIME_call_1s(){
    checkAlarms();
}

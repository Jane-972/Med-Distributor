#ifndef TIME_MANAGER_H
#define	TIME_MANAGER_H

#include <xc.h> 
#include "time.h"

typedef void (*alarm_callback_t)();

// Alarm structure with callback
typedef struct alarm_t {
    time_t time;
    uint8_t enabled;
    uint8_t triggered;
    alarm_callback_t callback;  
} alarm;

void TIME_call_1ms();
void TIME_call_1s();
void TIME_Init(uint8_t time_hours, uint8_t time_minutes, uint8_t time_seconds);
void TIME_SetAlarm(uint8_t alarm_idx, uint8_t hours, uint8_t minutes, uint8_t seconds, alarm_callback_t callback);


time_t system_time;

#endif


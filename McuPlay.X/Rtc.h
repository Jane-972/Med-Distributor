#ifndef RTC_DS3231_H
#define RTC_DS3231_H

#include <xc.h>
#include <stdint.h>

typedef struct {
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t day;   // 1-7
    uint8_t date;  // 1-31
    uint8_t month; // 1-12
    uint8_t year;  // 0-99
} rtc_time_t;

void RTC_Init(void);
void RTC_SetTime(const rtc_time_t *time);
void RTC_GetTime(rtc_time_t *time);
void RTC_SetAlarm(uint8_t alarm_num, uint8_t hours, uint8_t minutes, uint8_t seconds);

#endif // RTC_DS3231_H

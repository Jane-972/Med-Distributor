#ifndef TIME_H
#define	TIME_H

#include <xc.h>  
#include "config.h"

// Time structure
typedef struct {
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
    uint16_t milliseconds;
} time_t;

// Function prototypes
void time_init(time_t *time, uint8_t hours, uint8_t minutes, uint8_t seconds);
void time_update_1ms(time_t *time);
void time_add_seconds(time_t *time, uint8_t seconds);
void time_add_minutes(time_t *time, uint8_t minutes);
void time_add_hours(time_t *time, uint8_t hours);
void time_set(time_t *time, uint8_t hours, uint8_t minutes, uint8_t seconds);

#endif


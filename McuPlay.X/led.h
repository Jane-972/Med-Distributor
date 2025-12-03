#ifndef LED_H
#define	LED_H

#include <xc.h>  
#include "config.h"

// LED Definitions
#define LED_BLUE   RE0
#define LED_GREEN  RE1
#define LED_RED    RE2

void LED_Init(void);

#endif


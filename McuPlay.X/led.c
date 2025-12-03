#include "led.h"

void LED_Init(void)
{
    // Set LED pins as outputs
    TRISE0 = 0;
    TRISE1 = 0;
    TRISE2 = 0;
    
    // Turn all LEDs off initially
    LED_BLUE = 0;
    LED_GREEN = 0;
    LED_RED = 0;
}
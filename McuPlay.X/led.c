#include "led.h"

void LED_Init(void)
{
    // Make RE0..RE2 outputs
    TRISE0 = 0;
    TRISE1 = 0;
    TRISE2 = 0;

    // Ensure digital on PORTE (ANSELE not present on some devices; ignore if not)
#ifdef ANSEL
    ANSEL = 0x00;
#endif
#ifdef ANSELH
    ANSELH = 0x00;
#endif

    // Turn off LEDs
    LED_BLUE = 0;
    LED_GREEN = 0;
    LED_RED = 0;
}

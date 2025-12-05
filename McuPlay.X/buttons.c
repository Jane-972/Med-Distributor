#include "buttons.h"

// Debounce counters and previous state trackers
static int buttonUpCounter = 0;
static int buttonDownCounter = 0;
static int buttonNextCounter = 0;

static int buttonUpPrev = 0;
static int buttonDownPrev = 0;
static int buttonNextPrev = 0;

void ButtonsInit(void) {
    // Make PORTB digital and configure pull-ups
    ANSELH = 0x00; // RB<7:0> digital
    // Configure RB4, RB5, RB6 as inputs
    TRISB4 = 1;
    TRISB5 = 1;
    TRISB6 = 1;

    // Enable weak pull-ups on PORTB (active low)
    OPTION_REGbits.nRBPU = 0; // 0 = pull-ups enabled
    WPUB4 = 1;
    WPUB5 = 1;
    WPUB6 = 1;

    // small settle delay
    __delay_ms(10);
}

void ButtonsUpdate(void) {
    // active low: pressed -> 0
    if (BUTTON_UP == 0) {
        if (buttonUpCounter < 1000) buttonUpCounter++;
    } else {
        buttonUpCounter = 0;
    }

    if (BUTTON_DOWN == 0) {
        if (buttonDownCounter < 1000) buttonDownCounter++;
    } else {
        buttonDownCounter = 0;
    }

    if (BUTTON_NEXT == 0) {
        if (buttonNextCounter < 1000) buttonNextCounter++;
    } else {
        buttonNextCounter = 0;
    }
}

int ButtonIsPressed(int button) {
    int result = 0;
    const int threshold = 20; // ~20 * 10ms = ~200ms depending on call period

    switch (button) {
        case 0: // UP
            if (buttonUpCounter >= threshold && buttonUpPrev == 0) {
                result = 1;
            }
            buttonUpPrev = (buttonUpCounter >= threshold);
            break;
        case 1: // DOWN
            if (buttonDownCounter >= threshold && buttonDownPrev == 0) {
                result = 1;
            }
            buttonDownPrev = (buttonDownCounter >= threshold);
            break;
        case 2: // NEXT
            if (buttonNextCounter >= threshold && buttonNextPrev == 0) {
                result = 1;
            }
            buttonNextPrev = (buttonNextCounter >= threshold);
            break;
        default:
            break;
    }
    return result;
}

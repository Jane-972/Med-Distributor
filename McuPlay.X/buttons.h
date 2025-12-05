#ifndef BUTTONS_H
#define BUTTONS_H
#include <xc.h>
#include "config.h"

#define BUTTON_UP   RB4
#define BUTTON_DOWN RB5
#define BUTTON_NEXT RB6

typedef enum{
    BUTTON_STATE_IDLE,
    BUTTON_STATE_PRESSED,
    BUTTON_STATE_RELEASED
} ButtonState;

void ButtonsInit(void);
int ButtonIsPressed(int button);
void ButtonsUpdate(void);

#endif
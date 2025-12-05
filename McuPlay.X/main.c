#include <xc.h>
#include <stdint.h>
#include "config.h"
#include "screen.h"
#include "servo.h"
#include "time.h"
#include "time_manager.h"
#include "led.h"
#include "buttons.h"

// CONFIG pragmas (adjust to your board)
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = ON
#pragma config LVP = OFF

typedef enum {
    STATE_RUNNING,
    STATE_SETUP_ALARM,
    STATE_SETUP_HOURS,
    STATE_SETUP_MINUTES,
    STATE_SETUP_SECONDS
} system_state_t;

static system_state_t current_state = STATE_RUNNING;
static uint8_t current_alarm = 0;
static uint8_t temp_hours = 0;
static uint8_t temp_minutes = 0;
static uint8_t temp_seconds = 0;

void alarm_callback_1(void) {
    LCD_SetCursor(1, 0);
    LCD_String("PILL 1 READY  ");
    Servo_Open(1);
    LED_GREEN = 1;
}

void alarm_callback_2(void) {
    LCD_SetCursor(1, 0);
    LCD_String("PILL 2 READY  ");
    Servo_Open(2);
    LED_BLUE = 1;
}

void alarm_callback_3(void) {
    LCD_SetCursor(1, 0);
    LCD_String("PILL 3 READY  ");
    Servo_Open(3);
    LED_GREEN = 1;
}

void alarm_callback_4(void) {
    LCD_SetCursor(1, 0);
    LCD_String("PILL 4 READY  ");
    Servo_Open(4);
    LED_BLUE = 1;
}

void ProcessButtons(void) {
    if (ButtonIsPressed(2)) { // NEXT
        switch (current_state) {
            case STATE_RUNNING:
                current_state = STATE_SETUP_ALARM;
                current_alarm = 0;
                temp_hours = temp_minutes = temp_seconds = 0;
                LCD_ClearDisplay();
                LCD_SetCursor(0,0);
                LCD_String("Setup Alarm 1");
                LED_RED = 1;
                break;
            case STATE_SETUP_ALARM:
                current_state = STATE_SETUP_HOURS;
                LCD_ClearDisplay();
                LCD_SetCursor(0,0);
                LCD_String("Set Hours:");
                LCD_SetCursor(1,0);
                LCD_Number2Digit(temp_hours);
                break;
            case STATE_SETUP_HOURS:
                current_state = STATE_SETUP_MINUTES;
                LCD_ClearDisplay();
                LCD_SetCursor(0,0);
                LCD_String("Set Minutes:");
                LCD_SetCursor(1,0);
                LCD_Number2Digit(temp_minutes);
                break;
            case STATE_SETUP_MINUTES:
                current_state = STATE_SETUP_SECONDS;
                LCD_ClearDisplay();
                LCD_SetCursor(0,0);
                LCD_String("Set Seconds:");
                LCD_SetCursor(1,0);
                LCD_Number2Digit(temp_seconds);
                break;
            case STATE_SETUP_SECONDS: {
                alarm_callback_t callbacks[] = {alarm_callback_1, alarm_callback_2, alarm_callback_3, alarm_callback_4};
                TIME_SetAlarm(current_alarm, temp_hours, temp_minutes, temp_seconds, callbacks[current_alarm]);

                current_alarm++;
                if (current_alarm >= 4) {
                    current_state = STATE_RUNNING;
                    LED_RED = 0;
                    LED_GREEN = 1;
                    LCD_ClearDisplay();
                } else {
                    current_state = STATE_SETUP_ALARM;
                    temp_hours = temp_minutes = temp_seconds = 0;
                    LCD_ClearDisplay();
                    LCD_SetCursor(0,0);
                    LCD_String("Setup Alarm ");
                    LCD_Char('1' + current_alarm);
                }
                break;
            }
        }
    }

    if (ButtonIsPressed(0)) { // UP
        switch (current_state) {
            case STATE_SETUP_HOURS:
                temp_hours = (temp_hours + 1) % 24;
                LCD_SetCursor(1,0);
                LCD_Number2Digit(temp_hours);
                break;
            case STATE_SETUP_MINUTES:
                temp_minutes = (temp_minutes + 1) % 60;
                LCD_SetCursor(1,0);
                LCD_Number2Digit(temp_minutes);
                break;
            case STATE_SETUP_SECONDS:
                temp_seconds = (temp_seconds + 1) % 60;
                LCD_SetCursor(1,0);
                LCD_Number2Digit(temp_seconds);
                break;
            default:
                break;
        }
    }

    if (ButtonIsPressed(1)) { // DOWN
        switch (current_state) {
            case STATE_SETUP_HOURS:
                if (temp_hours == 0) temp_hours = 23; else temp_hours--;
                LCD_SetCursor(1,0);
                LCD_Number2Digit(temp_hours);
                break;
            case STATE_SETUP_MINUTES:
                if (temp_minutes == 0) temp_minutes = 59; else temp_minutes--;
                LCD_SetCursor(1,0);
                LCD_Number2Digit(temp_minutes);
                break;
            case STATE_SETUP_SECONDS:
                if (temp_seconds == 0) temp_seconds = 59; else temp_seconds--;
                LCD_SetCursor(1,0);
                LCD_Number2Digit(temp_seconds);
                break;
            default:
                break;
        }
    }
}

void main(void) {
    LCD_Init();
    Servo_Init();
    LED_Init();
    ButtonsInit();

    TIME_Init(9, 30, 0);

    LCD_SetCursor(0, 0);
    LCD_String("Pill System");
    LCD_SetCursor(1, 0);
    LCD_String("Press NEXT");

    // Close servos
    Servo_Close(1);
    Servo_Close(2);
    Servo_Close(3);
    Servo_Close(4);

    LED_BLUE = 1; // ready

    while (1) {
        ProcessButtons();
        __delay_ms(10);
        // Display updated by ISR once per second via TIME_call_1s
    }
}

/* TMR0 interrupt routine - make sure your compiler supports the __interrupt keyword and your
   configuration matches your device. Adjust TMR0 reload and prescaler as needed. */
static int ms_counter_for_display = 1000;

void __interrupt() ISR(void) {
    if (INTCONbits.T0IF) {
        // reload to get ~1ms tick (tweak TMR0 reload value to match your clock + prescaler)
        TMR0 = 100;
        INTCONbits.T0IF = 0;

        // Update servo PWM frames
        Servo_Update();

        // update system time
        TIME_call_1ms();

        // update buttons
        ButtonsUpdate();

        // every 1 second update display and call TIME_call_1s
        if (--ms_counter_for_display == 0) {
            TIME_call_1s();

            if (current_state == STATE_RUNNING) {
                LCD_SetCursor(0,0);
                LCD_DisplayDate(&system_time);
            }

            ms_counter_for_display = 1000;
        }
    }
}

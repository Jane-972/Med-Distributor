#include <xc.h>
#include <pic16f887.h>
#include "config.h"
#include "screen.h"
#include "servo.h"
#include "time.h"
#include "time_manager.h"
#include "led.h"
#include "buttons.h"

#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = ON
#pragma config LVP = OFF

// Buzzer pin definition
#define BUZZER RC5

// State machine for setup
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

// Servo auto-close timers (in seconds)
static uint8_t servo_timer[4] = {0, 0, 0, 0};
static uint8_t servo_open_duration = 5; // Close after 5 seconds

// Buzzer timer (in seconds)
static uint8_t buzzer_timer = 0;
static uint8_t buzzer_duration = 5; // Buzzer on for 5 seconds

// Display update flag
static uint8_t display_needs_update = 1;
static uint8_t last_displayed_seconds = 0xFF;

void alarm_callback_1() {
    LCD_SetCursor(1, 0);
    LCD_String("PILL 1 READY   ");
    Servo_Open(1);
    LED_RED = 1;     // Red when alarm reached
    LED_GREEN = 0;
    LED_BLUE = 0;
    BUZZER = 1;      // Turn on buzzer
    servo_timer[0] = servo_open_duration;
    buzzer_timer = buzzer_duration;
}

void alarm_callback_2() {
    LCD_SetCursor(1, 0);
    LCD_String("PILL 2 READY   ");
    Servo_Open(2);
    LED_RED = 1;     // Red when alarm reached
    LED_GREEN = 0;
    LED_BLUE = 0;
    BUZZER = 1;      // Turn on buzzer
    servo_timer[1] = servo_open_duration;
    buzzer_timer = buzzer_duration;
}

void alarm_callback_3() {
    LCD_SetCursor(1, 0);
    LCD_String("PILL 3 READY   ");
    Servo_Open(3);
    LED_RED = 1;     // Red when alarm reached
    LED_GREEN = 0;
    LED_BLUE = 0;
    BUZZER = 1;      // Turn on buzzer
    servo_timer[2] = servo_open_duration;
    buzzer_timer = buzzer_duration;
}

void alarm_callback_4() {
    LCD_SetCursor(1, 0);
    LCD_String("PILL 4 READY   ");
    Servo_Open(4);
    LED_RED = 1;     // Red when alarm reached
    LED_GREEN = 0;
    LED_BLUE = 0;
    BUZZER = 1;      // Turn on buzzer
    servo_timer[3] = servo_open_duration;
    buzzer_timer = buzzer_duration;
}

void UpdateDisplay(void) {
    switch(current_state) {
        case STATE_SETUP_ALARM:
            LCD_ClearDisplay();
            LCD_SetCursor(0, 0);
            LCD_String("Setup Alarm ");
            LCD_Char('1' + current_alarm);
            LCD_SetCursor(1, 0);
            LCD_String("Press NEXT");
            break;
            
        case STATE_SETUP_HOURS:
            LCD_SetCursor(0, 0);
            LCD_String("Set Hours:      ");
            LCD_SetCursor(1, 0);
            LCD_Number2Digit(temp_hours);
            LCD_String(":--:--        ");
            break;
            
        case STATE_SETUP_MINUTES:
            LCD_SetCursor(0, 0);
            LCD_String("Set Minutes:    ");
            LCD_SetCursor(1, 0);
            LCD_Number2Digit(temp_hours);
            LCD_Char(':');
            LCD_Number2Digit(temp_minutes);
            LCD_String(":--        ");
            break;
            
        case STATE_SETUP_SECONDS:
            LCD_SetCursor(0, 0);
            LCD_String("Set Seconds:    ");
            LCD_SetCursor(1, 0);
            LCD_Number2Digit(temp_hours);
            LCD_Char(':');
            LCD_Number2Digit(temp_minutes);
            LCD_Char(':');
            LCD_Number2Digit(temp_seconds);
            LCD_String("        ");
            break;
            
        case STATE_RUNNING:
            // Only update if seconds changed
            if(last_displayed_seconds != system_time.seconds) {
                LCD_SetCursor(0, 0);
                LCD_DisplayDate(&system_time);
                
                // Check if any alarm is currently active
                uint8_t alarm_active = 0;
                for(uint8_t i = 0; i < 4; i++) {
                    if(servo_timer[i] > 0) {
                        alarm_active = 1;
                        break;
                    }
                }
                
                // Only clear line 1 if no alarm is active
                if(!alarm_active) {
                    LCD_SetCursor(1, 0);
                    LCD_String("                "); // Clear line 1 (16 spaces)
                }
                
                last_displayed_seconds = system_time.seconds;
            }
            break;
    }
}

void ProcessButtons(void) {
    if(ButtonIsPressed(2)) { // NEXT button
        switch(current_state) {
            case STATE_RUNNING:
                current_state = STATE_SETUP_ALARM;
                current_alarm = 0;
                temp_hours = system_time.hours;
                temp_minutes = system_time.minutes;
                temp_seconds = system_time.seconds;
                LED_BLUE = 1;   // Blue while entering values
                LED_GREEN = 0;
                LED_RED = 0;
                display_needs_update = 1;
                break;
                
            case STATE_SETUP_ALARM:
                current_state = STATE_SETUP_HOURS;
                display_needs_update = 1;
                break;
                
            case STATE_SETUP_HOURS:
                current_state = STATE_SETUP_MINUTES;
                display_needs_update = 1;
                break;
                
            case STATE_SETUP_MINUTES:
                current_state = STATE_SETUP_SECONDS;
                display_needs_update = 1;
                break;
                
            case STATE_SETUP_SECONDS:
                // Save alarm
                alarm_callback_t callbacks[] = {alarm_callback_1, alarm_callback_2, 
                                               alarm_callback_3, alarm_callback_4};
                TIME_SetAlarm(current_alarm, temp_hours, temp_minutes, 
                            temp_seconds, callbacks[current_alarm]);
                
                current_alarm++;
                if(current_alarm >= 4) {
                    // All alarms set, return to running
                    current_state = STATE_RUNNING;
                    LED_BLUE = 0;
                    LED_GREEN = 1;  // Green when waiting for alarms
                    LED_RED = 0;
                    last_displayed_seconds = 0xFF;
                } else {
                    // Set next alarm
                    current_state = STATE_SETUP_ALARM;
                    temp_hours = system_time.hours;
                    temp_minutes = system_time.minutes;
                    temp_seconds = system_time.seconds;
                }
                display_needs_update = 1;
                break;
        }
    }
    
    if(ButtonIsPressed(0)) { // UP button
        switch(current_state) {
            case STATE_SETUP_HOURS:
                temp_hours = (temp_hours + 1) % 24;
                display_needs_update = 1;
                break;
                
            case STATE_SETUP_MINUTES:
                temp_minutes = (temp_minutes + 1) % 60;
                display_needs_update = 1;
                break;
                
            case STATE_SETUP_SECONDS:
                temp_seconds = (temp_seconds + 1) % 60;
                display_needs_update = 1;
                break;
        }
    }
    
    if(ButtonIsPressed(1)) { // DOWN button
        switch(current_state) {
            case STATE_SETUP_HOURS:
                if(temp_hours == 0) temp_hours = 23;
                else temp_hours--;
                display_needs_update = 1;
                break;
                
            case STATE_SETUP_MINUTES:
                if(temp_minutes == 0) temp_minutes = 59;
                else temp_minutes--;
                display_needs_update = 1;
                break;
                
            case STATE_SETUP_SECONDS:
                if(temp_seconds == 0) temp_seconds = 59;
                else temp_seconds--;
                display_needs_update = 1;
                break;
        }
    }
}

void main(void) {
    // Initialize buzzer pin (RC5)
    TRISC5 = 0;     // RC5 as output
    BUZZER = 0;     // Buzzer off initially
    
    LCD_Init();
    Servo_Init();
    LED_Init();
    ButtonsInit();
    
    // Initialize with current time
    TIME_Init(9, 30, 0);
    
    Servo_Close(1);
    __delay_ms(500);
    Servo_Close(2);
    __delay_ms(500);
    Servo_Close(3);
    __delay_ms(500);
    Servo_Close(4);
    __delay_ms(500);
    
    LCD_SetCursor(0, 0);
    LCD_String("Pill System");
    LCD_SetCursor(1, 0);
    LCD_String("Press NEXT");
    
    LED_GREEN = 1;  // Green when waiting for alarms
    
    while(1) {
        ProcessButtons();
        
        if(display_needs_update) {
            UpdateDisplay();
            display_needs_update = 0;
        }
        
        __delay_ms(10);
    }
}

static int second_counter = 1000;

void __interrupt() ISR(void) {
    if(INTCONbits.T0IF) {
        TMR0 = 100;
        INTCONbits.T0IF = 0;
        
        Servo_Update();
        TIME_call_1ms();
        ButtonsUpdate();
        
        if(--second_counter == 0) {
            TIME_call_1s();
            
            // Handle buzzer timer
            if(buzzer_timer > 0) {
                buzzer_timer--;
                if(buzzer_timer == 0) {
                    BUZZER = 0;  // Turn off buzzer
                }
            }
            
            // Handle servo auto-close timers
            for(uint8_t i = 0; i < 4; i++) {
                if(servo_timer[i] > 0) {
                    servo_timer[i]--;
                    if(servo_timer[i] == 0) {
                        Servo_Close(i + 1);
                        // When servo closes, return to green (waiting state)
                        if(current_state == STATE_RUNNING) {
                            LED_RED = 0;
                            LED_GREEN = 1;
                            LED_BLUE = 0;
                        }
                    }
                }
            }
            
            if(current_state == STATE_RUNNING) {
                display_needs_update = 1;
            }
            
            second_counter = 1000;
        }
    }
}
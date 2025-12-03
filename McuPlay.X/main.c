#include <xc.h>
#include <pic16f887.h>
#include "config.h"
#include "screen.h"
#include "servo.h"
#include "time.h"
#include "time_manager.h"
#include "led.h"

#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config BOREN = ON
#pragma config LVP = OFF

static void SetupTimer0(void);


void first_alarm(){
    LCD_SetCursor(1, 0);
    LCD_String("OPEN 1");
    Servo_Open(1);
    LED_GREEN = 1;
}

void main(void) {
    LCD_Init();
    Servo_Init();
    LED_Init();
    
    TIME_Init(9, 30, 0);
    TIME_SetAlarm(0, 9, 30, 10, first_alarm);
    
    LCD_SetCursor(0, 0);
    LCD_String("Entrez 1er");


    LCD_SetCursor(1, 0);
    LCD_String("In 10 seconds");
    
    // All servos close
    Servo_Close(1);
    Servo_Close(2);
    Servo_Close(3);
    Servo_Close(4);
    
    __delay_ms(500);
    LCD_ClearDisplay();
        
    // Test all servos
    while(1) {
    }
}

static void SetupTimer0(void) {
    OPTION_REG = 0x84;  // Prescaler 1:32
    TMR0 = 100;         // Preload for 1ms at 20MHz
    INTCON = 0xA0;      // Enable TMR0 interrupt and global interrupts
}


static int second_counter = 1000;

void __interrupt() ISR(void) {
    if(INTCONbits.T0IF) {
        TMR0 = 100;     // Reset timer preload
        INTCONbits.T0IF = 0;
        
        // All 1ms functions
        Servo_Update();
        TIME_call_1ms();
        
        // Temp
        if(--second_counter == 0){
            TIME_call_1s();
            
            LCD_SetCursor(0, 0);
            LCD_DisplayDate(&system_time);
            
            LED_RED = !LED_RED;
            
            
            second_counter = 1000;
        }
        
    }
}
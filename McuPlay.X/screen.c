#include "screen.h"
#include "time.h"
#include <xc.h>
#include <pic16f887.h>

static void LCD_SendNibble(unsigned char nibble) {
    PORTD = (PORTD & 0xF0) | (nibble & 0x0F);
    LCD_EN = 1;
    __delay_ms(2);
    LCD_EN = 0;
    __delay_ms(2);
}

static void LCD_Command(unsigned char cmd) {
    LCD_RS = 0;
    LCD_SendNibble(cmd >> 4);
    LCD_SendNibble(cmd & 0x0F);
}

static void LCD_Char(unsigned char data) {
    LCD_RS = 1;
    LCD_SendNibble(data >> 4);
    LCD_SendNibble(data & 0x0F);
}

void LCD_ClearDisplay(){
    LCD_Command(0x01); 
    __delay_ms(2);
}

void LCD_String(const char *str) {
    while(*str) LCD_Char(*str++);
}

void LCD_Number2Digit(unsigned char number) {
    LCD_Char(number/10 + '0');
    LCD_Char(number%10 + '0');
}

void LCD_DisplayDate(time_t *time){
    LCD_Char(time->hours/10 + '0');
    LCD_Char(time->hours%10 + '0');
    LCD_Char(':');
    
    LCD_Char(time->minutes/10 + '0');
    LCD_Char(time->minutes%10 + '0');
    LCD_Char(':');
            
    LCD_Char(time->seconds/10 + '0');
    LCD_Char(time->seconds%10 + '0');
    
    LCD_String("        "); // 8 empty chars
}

void LCD_Init() {
    // Configure PORTB for digital I/O
    ANSELH = 0x00;  // Set all PORTB pins as digital (RB0-RB3 are analog by default)
    
    // Set control pins as output
    TRISB0 = 0;
    TRISB1 = 0;
    
    // Set PORTD as output
    TRISD = 0x00;
    
    // Initialize all pins low
    PORTB = 0x00;
    PORTD = 0x00;
    
    __delay_ms(50);
    
    // Initialization sequence
    LCD_Command(0x02);
    __delay_ms(5);
    LCD_Command(0x28);
    __delay_ms(5);
    LCD_Command(0x0C);
    __delay_ms(5);
    LCD_Command(0x01);
    __delay_ms(5);
    LCD_Command(0x06);
    __delay_ms(5);
}

void LCD_SetCursor(unsigned char row, unsigned char col) {
    unsigned char address;
    address = (row == 0) ? 0x80 : 0xC0;
    LCD_Command(address + col);
}


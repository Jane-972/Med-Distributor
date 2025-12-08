#ifndef SCREEN_H
#define SCREEN_H

#include <xc.h>  
#include "config.h"
#include "time.h"

#define LCD_RS RB0
#define LCD_EN RB1

/* Public functions */
void LCD_Init(void);
void LCD_ClearDisplay(void);
void LCD_String(const char *str);
void LCD_Number2Digit(unsigned char number);
void LCD_SetCursor(unsigned char row, unsigned char col);
void LCD_DisplayDate(time_t *time);
void LCD_Char(unsigned char data);

#endif
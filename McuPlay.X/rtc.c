#include "Rtc.h"
#include <xc.h>
#include <stdint.h>
#include "config.h"


#define DS3231_WRITE 0xD0
#define DS3231_READ  0xD1

static uint8_t bcd_to_dec(uint8_t bcd) {
    return (uint8_t)(((bcd >> 4) * 10) + (bcd & 0x0F));
}
static uint8_t dec_to_bcd(uint8_t dec) {
    return (uint8_t)(((dec / 10) << 4) | (dec % 10));
}

/* Simple I2C routines for MSSP in master mode. Adjust timings/addressing if needed. */
void I2C_Init(void) {
    TRISC3 = 1; // SCL
    TRISC4 = 1; // SDA
    SSPSTAT = 0x80;
    SSPCON = 0x28; // I2C Master mode, clock = FOSC/(4*(SSPADD+1))
    SSPCON2 = 0x00;
    SSPADD = 0x31; // ~100k @ 20MHz
}

void I2C_Start(void) {
    SSPCON2bits.SEN = 1;
    while (SSPCON2bits.SEN);
}

void I2C_Stop(void) {
    SSPCON2bits.PEN = 1;
    while (SSPCON2bits.PEN);
}

void I2C_Write(uint8_t data) {
    SSPBUF = data;
    while (SSPSTATbits.BF);
    // wait for completion
    while (SSPCON2bits.ACKSTAT); // wait for ack
}

uint8_t I2C_Read(uint8_t send_ack) {
    SSPCON2bits.RCEN = 1;
    while (!SSPSTATbits.BF);
    uint8_t val = SSPBUF;
    // send ACK (0) or NACK (1)
    SSPCON2bits.ACKDT = (send_ack ? 0 : 1);
    SSPCON2bits.ACKEN = 1;
    while (SSPCON2bits.ACKEN);
    return val;
}

void RTC_Init(void) {
    I2C_Init();
    __delay_ms(50);
}

void RTC_GetTime(rtc_time_t *time) {
    I2C_Start();
    I2C_Write(DS3231_WRITE);
    I2C_Write(0x00); // start at seconds register
    I2C_Stop();

    I2C_Start();
    I2C_Write(DS3231_READ);

    // Read sequence: seconds, minutes, hours, day, date, month, year
    time->seconds = bcd_to_dec(I2C_Read(1) & 0x7F);
    time->minutes = bcd_to_dec(I2C_Read(1) & 0x7F);
    time->hours   = bcd_to_dec(I2C_Read(1) & 0x3F);
    time->day     = bcd_to_dec(I2C_Read(1) & 0x07);
    time->date    = bcd_to_dec(I2C_Read(1) & 0x3F);
    time->month   = bcd_to_dec(I2C_Read(1) & 0x1F);
    time->year    = bcd_to_dec(I2C_Read(0) ); // last byte -> NACK
    I2C_Stop();
}

void RTC_SetTime(const rtc_time_t *time) {
    I2C_Start();
    I2C_Write(DS3231_WRITE);
    I2C_Write(0x00);
    I2C_Write(dec_to_bcd(time->seconds));
    I2C_Write(dec_to_bcd(time->minutes));
    I2C_Write(dec_to_bcd(time->hours));
    I2C_Write(dec_to_bcd(time->day));
    I2C_Write(dec_to_bcd(time->date));
    I2C_Write(dec_to_bcd(time->month));
    I2C_Write(dec_to_bcd(time->year));
    I2C_Stop();
}

void RTC_SetAlarm(uint8_t alarm_num, uint8_t hours, uint8_t minutes, uint8_t seconds) {
    uint8_t reg_addr = (alarm_num == 1) ? 0x07 : 0x0B;
    I2C_Start();
    I2C_Write(DS3231_WRITE);
    I2C_Write(reg_addr);
    I2C_Write(dec_to_bcd(seconds));
    I2C_Write(dec_to_bcd(minutes));
    I2C_Write(dec_to_bcd(hours));
    I2C_Stop();
}

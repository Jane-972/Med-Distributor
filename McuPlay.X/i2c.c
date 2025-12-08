#include "i2c.h"

void I2C_Init(void) {
    // Configure I2C pins (RC3=SCL, RC4=SDA)
    TRISC3 = 1;
    TRISC4 = 1;
    
    // Configure MSSP module for I2C Master mode
    SSPCON = 0b00101000;  // I2C Master mode
    SSPCON2 = 0;
    SSPADD = 49;          // 100kHz with 20MHz clock
    SSPSTAT = 0b10000000; // Slew rate control disabled
    
    // Small delay for I2C bus to stabilize
    __delay_ms(10);
}

void I2C_Wait(void) {
    unsigned int timeout = 10000;
    while (((SSPCON2 & 0x1F) || (SSPSTAT & 0x04)) && timeout--);
}

void I2C_Start(void) {
    I2C_Wait();
    SEN = 1;
    while(SEN);  // Wait for start condition to complete
}

void I2C_Stop(void) {
    I2C_Wait();
    PEN = 1;
    while(PEN);  // Wait for stop condition to complete
}

void I2C_Write(unsigned char data) {
    I2C_Wait();
    SSPBUF = data;
    while(SSPSTAT & 0x04);  // Wait for write to complete
}

unsigned char I2C_Read(unsigned char ack) {
    unsigned char temp;
    I2C_Wait();
    RCEN = 1;
    while(!BF);  // Wait for buffer full
    temp = SSPBUF;
    I2C_Wait();
    
    if (ack) {
        ACKDT = 0;  // ACK
    } else {
        ACKDT = 1;  // NACK
    }
    ACKEN = 1;
    while(ACKEN);  // Wait for ACK/NACK to complete
    
    return temp;
}
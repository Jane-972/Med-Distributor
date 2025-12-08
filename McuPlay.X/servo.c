#include "servo.h"
#include <xc.h>
#include <pic16f887.h>

#define NUM_SERVOS 4
//#define SERVO_MIN 50   
//#define SERVO_MAX 100 
//#define FRAME_PERIOD 1000

static volatile unsigned int servo_positions[NUM_SERVOS] = {SERVO_MIN, SERVO_MIN, SERVO_MIN, SERVO_MIN};
static volatile unsigned char frame_counter = 0;

static void SetupPins(void);
static void SetupTimer0(void);

void Servo_Init(void) {
    SetupPins();
    SetupTimer0();
}

void SetServoPosition(unsigned char servo, unsigned int position) {
    if (servo >= 1 && servo <= NUM_SERVOS) {
        if (position < SERVO_MIN) position = SERVO_MIN;
        if (position > SERVO_MAX) position = SERVO_MAX;
        servo_positions[servo - 1] = position;
    }
}

void Servo_Open(unsigned char servo) {
    SetServoPosition(servo, SERVO_MAX);
}

void Servo_Close(unsigned char servo) {
    SetServoPosition(servo, SERVO_MIN);
}

static void SetupPins(void) {
    TRISC2 = 0;
    TRISD5 = 0;
    TRISD6 = 0;
    TRISD7 = 0;

    RC2 = 0;
    RD5 = 0;
    RD6 = 0;
    RD7 = 0;

    ANSEL = 0x00;
    ANSELH = 0x00;
}

static void SetupTimer0(void) {
    OPTION_REG = 0x84;
    TMR0 = 100;
    INTCON = 0xA0;
}

void Servo_Update(void) {
    frame_counter++;
    if (frame_counter >= FRAME_PERIOD) {
        frame_counter = 0;
    }
    
    // Each servo turns ON at start of frame, OFF when counter reaches its position
    if (frame_counter == 0) {
        RC2 = 1;
        RD5 = 1;
        RD6 = 1;
        RD7 = 1;
    }
    
    if (frame_counter == servo_positions[0]) RC2 = 0;
    if (frame_counter == servo_positions[1]) RD5 = 0;
    if (frame_counter == servo_positions[2]) RD6 = 0;
    if (frame_counter == servo_positions[3]) RD7 = 0;
}
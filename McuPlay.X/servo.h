#ifndef SERVO_H
#define	SERVO_H

#include <xc.h>
#include "config.h"

#define SERVO_MIN 1
#define SERVO_MAX 2
#define FRAME_PERIOD 20

void Servo_Init(void);
void Servo_Open(unsigned char servo);
void Servo_Close(unsigned char servo);
void Servo_Update();

#endif	
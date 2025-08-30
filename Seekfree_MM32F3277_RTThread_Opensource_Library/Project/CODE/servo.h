/****************************************************
 * @File            fs_servo.h
 * @Author          FengShen
 * @Company         HBUT - LanDian
 * @GitHub          https://github.com/pomin-163
 ***************************************************/
#ifndef _SERVO_H_
#define _SERVO_H_
#include "headfile.h"

void servoInit();

void Direction_Set(double Duty);

void  Determine_Angle();
#endif

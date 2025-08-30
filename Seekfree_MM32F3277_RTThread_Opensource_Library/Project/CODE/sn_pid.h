#ifndef _PID_H
#define _PID_H
#include "headfile.h"

struct PID
{
    float Proportion;//PID参数
    float Integral;
    float Derivative;

    int NowError;//偏差
    int LastError;
    int PrevError;

    int BoostPwm;//PWM
    int Pwm;
};

struct IMU
{
    float Proportion;//PID参数
    float Integral;
    float Derivative;

    float NowError;//偏差
    float PrevError;

    float BoostPwm;//PWM
    float Pwm;
};

extern int Steering_PD(void);
extern int Motor_PID(void);

#endif
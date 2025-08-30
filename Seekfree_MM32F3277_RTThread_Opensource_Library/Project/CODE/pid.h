#ifndef _PID_H
#define _PID_H
#include "headfile.h"

#define KP 0
#define KI 1

typedef struct PID_Cam
{
    float SumError;
    int NowError;//Æ«²î
    int LastError;
    int PrevError;
    float Pwm;
}PID_Cam;

typedef struct PID_GPS
{
		float SumError;
	
    float NowError;//Æ«²î
    float PrevError;

    float BoostPwm;//PWM
    float Pwm;
}PID_GPS;
extern int Center_Deviation,Measure_Speed,Target_Speed,Gearshift;
extern float Target_Degree,Measure_Degree;
extern struct PID Steering,Motor,IMU;
float Cam_PI(void);
float GPS_PID(void);
float Degree_Judge(float a,float b);
#endif
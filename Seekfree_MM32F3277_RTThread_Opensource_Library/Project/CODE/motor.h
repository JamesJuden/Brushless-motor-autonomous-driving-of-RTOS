#ifndef _MOTOR_H_
#define _MOTOR_H_

#include "headfile.h"



#define MAX_DUTY			30				//最大占空比输出限制
#define PWM_TIM				TIM_2			//PWM定时器
#define PWM_CH1				TIM_2_CH1_A15	//PWM输出端口
#define DIR_CH1				C6				//电机方向输出端口
#define PWM_DUTY_MAX		10000
#define ENCODER1_TIM		TIM_3			//编码器定时器
#define ENCODER1_PLUS		TIM_3_ENC2_C07	//编码器计数端口
#define ENCODER1_DIR		G5				//编码器方向采值端口
extern int motor_start_flag;
extern int motor_stop_flag;

extern uint16 target_speed ;//目标速度
extern uint16 instant_speed ;//瞬时速度
extern void motor_init();
int Encoder_Read();
void Speed_Decision(int sta);
void Load_motor(int duty,int dir);
int GFP_abs(int p);
//void modechage(float Latitude[],float Longitude[],int a);
void motor_stop();
void motor_start();
void motor_uart_callback();
void slow_stop();
void slower_stop();
void slow_start();
void slow_load(int16 target,int delay,int dir);
#endif
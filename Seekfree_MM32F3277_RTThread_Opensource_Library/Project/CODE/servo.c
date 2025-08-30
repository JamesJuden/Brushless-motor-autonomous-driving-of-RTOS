/****************************************************
 * @File            fs_servo.c
 * @Author          FengShen
 * @Company         HBUT - LanDian
 * @GitHub          https://github.com/pomin-163
 ***************************************************/
#include "servo.h"

float Servo_Center_Mid = 28.5;//028;      29.5东92    32.5东81    26.5  东98
#define Steering_Max 31.5//       11     
#define Steering_Min 25.5//       13
////-------------------------------------------------------------------------------------------------------------------
////  @brief      舵机初始化
////  @param      pwmch       PWM通道号及引脚
////  @param      freq        PWM频率
////  @param      duty        PWM占空比
////  @return     void
////  Sample usage:           gtm_pwm_init(ATOM0_CH7_P02_7, 50, 1000);     //ATOM 0模块的通道7 使用P02_7引脚输出PWM  PWM频率50HZ  占空比百分之1000/GTM_ATOM0_PWM_DUTY_MAX*100
////							GTM_ATOM0_PWM_DUTY_MAX宏定义在zf_gtm_pwm.h  默认为10000
////---------------------------------------------------------------------------------------------------------------
void servoInit() 
{
	  if(Servo_Center_Mid < Steering_Min)Servo_Center_Mid = Steering_Min;//舵机角度限幅
    if(Servo_Center_Mid > Steering_Max)Servo_Center_Mid = Steering_Max;
	pwm_init(TIM_5, TIM_5_CH2_A01, 250, 10000/100*Servo_Center_Mid);
}
void Direction_Set(double Duty)
{
		Duty = Servo_Center_Mid-Duty;
    if(Duty < Steering_Min)Duty = Steering_Min;//舵机角度限幅
    if(Duty > Steering_Max)Duty = Steering_Max;
	pwm_duty_updata (TIM_5, TIM_5_CH2_A01, 10000/100*Duty);
}
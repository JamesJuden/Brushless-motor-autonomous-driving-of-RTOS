#include "pid.h"

extern int Center_Deviation,Measure_Speed,Target_Speed,Gearshift;

struct PID Steering,Motor,IMU;

int LastErr1,LastErr2,LastErr3;//存中线偏差
float PrevErr1,PrevErr2,PrevErr3;//存角度偏差

//-------------------------------------------------------------------------------------------------------------------
//  @brief      摄像头PD运算
//  @param      NULL
//  @return     void
//  @since      v1.0
//  Sample usage:
//  @note       Center
//-------------------------------------------------------------------------------------------------------------------
int Steering_PD(void)
{
    Steering.NowError = Center_Deviation;
    
//    if(Gearshift<2)
    Steering.Pwm = (int)(Steering.Proportion * Steering.NowError + 100 * Steering.Derivative * (Steering.NowError - Steering.LastError) + 0.5);
        //LCD_num_BC((Site_t){50,30},Steering.Pwm,3 ,RED,BLACK);//摄像头采集时间
//    else
//        Steering.Pwm = (int)(5 * Steering.NowError + 100 * Steering.Derivative * (Steering.NowError - Steering.LastError) + 0.5);//降低P
    Steering.LastError = LastErr3;
    LastErr3 = LastErr2;
    LastErr2 = LastErr1;
    LastErr1 = Steering.NowError;      
    return Steering.Pwm;
}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      电机_增量式PID运算
//  @param      NULL
//  @return     void
//  @since      v1.0
//  Sample usage:
//  @note       Target_Speed,Measure_Speed
//-------------------------------------------------------------------------------------------------------------------
int Motor_PID(void)
{
    Motor.NowError = Target_Speed - Measure_Speed;//计算此次偏差e[n]

    Motor.BoostPwm = (int)(Motor.Proportion * Motor.NowError - Motor.Integral * Motor.LastError + Motor.Derivative * Motor.PrevError + 0.5);//整定参数增量计算

    Motor.PrevError = Motor.LastError;//记录上上一次的偏差e[n-2]
    Motor.LastError = Motor.NowError;//记录上一次的偏差e[n-1]
    Motor.Pwm += Motor.BoostPwm;//累计增量

    if(Motor.Pwm>950)Motor.Pwm = 950;//100%占空比限幅
    if(Motor.Pwm<-950)Motor.Pwm = -950;

    return Motor.Pwm;
}


//-------------------------------------------------------------------------------------------------------------------
//  @brief      IMU-PD运算
//  @param      NULL
//  @return     void
//  @since      v1.0
//  Sample usage:
//  @note       Target_Speed,Measure_Speed
//-------------------------------------------------------------------------------------------------------------------
float IMU_PID(void)
{
	IMU.NowError = Target_Degree - Measure_Degree;
	
	IMU.Pwm = (int)(IMU.Proportion * IMU.NowError + 100 * IMU.Derivative * (IMU.NowError - IMU.PrevError) + 0.5);
	
	 IMU.PrevError = PrevErr3;
    PrevErr3 = PrevErr2;
    PrevErr2 = LastErr1;
    PrevErr1 = IMU.NowError;      
    return IMU.Pwm;
	
}




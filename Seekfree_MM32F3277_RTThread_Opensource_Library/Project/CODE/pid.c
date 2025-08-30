#include "pid.h"

int Center_Deviation,Measure_Speed,Target_Speed,Gearshift;
float Target_Degree,Measure_Degree;
PID_Cam Cam;
PID_GPS GPS;
int LastErr1,LastErr2,LastErr3;//存中线偏差
float PrevErr1,PrevErr2,PrevErr3;//存角度偏差
#define ABS(x) ((x > 0) ? x : -x)

//-------------------------------------------------------------------------------------------------------------------
//  @brief      摄像头PD运算
//  @param      NULL
//  @return     void
//  @since      v1.0
//  Sample usage:
//  @note       Center
//-------------------------------------------------------------------------------------------------------------------
float Cam_PI(void)
{
    Cam.NowError = Center_Deviation;
    Cam.SumError += Cam.NowError;
    Cam.Pwm = (float)(Direct_Cam[KP] * Cam.NowError + Direct_Cam[KI]*Cam.SumError);
    Cam.LastError = LastErr3;
    LastErr3 = LastErr2;
    LastErr2 = LastErr1;
    LastErr1 = Cam.NowError;      
    return Cam.Pwm;
}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      IMU-PD运算
//  @param      NULL
//  @return     void
//  @since      v1.0
//  Sample usage:
//  @note       Target_Speed,Measure_Speed
//-------------------------------------------------------------------------------------------------------------------
float GPS_PID(void)
{
	GPS.NowError = Degree_Judge(Target_Degree,Measure_Degree);
//	GPS.SumError +=	GPS.NowError;
	GPS.Pwm = (float)(Direct_GPS[KP] * GPS.NowError + Direct_GPS[KI]*(GPS.NowError-GPS.PrevError));
//  	printf("date:%f",GPS.SumError);
	 GPS.PrevError = PrevErr3;
    PrevErr3 = PrevErr2;
    PrevErr2 = PrevErr1;
    PrevErr1 = GPS.NowError;      
    return GPS.Pwm;
	
}

//-------------------------------------------------------------------------------------------------------------------
//  @brief      转向特殊判断运算
//  @param      NULL
//  @return     void
//  @since      v1.0
//  Sample usage:
//  @note       Target_Speed,Measure_Speed
//-------------------------------------------------------------------------------------------------------------------
float Degree_Judge(float a,float b)
{
	float temp,answer;
//	PID_Limit();
	temp = a-b;
	if(ABS(temp)>180)
	{
		if(temp>0)
		{
			answer = temp -360;
		}
		if(temp<0)
		{
			answer = temp +360;
		}
	}else
	{
		answer =temp;
	}
//	if(ABS(answer)>45.0f )
//	{
//		motor_start_flag = 0;
//		motor_stop_flag = 1;
//	}
	return answer;
	
}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      转向特殊判断运算
//  @param      NULL
//  @return     void
//  @since      v1.0
//  Sample usage:
////  @note         a,b待处理变量
////-------------------------------------------------------------------------------------------------------------------
//float Degree_Judge(float a,float b)
//{
//	float temp,answer;
////	PID_Limit();
//	if(ABS( a -  b)>180.0f)
//	{
//		temp = 360.0f - (a - b);
//		if(temp > 360.0f)
//		{
//			answer = (720.0f - temp);
//		}
//		if(temp <360.0f)
//		{
//			answer = -temp;
//		}
//	}
//	else{
//	answer = a - b;
//	}
//	return answer;
//}
//-------------------------------------------------------------------------------------------------------------------
//  @brief      PID入口滤波
//  @param      NULL
//  @return     void
//  @since      v1.0
//  Sample usage:
//  @note       Target_Speed,Measure_Speed
//-------------------------------------------------------------------------------------------------------------------
float Last_Target,Last_Measure;
int pid_falg=1;
void PID_Limit()
{
	if(pid_falg)
	{
	pid_falg = 0;
		Last_Target = Target_Degree;
		Last_Measure = Measure_Degree; 
	}
	if(ABS(Target_Degree)>360.0f||ABS(Target_Degree-Last_Target)>90.0f)
	{
		Target_Degree = Last_Target;
	}
	if(ABS(Measure_Degree)>360.0f||ABS(Measure_Degree -Last_Measure)>90.0f)
	{
		Measure_Degree = Last_Measure;
	}
		Last_Target = Target_Degree;
		Last_Measure = Measure_Degree;
	//rt_kprintf("d:%f\n",Target_Degree);		
	//	rt_kprintf("d:%f,%f\n",Measure_Degree,Target_Degree);		
}
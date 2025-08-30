/******************************************************************************
* 以下所有内容版权均属蓝电所有，未经允许不得用于商业用途,仅限蓝电内部传播
* @file		 四元数姿态融合
* @date		 2021.4.23
* @school    湖北工业大学
* @Software  MDK5 V5.32
* @author    田耕铭
* @version   V1.0
* @Target    CORE MM32SPIN2XPS
******************************************************************************/

#include "zf_systick.h"
#include "zf_uart.h"
#include "math.h"
#include "SEEKFREE_GPS_TAU1201.h"
#include <string.h>
#define Emeak 	0.00003f //测量误差
float		Eestk;
float  last_Latpoint,last_Lonpoint;//上次估计值
float  Now_Latpoint,Now_Lonpoint;
float  K_Latpoint,K_Lonpoint;
float Kk;


//GPS简易卡尔曼
//读值稳定
void kalman_gps_read()
{	
//	printf("enter");
	rt_enter_critical();
	int n=0;
	int gps_read_flag =0;
	while(n<20)
	{
	if(n == 0)//读一次置0
	{
		if(gps_tau1201_flag)//确定首次估计值
		{	
		gps_tau1201_flag = 0;
		gps_data_parse();//解析GPS数据
		last_Latpoint=gps_tau1201.longitude;
		last_Lonpoint =gps_tau1201.latitude;
		n++;
		}
	
		Eestk = 0.00001f;
	}
	else{
		if(gps_tau1201_flag)
		{	
			gps_tau1201_flag = 0;
			gps_data_parse();//解析GPS数据
			Now_Latpoint=gps_tau1201.longitude;
			Now_Lonpoint=gps_tau1201.latitude;
			n++;
			gps_read_flag =1;
		}
		if(gps_read_flag)
			Kk =Eestk/(Eestk +Emeak);
			K_Latpoint = last_Latpoint + Kk*(Now_Latpoint-last_Latpoint);//预估值
			K_Lonpoint = last_Lonpoint + Kk*(Now_Lonpoint-last_Lonpoint);//预估值
			Eestk = (1 - Kk)*Eestk;//更新估计误差
			last_Latpoint =Now_Latpoint;//更新上一次的值
			last_Lonpoint =Now_Lonpoint;
			gps_read_flag=0;
		}
		
	}
//	printf("%f",K_Latpoint);
	rt_exit_critical();
}
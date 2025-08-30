/******************************************************************************
* 以下所有内容版权均属蓝电所有，未经允许不得用于商业用途
* @file			 camera_RTT
* @date
* @school    湖北工业大学
* @Software  MDK5 V5.32
* @author    王居正
* @version   V1.0
* @Target    CORE MM32
* @introduction gps线程，用于处理给gps数据
******************************************************************************/
#include "gps_RTT.h"
#include <rthw.h>
#define THREAD_PRIORITY 1
#define THREAD_TIMESLICE 20
static char gps_stack[1024];
struct rt_thread gps_RT;
void gps_entry(void *parameter)
{
	
	while (1)
	{
		rt_enter_critical();
		find_point();	
		if(delay_start_flag||Ready_Flag)	
		{		
			date_hanlde();//数据处理			
		}
		
		rt_exit_critical();
		rt_thread_delay(4);
	}	//计算两点之间角度差值 
		
}




void gps_thread(void)
{	
	gps_init();
	imu_init();
	/* 创建线程1，名称是trol_RTT，入口是Camera_entry*/
	rt_thread_init(&gps_RT,
				   "gps_RT",
				   gps_entry,
				   RT_NULL,
				   &gps_stack[0],
				   sizeof(gps_stack),
				   THREAD_PRIORITY, THREAD_TIMESLICE);
	/* 如果获得线程控制块，启动这个线程 */
	rt_thread_startup(&gps_RT);
}
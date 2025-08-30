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
#include "imu_RTT.h"
#include <rthw.h>
#define THREAD_PRIORITY 2
#define THREAD_TIMESLICE 20
static char imu_stack[1024];
struct rt_thread imu_RT;

void imu_entry(void *parameter)
{
	
	while (1)
	{
		rt_enter_critical();
		Delta_Angle();//获取测量角
 	  rt_exit_critical();
	  rt_thread_delay(4);
	}
}



void imu_thread(void)
{	
	
//	beep_init();
	imu_init();
	/* 创建线程1，名称是trol_RTT，入口是Camera_entry*/
	rt_thread_init(&imu_RT,
				   "imu_RT",
				   imu_entry,
				   RT_NULL,
				   &imu_stack[0],
				   sizeof(imu_stack),
				   THREAD_PRIORITY, THREAD_TIMESLICE);
	/* 如果获得线程控制块，启动这个线程 */
	rt_thread_startup(&imu_RT);
}
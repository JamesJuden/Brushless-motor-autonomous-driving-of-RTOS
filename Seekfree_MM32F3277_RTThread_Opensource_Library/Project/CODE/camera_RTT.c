/******************************************************************************
* 以下所有内容版权均属蓝电所有，未经允许不得用于商业用途
* @file			 camera_RTT
* @date
* @school    湖北工业大学
* @Software  MDK5 V5.32
* @author    王居正
* @version   V1.0
* @Target    CORE MM32
* @introduction camera线程，用于显示处理后的图像
******************************************************************************/
#include "camera_RTT.h"
#include <rthw.h>
#define THREAD_PRIORITY 2
#define THREAD_TIMESLICE 20
static char camera_stack[1024];
struct rt_thread camera_RT;
void camera_entry(void *parameter)
{
	
	while (1)
	{
			if(mt9v03x_finish_flag)
		{
			// 清除摄像头采集完成标志位  如果不清除，则不会再次采集数据 
			mt9v03x_finish_flag = 0;
			// 提取部分使用的数据
      Get_Use_Image();
			 // 二值化 // 
      Get_Bin_Image(0);
      // 显示摄像头图像            
			if(Cam_Flag)
			{
				rt_enter_critical();
				ips200_displaybinimage032(Bin_Image[0],MT9V03X_W,MT9V03X_H);
				rt_exit_critical();
			}
			rt_thread_delay(4);
		}
	}
}

void camera_thread(void)
{	
	mt9v03x_init();
	/* 创建线程1，名称是trol_RTT，入口是Camera_entry*/
	rt_thread_init(&camera_RT,
				   "camera_RT",
				   camera_entry,
				   RT_NULL,
				   &camera_stack[0],
				   sizeof(camera_stack),
				   THREAD_PRIORITY, THREAD_TIMESLICE);
	/* 如果获得线程控制块，启动这个线程 */
	rt_thread_startup(&camera_RT);
}
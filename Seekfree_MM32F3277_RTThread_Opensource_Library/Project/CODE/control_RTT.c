/******************************************************************************
* 以下所有内容版权均属乾乾所有，未经允许不得用于商业用途
* @file			 adc_RTT
* @date
* @school    湖北工业大学
* @Software  MDK5 V5.32
* @author    hsq
* @version   V1.0
* @Target    CORE MM32
******************************************************************************/
#include "control_RTT.h"
#include <rthw.h>
#define THREAD_PRIORITY 0
#define THREAD_STACK_SIZE 1024
#define THREAD_TIMESLICE 100

float GPS_PWM;
bool test1;
static char control_stack[1024];
struct rt_thread control_RT;

void control_entry(void *parameter)
{
		while (1)
    {
      rt_enter_critical();
			motor_stop();
			motor_start();
			if(angle_finsh&&delay_start_flag&&must_angle!=0)//GPS读到30次值以后再来加载PID的值
			{
						GPS_PWM = GPS_PID()*0.375; //    8/3
				//	 printf("data:%f",GPS_PWM);
						Direction_Set(GPS_PWM);				 
			}
			rt_exit_critical();
			rt_thread_mdelay(4);
		}
}

void control_thread(void)
{
		float GPS_PWM;
		servoInit();
    motor_init();
    /* 创建线程1，名称是trol_RTT，入口是Camera_entry*/
    rt_thread_init(&control_RT,
                   "control_RT",
                   control_entry,
                   RT_NULL,
                   &control_stack[0],
                   sizeof(control_stack),
                   THREAD_PRIORITY, THREAD_TIMESLICE);
    /* 如果获得线程控制块，启动这个线程 */
    rt_thread_startup(&control_RT);
}

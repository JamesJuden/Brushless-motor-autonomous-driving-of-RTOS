/******************************************************************************
* 以下所有内容版权均属蓝电所有，未经允许不得用于商业用途,仅限蓝电内部传播
* @file			电机、编码器控制
* @date		 2021.2.24
* @school    湖北工业大学
* @Software  MDK5 V5.32
* @author    
* @version   V1.0
* @Target    CORE MM3277
******************************************************************************/
#include "motor.h"
int32   PWM_MAX=50;//pwm限幅
uint16 target_speed = 0;//目标速度
uint16 instant_speed = 0;//瞬时速度
uint16 up_delay;
uint16 down_delay;
int running=1;
//-----------------------------------------------------------------------------
// @brief  	电机、编码器初始化
// @param
// @return
// @author  
// Sample usage:
//-----------------------------------------------------------------------------
void motor_init()
{
	pwm_init(PWM_TIM, PWM_CH1, 1000, 0);					// PWM 通道1 初始化频率1KHz 占空比初始为0
	gpio_init(DIR_CH1, GPO, GPIO_HIGH, GPO_PUSH_PULL);		//初始化电机方向输出引脚			
	tim_counter_init(ENCODER1_TIM, ENCODER1_PLUS);			//初始化编码器采值引脚及定时器
	gpio_init(ENCODER1_DIR, GPI, GPIO_LOW, GPI_PULL_UP);	//初始化编码器方向端口
	
//	//无感电调控制
//	
//	//无感电调控制
//	pwm_init(PWM_TIM, PWM_CH1, 500, 7500);//初始化在最低油门以下
//	systick_delay_ms(100);//延时两秒
//	//*************解锁电调************************//
//	pwm_duty_updata(PWM_TIM, PWM_CH1,8000);//先拉高
//	systick_delay_ms(50);
//	pwm_duty_updata(PWM_TIM, PWM_CH1,7800);//再拉底 
//	systick_delay_ms(50);
//	//********************************************//
//	//范围在7800——8000之内不可变
//	pwm_duty_updata(PWM_TIM, PWM_CH1,7500);//归零等待开车	
//	systick_delay_ms(1000);
}
//-----------------------------------------------------------------------------
// @brief  	速度读取
// @param
// @return
// @author  田耕铭
// Sample usage:
//-----------------------------------------------------------------------------
int Encoder_Read()
{
    int value_1;
    value_1 =  tim_encoder_get_count(TIM_3);
    tim_encoder_rst(TIM_3);
		return value_1;
}
//-----------------------------------------------------------------------------
// @brief  	更新PWM占空比
// @param
// @return
// @author  田耕铭
// Sample usage:dir 1 正转  0 反转
//
//-----------------------------------------------------------------------------
void Load_motor(int duty,int dir)
{
	//if(duty > PWM_MAX)duty = PWM_MAX;//电机速度限幅
	pwm_duty_updata(PWM_TIM, PWM_CH1,10000/100*duty);
	gpio_set(DIR_CH1,dir);
}
//-----------------------------------------------------------------------------
// @brief  	绝对值函数
// @param
// @return
// @author  田耕铭
// Sample usage:
//
//-----------------------------------------------------------------------------
int GFP_abs(int p)
{
    int q;
    q=p>0?p:(-p);
    return q;
}
//-----------------------------------------------------------------------------
// @brief  	紧急停车
// @param
// @return
// @author  田耕铭
// Sample usage:放置于串口中断中
//
//-----------------------------------------------------------------------------
int motor_start_flag =0;
int motor_stop_flag =0;
int motor_start1 = 0;
void motor_uart_callback()
{ 
	uint8 dat;
	uart_query(UART_7, &dat);
	if('a'==dat)
	{
	motor_start_flag = 1;
	motor_stop_flag= 0;
	}
	if('b'==dat)
	{
	motor_start_flag = 0;
	motor_stop_flag = 1;
	}
}
void motor_stop()
{
	int i = 0;
	if(((motor_stop_flag)&&(motor_start_flag == 0))||(motor_finsh))
	{
//		pwm_duty_updata(PWM_TIM, PWM_CH1,7500);
//		do
//		{
//			i ++;
//			if(i == 100)
//			{
//			speed = speed - 1;
//			i = 0;
//			}
//			rt_thread_mdelay(500);
//			Load_motor(speed,0);
//		}while(speed > 0);
		slow_stop();
		delay_start_flag=0;
	}
}
void motor_start()
{

	if((gps_finsh_falg ==0)&&(delay_start_flag))
	{
//		pwm_duty_updata(PWM_TIM, PWM_CH1,7900);
//			Load_motor(target_speed,0);
		slow_load(target_speed,30,0);
//		if(running) 
//		{
////			rt_kprintf("car is running");
//			running=0;
//		//	systick_delay_ms(2000);//小车开车前进2米后开始才开始采集方位角 未来若有电机转速的返回值可以更改为编码器的值！！！！！
//		}
	}
}


void slow_stop()
{
 int16 i = 0;
	if(target_speed > 0)
	{
		for(i = target_speed;i--;i=0)
	{
		Load_motor(i,0);
		rt_thread_mdelay(3);
		target_speed -- ;
	}
	//Load_motor(0,0);
	}

}


//-----------------------------------------------------------------------------
// @brief  	pwm缓慢装载
// @param target 目标值
// @param	delay 变化时延
// @param dir 电机方向
// @return
// @author  王居正
// Sample usage:
//
//-----------------------------------------------------------------------------
void slow_load(int16 target,int delay,int dir)
{
	if(target > instant_speed)
	{
		instant_speed++;
		Load_motor(instant_speed,dir);
		rt_thread_mdelay(delay);
	}
	if(target < instant_speed)
	{
		instant_speed--;
		Load_motor(instant_speed,dir);
		rt_thread_mdelay(delay);
	}
	if(target == instant_speed)
	{
	 Load_motor(target,dir);
	}
}


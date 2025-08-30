#include "init.h"
#include "headfile.h"

#define read_flash 0
#define camera_mode 0
#define gps_mode 1



uint16 EXP_T = 450;//初始曝光时间
uint16 LIGHT = 450;//更改曝光时间
void System_Init()
{
	Read_GPS();
	Read_data();
	Menu_init();
	seekfree_wireless_init();
//-------线程初始化---------------------------
	control_thread();//所有控制
//-------拨码开关初始化-------------------------

gpio_init( D0,GPI, 1,	GPI_PULL_UP );   //拨码开关2确定调节的值
	
//---------运行模式	


		gps_thread();//处理GPS数据
}
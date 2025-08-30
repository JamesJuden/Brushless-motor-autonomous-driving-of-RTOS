/******************************************************************************
* 以下所有内容版权均属蓝电所有，未经允许不得用于商业用途,仅限蓝电内部传播
* @file		 陀螺仪滤波算法
* @date		 2021.4.23
* @school    湖北工业大学
* @Software  MDK5 V5.32
* @author    田耕铭
* @version   V1.0
* @Target    CORE MM32SPIN2XPS
******************************************************************************/
#include "imu.h"

struct STime		stcTime;
struct SAcc 		stcAcc;
struct SGyro 		stcGyro;
struct SAngle 	stcAngle;
struct SMag 		stcMag;
struct SDStatus stcDStatus;
struct SPress 	stcPress;
struct SLonLat 	stcLonLat;
struct SGPSV 		stcGPSV;
struct SQ       stcQ;


static unsigned char TxBuffer[256];
static unsigned char TxCounter=0;
static unsigned char count=0; 
float last_angle =0;
float now_angle =0;
float error_angle=0;

char ACCCALSW[5] = {0XFF,0XAA,0X01,0X01,0X00};//进入加速度校准模式
char SAVACALSW[5]= {0XFF,0XAA,0X00,0X00,0X00};//保存当前配置
//-----------------------------------------------------------------------------
// @brief  	IMU串口初始化
// @param
// @return
// @author  田耕铭
// Sample usage:
//-----------------------------------------------------------------------------
void imu_init()
{
	const uint8 set_open  [] = {0XFF,0XAA,0X69,0X88,0XB5};
	const uint8 acc_adjust[] = {0XFF,0XAA,0X01,0X01,0X00};
	const uint8 save_acc  [] = {0XFF,0XAA,0X00,0X00,0X00};
	uart_init(UART_5,115200,UART5_TX_A04,UART5_RX_A05);
	uart_putbuff(UART_5, (uint8 *)set_open, sizeof(set_open));//解锁IMU设置
	rt_thread_mdelay(100);
	uart_putbuff(UART_5, (uint8 *)acc_adjust, sizeof(acc_adjust));//imu加速度计校准
	rt_thread_mdelay(2000);
	uart_putbuff(UART_5, (uint8 *)save_acc, sizeof(save_acc));//保存
	rt_thread_mdelay(100);
	uart_rx_irq_gpsimu(UART_5, 1);
}

//-----------------------------------------------------------------------------
// @brief  	串口中断调用函数
// @param
// @return
// @author  田耕铭
// Sample usage:串口每收到一个数据，调用一次这个函数。
//-----------------------------------------------------------------------------
void CopeSerial2Data(unsigned char ucData)
{
	static unsigned char ucRxBuffer[250];
	static unsigned char ucRxCnt = 0;	
	
	ucRxBuffer[ucRxCnt++]=ucData;	//将收到的数据存入缓冲区中
	if (ucRxBuffer[0]!=0x55) //数据头不对，则重新开始寻找0x55数据头
	{
		ucRxCnt=0;
		return;
	}
	if (ucRxCnt<11) {return;}//数据不满11个，则返回
	else
	{
		switch(ucRxBuffer[1])//判断数据是哪种数据，然后将其拷贝到对应的结构体中，有些数据包需要通过上位机打开对应的输出后，才能接收到这个数据包的数据
		{
			case 0x50:	memcpy(&stcTime,&ucRxBuffer[2],8);break;//memcpy为编译器自带的内存拷贝函数，需引用"string.h"，将接收缓冲区的字符拷贝到数据结构体里面，从而实现数据的解析。
			case 0x51:	memcpy(&stcAcc,&ucRxBuffer[2],8);break;
			case 0x52:	memcpy(&stcGyro,&ucRxBuffer[2],8);break;
			case 0x53:	memcpy(&stcAngle,&ucRxBuffer[2],8);break;
			case 0x54:	memcpy(&stcMag,&ucRxBuffer[2],8);break;
			case 0x55:	memcpy(&stcDStatus,&ucRxBuffer[2],8);break;
			case 0x56:	memcpy(&stcPress,&ucRxBuffer[2],8);break;
			case 0x57:	memcpy(&stcLonLat,&ucRxBuffer[2],8);break;
			case 0x58:	memcpy(&stcGPSV,&ucRxBuffer[2],8);break;
			case 0x59:	memcpy(&stcQ,&ucRxBuffer[2],8);break;
		}
//		#if debugmode == 0
//		uart_putbuff(WIRELESS_UART,&ucRxBuffer[11],11);//数据上传至上位机
//		#endif
		ucRxCnt=0;//清空缓存区
	}
	//printf("yes2");
}
#define ABS(x) ((x > 0) ? x : -x)
//-----------------------------------------------------------------------------
// @brief  载入偏航角
// @param
// @return
// @author  田耕铭
// Sample usage:用六轴IMU拟合一个电子罗盘
//-----------------------------------------------------------------------------
void load_yaw()
{
	//GPS_Judge();
	
	Measure_Degree =must_angle + error_angle;//Measure_Degree
	if(Measure_Degree<0){Measure_Degree = Measure_Degree+360;}
	if(Measure_Degree>=360){Measure_Degree = Measure_Degree-360;}
	//angle_finsh = 1;
//	printf("d: %f,%f,%f\n", last_angle,	now_angle,error_angle);
	
}
int imu_load = 0;
//-----------------------------------------------------------------------------
// @brief  计算Δ角
// @param
// @return
// @author  田耕铭
// Sample usage:
//-----------------------------------------------------------------------------
void Delta_Angle()
{
		if(gps_start_falg)
		{
//			if(stcAngle.Angle[2]==0&&angle_falg==0)//imu自检
//			{
//				while(1);
//			}
			if(gps_get_falg == 0)
			{
				last_angle =(float)stcAngle.Angle[2]/32768*180;
				if(last_angle!=0 )imu_load=1;
				if(last_angle<0)last_angle = 360 +last_angle ;//转换角度范围 -180-180<->0-360
				last_angle  = 360-last_angle;
			}
			if(imu_load)
			{
				now_angle =(float)stcAngle.Angle[2]/32768*180;
				if(now_angle<0)now_angle =360 +now_angle;
				now_angle   = 360-now_angle;
			}
			error_angle = now_angle - last_angle;
			if(error_angle<0)error_angle = error_angle +360;
			//printf(" now_angle  is  %f,%f,%f\n",now_angle,last_angle,error_angle);
			
		}
}
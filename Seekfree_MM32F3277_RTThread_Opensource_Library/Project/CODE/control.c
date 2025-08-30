/******************************************************************************
* 以下所有内容版权均属蓝电所有，未经允许不得用于商业用途,仅限蓝电内部传播
* @file		控制代码集合
* @date		 2021.2.24
* @school    湖北工业大学
* @Software  MDK5 V5.32
* @author    田耕铭&&王居正
* @version   V1.0
* @Target    CORE MM3277
******************************************************************************/

#include "control.h"

//参数------------------------------------
float Direct_GPS[2] = {0, 0}; // GPS转向环PI
float Direct_Cam[2] = {0, 0};    //摄像头转向环PI


//纬度操场标定
float Latpoint1[Max]={};
//经度操场标定
float Lonpoint1[Max]={};
//转换标定点
float Latpoint2[Max]={};
float Lonpoint2[Max]={};
float	all_distance1[Max];
float	all_distance2[Max];
float Longitude,Latitude;
int time_=0;//定位次数
int sets = 1;//标定次数
int k;//锁定起始点标志位
int Set_Mode = 0;//标点模式
int Set_Flag = 0;//标点标志位
int flag_gps_init=1;
float tarlon;
float tarlat;
int over_point_flag=1;
float gps_angle;
int gps_get_falg=0;
int	gps_start_falg = 0;

int car_speed=0;
int angle_falg = 0;
int gps_finsh_falg = 0;
int motor_finsh = 0 ;
float last_gps_angle,now_gps_angle;
int gps_date_falg =0;
float must_angle;
int angle_finsh = 0;
int stop_flag=0;
int circle_flag =0;
#define trust 0.5//trust的值越大越相信GPS回传的值
#define ABS(x) ((x > 0) ? x : -x)

//-----------------------------------------------------------------------------
// @brief  	数据处理
// @param  	无 	
// @author  田耕铭
// Sample usage:
//-----------------------------------------------------------------------------
void date_hanlde()
{	car_speed +=Encoder_Read();
//		printf("date:%d\n",car_speed); 
		if (  car_speed >3795*3)//每前进一米编码器增加3795
		{
			angle_falg =1;
		}
	if(angle_falg ==1)
	{
		if(gps_tau1201_flag)
		{	
			gps_tau1201_flag = 0;
			gps_data_parse();//解析GPS数据
			Longitude = gps_tau1201.longitude;
			Latitude  = gps_tau1201.latitude;
			gps_angle = gps_tau1201.direction;
		
			if(gps_start_falg  == 0)
			{
				last_gps_angle = gps_angle;
				must_angle =gps_angle;
				gps_get_falg=0;
				//angle_finsh =1;
			}
			now_gps_angle = gps_angle;
				if(last_gps_angle != now_gps_angle)
				{
					 gps_date_falg ++ ;
					if( gps_date_falg  ==1)//gps回传的角度每时隔5秒更新一次
					{
						gps_get_falg=0;
						gps_date_falg =0;
						if((ABS(Measure_Degree-now_gps_angle))>180&&(Measure_Degree!=0)&&((Measure_Degree>=300)||(now_gps_angle>=300)))//当Measure_Degree不为零并且测量角度和回传的gps角度大于180进行角度转换
						{
								if(Measure_Degree>now_gps_angle)
								{
									now_gps_angle = now_gps_angle+360.0f;
								}else if(now_gps_angle>Measure_Degree)
								{
									Measure_Degree = Measure_Degree+360.0f;
								}
						}
						if(Measure_Degree!=0)	{must_angle =	trust*now_gps_angle+(1-trust)*Measure_Degree;	}	//对回传的角度进行加权计算
						else if(Measure_Degree==0){must_angle = now_gps_angle;}
						if(must_angle>=360)//防止回传角度大于360
						{
							must_angle = must_angle -  360;
						}
							must_angle =	now_gps_angle;
					}
					last_gps_angle = now_gps_angle;
				}else if(gps_start_falg  != 0)
				{
					gps_get_falg=1;
				}
				gps_start_falg = 1;
		}


	if(Longitude !=0)
	{
		if(((get_two_points_distance(Latitude,Longitude,Latpoint2[time_],Lonpoint2[time_])>1000.0f)||(get_two_points_distance(Latitude,Longitude,Latpoint2[time_],Lonpoint2[time_])<10.0f)))//判断当前坐标是否与标定点坐标距离是否小于1（4.2+0.5+0.5）
		{
			tarlon = Lonpoint2[time_];
			tarlat = Latpoint2[time_];
			time_++;
//			if(circle_flag&&(get_two_points_distance(Latitude,Longitude,Latpoint2[3],Lonpoint2[3])<10.0f))
//			{
//				stop_flag = 1;
//			}
		if(time_ == 5)
		{
		stop_flag++;
		}			
			
		}
		if(time_==Max-1)//车子目标点为最后一个点时，行驶超过
		{
			time_ =0;
//			if(time_ == 4) stop_flag++;
//			circle_flag =1;	
		}
		
	if(stop_flag == 2)
		{ 
				gps_finsh_falg =1;
				angle_falg = 0;
				motor_start_flag = 0;
				motor_stop_flag = 1;	
		}
			
		if(angle_falg)//GPS读到30次值以后再来处理IMU的值
		{
			Target_Degree=get_two_points_azimuth(Latitude,Longitude,Latpoint2[time_],Lonpoint2[time_]);//计算目标点和当前坐标的夹角
			Delta_Angle();//计算IMU在两个GPS信号之间的变化值
			load_yaw();//载入yaw角数据Latpoint2[time_],Lonpoint2[time_]
			angle_finsh =1;
			//printf("d:%f,%f,%f\n",Target_Degree,Measure_Degree ,must_angle ,error_angle);
	}
	}
}
}
float start_angle;
//-----------------------------------------------------------------------------
// @brief  	寻找起点
// @param  	无 	
// @author  田耕铭
// Sample usage:
//-----------------------------------------------------------------------------
void find_point()
{	
		while(over_point_flag == 1)
		{
				if(gps_tau1201_flag)
			{	
				gps_tau1201_flag = 0;
				gps_data_parse();    //开始解析数据
				Longitude=gps_tau1201.longitude;
				Latitude =gps_tau1201.latitude;
				if(Longitude!=0)
				{
					get_all_distance();//获取所有标定点相对于操场的距离
					BInsertSort(all_distance1,Max);//排序并找到最小
					Switch_point();//坐标转换
					over_point_flag =0;
					gps_start_falg = 0;
				}
			}
		}
}

//-----------------------------------------------------------------------------
// @brief  	标定120点
// @param  	无 	
// @author  王居正
// Sample usage:
//-----------------------------------------------------------------------------
void set_120point()
{
	static int i = 0;
	if(Set_Mode&&Set_Flag)
		{	  
//			printf("Enter1");			
			Set_Flag = 0;
			kalman_gps_read();
			Latpoint1[i]=K_Latpoint;
			Lonpoint1[i]=K_Lonpoint;
//			printf("  KLatpoint is %f\n",Latpoint1[i]);
//			printf("  KLonpoint is %f\n",Lonpoint1[i]);
			i ++;
			sets = i;
		}
}
//-----------------------------------------------------------------------------
// @brief   功能函数集合
// @param
// @param
// @return
// @author  田耕铭
// Sample usage:
//-----------------------------------------------------------------------------
//获取所有点的距离
void get_all_distance()
{
	int i;
	for(i=0;i<Max;i++)
	{
		all_distance1[i]=get_two_points_distance(Latitude,Longitude,Latpoint1[i],Lonpoint1[i]);
//printf("all_distance1[%d] is %f,  Latitude is %f,Longitude is %f,Latpoint1[%d] is %f,Lonpoint1[%d] is %f"
//		,i,all_distance1[i],Latitude,Longitude,i,Latpoint1[i],i,Lonpoint1[i]);
	}
	for(i=0;i<Max;i++)
	{
	all_distance2[i]=all_distance1[i];
	}
}

//折半插入排序并锁定起始点
void BInsertSort(float num[],int N)
{
	int i,j,low,high,mid;
	float key;
	for(i=1;i<N;i++)
	{
		key=num[i];
		low=0;
		high=i-1;
		while(low<=high)//折半查找
		{
			mid=(low+high)/2;
			if(num[mid]>=key)
				high=mid-1;//如果大于key值，则查找范围缩小到左子序列
			else
				low=mid+1;//如果小于key值，则查找范围缩小到右子序列
		}
		for(j=i-1;j>=high+1;j--)
			num[j+1]=num[j];//将high之后的数据整体后移
		num[high+1]=key;//将key值插入该位置
	}
	for(i=0;i<Max;i++)//锁定起始点
	{
		if(all_distance1[0] == all_distance2[i])
		{
			k=i;
			k = k + 1;
		//	printf("a is %f b is %f",all_distance1[0],all_distance2[i]);
			//printf("%d",k);
			return;
		}
	}	
}
//标定点位置转化
void Switch_point()
{
	int i;
	#if Mode == 0
	for(i=0;i<Max;i++)
	{
	
		if(k<Max)
		{
			Latpoint2[i]=Latpoint1[k+1];
			Lonpoint2[i]=Lonpoint1[k+1];
		}else{
		k=0;
		Latpoint2[i]=Latpoint1[k];
		Lonpoint2[i]=Lonpoint1[k];
		}
		k++;
}
#elif Mode == 1
	for(i=0;i<Max;i++)
	{
	
		if(k>=i)
		{
			Latpoint2[i]=Latpoint1[k-i];
			Lonpoint2[i]=Lonpoint1[k-i];
		}else{
		Latpoint2[i]=Latpoint1[i];
		Lonpoint2[i]=Lonpoint1[i];
		}
		k++;
	}
#endif
}

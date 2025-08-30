#ifndef _CONTROL_H_
#define _CONTROL_H_

#include "headfile.h"

#define clockwise    0
#define anticlockwise		     1
#define Mode clockwise

#define Max 120  //采集点样本大小  
//采点要逆时针采！！！！！

#define debug 0
#define run		1
#define debugmode debug
//纬度操场标定
extern float Latpoint1[Max];
//经度操场标定
extern float Lonpoint1[Max];
//转换标定点
extern float Latpoint2[Max];
extern float Lonpoint2[Max];
extern float all_distance1[Max];
extern float all_distance2[Max];
extern float Longitude,Latitude;
//定位次数
extern int time_;
//标定次数
extern int sets;
//PID参数
extern float Direct_GPS[2];    // GPS转向环PID
extern float Direct_Cam[2]; //摄像头转向环PID
extern int Set_Mode;//标点模式
extern int Set_Flag;//标点标志位
extern int	gps_start_falg;
extern int motor_finsh;
extern int angle_finsh;


extern float start_angle;
extern float tarlon;
extern float tarlat;
extern float must_angle;
//-----------------------------------------------------------------------------
void date_hanlde();

void get_all_distance(void);
void set_120point(void);
void BInsertSort(float num[],int N);
void find_point();
void Switch_point();

extern int flag_gps_init;
extern float gps_angle;
extern int gps_get_falg;
//extern int imu_start_falg;
extern int angle_falg;
extern int gps_finsh_falg;
#endif
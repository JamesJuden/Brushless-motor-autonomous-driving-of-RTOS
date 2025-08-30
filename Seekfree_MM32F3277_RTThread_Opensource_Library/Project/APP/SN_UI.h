#ifndef _SN_UI_H_
#define _SN_UI_H_

#include "headfile.h"
#define UI_Rgb(R, G, B) ((uint16)(((R << 8) & 0xF800) | ((G << 3) & 0x07E0) | ((B>>3) & 0x001f)))

// UI颜色API
#define BG_DefaultColor  UI_Rgb(27, 30, 31)     // 默认底色
#define STR_DefaultColor UI_Rgb(48, 83, 111)    // 默认字体颜色
#define BG_SelectColor   UI_Rgb(255, 204, 204)  // 选中底色
#define PEN_SelectColor  UI_Rgb(255, 41, 54)    // 选中字体颜色
extern uint8 Cam_Flag;


typedef struct _MENU{
	uint8 click;             //是否支持连按
	int16 x0;
	int16 y0;
	unsigned char *str;      //菜单字符串数组
	float  *param;  //参数
	uint16 *value;           //变量
	float *location;  //gps位置
	void (*MENU_FUN)();		   //某一功能函数
	void(*Run)();					   //右键即运行的函数
	struct _MENU *NEXT;      //下级菜单
	struct _MENU *PREV;      //上级菜单
	uint16 win_size;         //所在窗口组件数
}_MENU;


//主标题
extern char title[];
//一级菜单
extern struct _MENU Main_Menu[];
//二级菜单
extern _MENU GPS_Menu[];
extern _MENU PID_Menu[];
extern _MENU RUN_Menu[];
extern _MENU Ready_Menu[];

//三级菜单
extern _MENU Cam_PID_Menu[];
extern _MENU GPS_PID_Menu[];
extern _MENU GPS_Set_Menu[];
extern _MENU GPS_View_Menu[];
extern _MENU GPS_MAP_Menu[];



//当前和上一级
extern struct _MENU *Cur_Item;
extern struct _MENU *Prev_Item;

extern int ListCount;
extern int MAX_ListCount;
extern float seted;
extern int delay_start_flag;
extern int MAP_Flash;
extern int Ready_Flag;
 
void Menu_init();
// flash读取与存储API
void Read_data();
void Read_n();
void Save_n();
void Save_GPS();
void Read_GPS();

// UI内部加载API
void Menu_Load(_MENU * Obj, int16 BG_color,int16 PEN_color);
void Menu_LoadWin(_MENU * Win, int16 size);
void Menu_Loadvalue(_MENU * Obj, int16 BG_color);
void GPS_Write();
void GPS_View();
void MAP_Load();
void MAP_Mode();
void Point_Load();

void DeadytoRun();
#endif




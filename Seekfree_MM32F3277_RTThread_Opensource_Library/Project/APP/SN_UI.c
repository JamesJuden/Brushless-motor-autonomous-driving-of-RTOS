#include "SN_UI.h"
#include <rthw.h>

int ListCount = 0;
int MAX_ListCount;
float seted = 0;

uint16 Par_n = 1;
int delay_start_flag = 0;

char title[] = "Stance Nation";

struct _MENU *Cur_Item = Main_Menu;
struct _MENU *Prev_Item = NULL;



int gps_num = 1;

int MAP_Flag = 0;
int MAP_Flash = 0;
int Ready_Flag = 0;

float lon_view;
float lat_view;

void Enter()
{
//	printf("ENTER");
	Set_Mode = 1;
}

void delay_run()
{
	rt_thread_mdelay(5000);
	delay_start_flag = 1;
}

void ReadytoRun()
{
	Ready_Flag = 1;
}


//任务函数右键即可运行，通常没有下级菜单          运行函数为选择某一功能后运行的函数
struct _MENU Main_Menu[] = {
//|连按|  |横|  |纵|  |名称|    |参数|  |变量|   |位置信息|  |任务函数| |运行函数|   |下级菜单|     |上级菜单|  |项目数| 
	{1,      0,    32,   "GPS",     NULL,   NULL,    NULL,       NULL,       NULL,      GPS_Menu,      NULL,             3},
	{1,      0,    64,   "PID",     NULL,   NULL,    NULL,       NULL,       Read_data,  PID_Menu,      NULL,             3},
	{1,      0,   96,   "Ready", NULL,   NULL,    NULL,      NULL,         ReadytoRun,       Ready_Menu,      NULL,             3},
};




struct _MENU GPS_Menu[] = {
//|连按|  |横|  |纵|  |名称|    |参数|  |变量| |位置信息|  |任务函数| |运行函数|  |下级菜单|     |上级菜单|  |项目数|   // longitude---经度        latitude--纬度
	{1,     0,    32,   "GPS_Set",    NULL, NULL,NULL, NULL,       Enter,     GPS_Set_Menu  ,  Main_Menu,              3},
	{1,     0,    64,   "GPS_View",   NULL, NULL,NULL,  NULL,       NULL,       GPS_View_Menu, Main_Menu,              3},
	{1,     0,    96,   "MAP_View",   NULL, NULL,NULL,  MAP_Mode,       NULL,       GPS_MAP_Menu, Main_Menu,               3},
	
	
};

struct _MENU GPS_Set_Menu[] = {
//|连按|  |横|  |纵|  |名称|    |参数|  |变量| |位置信息|  |任务函数| |运行函数|  |下级菜单|     |上级菜单|  |项目数|   // longitude---经度        latitude--纬度
	
	{1,     0,   32,   "Sure",    NULL,   NULL, NULL, NULL,       set_120point,       NULL,         GPS_Menu,       5},
	{0,     0,   64,   "Save",    NULL,   NULL, NULL, NULL,       Save_GPS,       NULL,         GPS_Menu,       5},
	{1,     0,   96,   "Now_Lon",    NULL, NULL,&K_Lonpoint, NULL,       NULL,       NULL,         GPS_Menu,       5},
	{1,     0,   160,   "Now_Lat",   NULL, NULL,&K_Latpoint,  NULL,       NULL,       NULL,         GPS_Menu,       5},
	{0,     0,   224,   "For",      NULL,&sets,  NULL,  NULL,       NULL,       NULL,         GPS_Menu,       5},
	
};

struct _MENU GPS_View_Menu[] = {
//|连按|  |横|  |纵|  |名称|    |参数|  |变量| |位置信息|  |任务函数| |运行函数|  |下级菜单|     |上级菜单|  |项目数|   // longitude---经度        latitude--纬度
	{0,     0,    32,   "Check",    NULL, &gps_num,NULL, GPS_View,       NULL,       NULL,         GPS_Menu,       3},
	{0,     0,    64,   "Lon",   NULL, NULL,&lon_view,  NULL,       NULL,       NULL,         GPS_Menu,       3},
	{0,     0,    128,   "Lat",      NULL, NULL, &lat_view,  NULL,       NULL,       NULL,         GPS_Menu,       3},

	
};

struct _MENU Ready_Menu[] = {
//|连按|  |横|  |纵|  |名称|    |参数|  |变量| |位置信息|  |任务函数| |运行函数|  |下级菜单|     |上级菜单|  |项目数|   // longitude---经度        latitude--纬度
	 
	{1,     0,    288,  "DealyRun",    	 NULL,&target_speed, NULL,   MAP_Mode,      delay_run,       GPS_MAP_Menu,         GPS_Menu,       1},
};

struct _MENU GPS_MAP_Menu[] = {
//|连按|  |横|  |纵|  |名称|    |参数|  |变量| |位置信息|  |任务函数| |运行函数|  |下级菜单|     |上级菜单|  |项目数|   // longitude---经度        latitude--纬度
{1,     0,    288,  "duty",    	 NULL,&target_speed, NULL,   MAP_Mode,      NULL,       NULL,         Ready_Menu,       1},
};


struct _MENU PID_Menu[] = {
//|连按|  |横|  |纵|  |名称|    |参数|  |变量| |位置信息|  |任务函数| |运行函数|  |下级菜单|     |上级菜单|  |项目数| 
	{1,     0,    32,  "Cam_PID", NULL,   NULL,  NULL, NULL,      NULL,       Cam_PID_Menu,  Main_Menu,       3},
	{1,     0,    64,  "GPS_PID", NULL,   NULL,  NULL, NULL,      NULL,       GPS_PID_Menu,  Main_Menu,       3},
	{0,     0,    96,  "Read", NULL,   &Par_n,  NULL, Read_n,      NULL,       NULL,  Main_Menu,       3},
};

struct _MENU RUN_Menu[] = {
//|连按|  |横|  |纵|  |名称|    |参数|  |变量| |位置信息|  |任务函数| |运行函数|  |下级菜单|     |上级菜单|  |项目数| 
	{1,     0,    32,   "Now_Lon", NULL,    NULL, &Longitude, NULL,       NULL,       NULL,         Main_Menu,       5},
	{1,     0,    96,   "Now_Lat",     NULL,NULL,&Latitude,   NULL,       NULL,       NULL,         Main_Menu,       5},
	{1,     0,    160,   "Tar_NUM",        NULL, &time_ ,NULL, NULL,       NULL,       NULL,         Main_Menu,       5},
	{1,     0,   192,   "Tar_Lat",    NULL, NULL, &tarlat,NULL,       NULL,       NULL,         Main_Menu,       5},
	{1,     0,   256,   "Tar_Lon",   NULL, NULL,&tarlon, NULL,       NULL,       NULL,         Main_Menu,       5},	
};

struct _MENU Cam_PID_Menu[] = {
//|连按|  |横|  |纵|  |名称|    |参数|  |变量| |位置信息|  |任务函数| |运行函数|  |下级菜单|     |上级菜单|  |项目数| 
  {0,     0,    32,  "KP",      &Direct_Cam[0],   NULL, NULL,  NULL,      NULL,         NULL,       Cam_PID_Menu,    3},
	{0,     0,    64,  "KI",      &Direct_Cam[1],   NULL,  NULL, NULL,      NULL,         NULL,       Cam_PID_Menu,    3},
	{0,     0,    96,  "Save",    NULL,             &Par_n,NULL,  NULL,Save_n,            NULL,       Cam_PID_Menu,    3},
};

struct _MENU GPS_PID_Menu[] = {
//|连按|  |横|  |纵|  |名称|    |参数|  |变量| |位置信息|  |任务函数| |运行函数|  |下级菜单|     |上级菜单|  |项目数| 
  {0,     0,    32,  "KP",      &Direct_GPS[0],   NULL, NULL,  NULL,      NULL,         NULL,       GPS_PID_Menu,    3},
	{0,     0,    64,  "KI",      &Direct_GPS[1],   NULL,  NULL, NULL,      NULL,         NULL,       GPS_PID_Menu,    3},
	{0,     0,    96,  "Save",    NULL,             &Par_n, NULL, NULL,Save_n,            NULL,       GPS_PID_Menu,    3},
};

void Menu_init()
{
    ips200_init();
    Menu_LoadWin(Cur_Item, 3);
    Menu_Load(&Cur_Item[ListCount], BG_SelectColor, PEN_SelectColor);
    button_thread();
}
//-----------------------------------------------------------------------------
// @brief   加载窗口
// @author  DRZZZ
// Sample usage:
//-----------------------------------------------------------------------------
void Menu_LoadWin(_MENU *Win, int16 size)
{
    uint8 i;
    if (!size)
        return; // 为空则不加载
    LCD_Fill(0, 32, 240, 320, BG_DefaultColor);
    for (i = 0; i < size; i++)
    {
        Menu_Load(&Win[i], BG_DefaultColor, STR_DefaultColor);
    }
		
}
//-----------------------------------------------------------------------------
// @brief   加载组件 (UI 实现效果的核心 (有关屏幕的接口可以自定义))
// @author  DRZZZ
// Sample usage:
//-----------------------------------------------------------------------------
void Menu_Load(_MENU *Obj, int16 BG_color, int16 PEN_color)
{
    LCD_Fill(Obj->x0, Obj->y0, 240, Obj->y0 + 32, BG_color);
    if (Obj->str != 0)
        LCD_ShowString(Obj->x0, Obj->y0, Obj->str, PEN_color, BLACK, 32, 1);
    if (Obj->param != 0)
        lcd_showfloat(Obj->x0 + 120, Obj->y0, *Obj->param, 2, 3, 1);
    if (Obj->value != NULL)
        ips200_showint32(Obj->x0 + 120, Obj->y0, *Obj->value, 4, RED, 32, 1);
		
}


//-----------------------------------------------------------------------------
// @brief   加载变量
// @author  DRZZZ
// Sample usage:
//-----------------------------------------------------------------------------
void Menu_Loadvalue(_MENU *Obj, int16 BG_color)
{
    if (Obj->param != NULL)
        lcd_showfloat(Obj->x0 + 120, Obj->y0, *Obj->param, 3, 3, 0);
    if (Obj->value != NULL)
        ips200_showint32(Obj->x0 + 120, Obj->y0, *Obj->value, 4, RED, 32, 0);
		if(Obj->location != NULL)//加载GPS数据
			lcd_showfloat(Obj->x0+60 , Obj->y0+32, *Obj->location, 5, 6, 0);
}


//-----------------------------------------------------------------------------
// @brief   UI flash存储与读取
// @author  DRZZZ
// Sample usage:
//-----------------------------------------------------------------------------

//-----常规数据存储
#define MEM_SEC FLASH_SECTION_126
#define MEM_SEC_BACK FLASH_SECTION_127
#define MEM_PAGE FLASH_PAGE_3
#define BUFF_NUM1 50
#define BUFF_NUM2 256
//-----GPS数据存储
#define GPS_Lon_SEC FLASH_SECTION_125
#define GPS_Lat_SEC FLASH_SECTION_124
#define GPS_Lon_SEC_BACK FLASH_SECTION_123
#define GPS_Lat_SEC_BACK FLASH_SECTION_122



uint32 data_buffer[50];
uint32 back_buffer[50];
uint32 lon_buffer[256];
uint32 lat_buffer[256];


typedef struct memTypeDef
{
    uint32 *buff;
    int32 *valPoint;   // 数据指针
    uint32 valDefault; // 默认值
} memTypeDef;

typedef struct f_memTypeDef//float
{
    uint32 *buff;
    float *valPoint;   // 数据指针
    uint32 valDefault; // 默认值
} f_memTypeDef;

f_memTypeDef GPS_Lon_memlist[] = {
	{&lon_buffer[0],&Lonpoint1[0],-1},
	{&lon_buffer[1],&Lonpoint1[1],-1},
	{&lon_buffer[2],&Lonpoint1[2],-1},
	{&lon_buffer[3],&Lonpoint1[3],-1},
	{&lon_buffer[4],&Lonpoint1[4],-1},
	{&lon_buffer[5],&Lonpoint1[5],-1},
	{&lon_buffer[6],&Lonpoint1[6],-1},
	{&lon_buffer[7],&Lonpoint1[7],-1},
	{&lon_buffer[8],&Lonpoint1[8],-1},
	{&lon_buffer[9],&Lonpoint1[9],-1},
	{&lon_buffer[10],&Lonpoint1[10],-1},
	{&lon_buffer[11],&Lonpoint1[11],-1},
	{&lon_buffer[12],&Lonpoint1[12],-1},
	{&lon_buffer[13],&Lonpoint1[13],-1},
	{&lon_buffer[14],&Lonpoint1[14],-1},
	{&lon_buffer[15],&Lonpoint1[15],-1},
	{&lon_buffer[16],&Lonpoint1[16],-1},
	{&lon_buffer[17],&Lonpoint1[17],-1},
	{&lon_buffer[18],&Lonpoint1[18],-1},
	{&lon_buffer[19],&Lonpoint1[19],-1},
	{&lon_buffer[20],&Lonpoint1[20],-1},
	{&lon_buffer[21],&Lonpoint1[21],-1},
	{&lon_buffer[22],&Lonpoint1[22],-1},
	{&lon_buffer[23],&Lonpoint1[23],-1},
	{&lon_buffer[24],&Lonpoint1[24],-1},
	{&lon_buffer[25],&Lonpoint1[25],-1},
	{&lon_buffer[26],&Lonpoint1[26],-1},
	{&lon_buffer[27],&Lonpoint1[27],-1},
	{&lon_buffer[28],&Lonpoint1[28],-1},
	{&lon_buffer[29],&Lonpoint1[29],-1},
	{&lon_buffer[30],&Lonpoint1[30],-1},
	{&lon_buffer[31],&Lonpoint1[31],-1},
	{&lon_buffer[32],&Lonpoint1[32],-1},
	{&lon_buffer[33],&Lonpoint1[33],-1},
	{&lon_buffer[34],&Lonpoint1[34],-1},
	{&lon_buffer[35],&Lonpoint1[35],-1},
	{&lon_buffer[36],&Lonpoint1[36],-1},
	{&lon_buffer[37],&Lonpoint1[37],-1},
	{&lon_buffer[38],&Lonpoint1[38],-1},
	{&lon_buffer[39],&Lonpoint1[39],-1},
	{&lon_buffer[40],&Lonpoint1[40],-1},
	{&lon_buffer[41],&Lonpoint1[41],-1},
	{&lon_buffer[42],&Lonpoint1[42],-1},
	{&lon_buffer[43],&Lonpoint1[43],-1},
	{&lon_buffer[44],&Lonpoint1[44],-1},
	{&lon_buffer[45],&Lonpoint1[45],-1},
	{&lon_buffer[46],&Lonpoint1[46],-1},
	{&lon_buffer[47],&Lonpoint1[47],-1},
	{&lon_buffer[48],&Lonpoint1[48],-1},
	{&lon_buffer[49],&Lonpoint1[49],-1},
	{&lon_buffer[50],&Lonpoint1[50],-1},
	{&lon_buffer[51],&Lonpoint1[51],-1},
	{&lon_buffer[52],&Lonpoint1[52],-1},
	{&lon_buffer[53],&Lonpoint1[53],-1},
	{&lon_buffer[54],&Lonpoint1[54],-1},
	{&lon_buffer[55],&Lonpoint1[55],-1},
	{&lon_buffer[56],&Lonpoint1[56],-1},
	{&lon_buffer[57],&Lonpoint1[57],-1},
	{&lon_buffer[58],&Lonpoint1[58],-1},
	{&lon_buffer[59],&Lonpoint1[59],-1},
	{&lon_buffer[60],&Lonpoint1[60],-1},
	{&lon_buffer[61],&Lonpoint1[61],-1},
	{&lon_buffer[62],&Lonpoint1[62],-1},
	{&lon_buffer[63],&Lonpoint1[63],-1},
	{&lon_buffer[64],&Lonpoint1[64],-1},
	{&lon_buffer[65],&Lonpoint1[65],-1},
	{&lon_buffer[66],&Lonpoint1[66],-1},
	{&lon_buffer[67],&Lonpoint1[67],-1},
	{&lon_buffer[68],&Lonpoint1[68],-1},
	{&lon_buffer[69],&Lonpoint1[69],-1},
	{&lon_buffer[70],&Lonpoint1[70],-1},
	{&lon_buffer[71],&Lonpoint1[71],-1},
	{&lon_buffer[72],&Lonpoint1[72],-1},
	{&lon_buffer[73],&Lonpoint1[73],-1},
	{&lon_buffer[74],&Lonpoint1[74],-1},
	{&lon_buffer[75],&Lonpoint1[75],-1},
	{&lon_buffer[76],&Lonpoint1[76],-1},
	{&lon_buffer[77],&Lonpoint1[77],-1},
	{&lon_buffer[78],&Lonpoint1[78],-1},
	{&lon_buffer[79],&Lonpoint1[79],-1},
	{&lon_buffer[80],&Lonpoint1[80],-1},
	{&lon_buffer[81],&Lonpoint1[81],-1},
	{&lon_buffer[82],&Lonpoint1[82],-1},
	{&lon_buffer[83],&Lonpoint1[83],-1},
	{&lon_buffer[84],&Lonpoint1[84],-1},
	{&lon_buffer[85],&Lonpoint1[85],-1},
	{&lon_buffer[86],&Lonpoint1[86],-1},
	{&lon_buffer[87],&Lonpoint1[87],-1},
	{&lon_buffer[88],&Lonpoint1[88],-1},
	{&lon_buffer[89],&Lonpoint1[89],-1},
	{&lon_buffer[90],&Lonpoint1[90],-1},
	{&lon_buffer[91],&Lonpoint1[91],-1},
	{&lon_buffer[92],&Lonpoint1[92],-1},
	{&lon_buffer[93],&Lonpoint1[93],-1},
	{&lon_buffer[94],&Lonpoint1[94],-1},
	{&lon_buffer[95],&Lonpoint1[95],-1},
	{&lon_buffer[96],&Lonpoint1[96],-1},
	{&lon_buffer[97],&Lonpoint1[97],-1},
	{&lon_buffer[98],&Lonpoint1[98],-1},
	{&lon_buffer[99],&Lonpoint1[99],-1},
	{&lon_buffer[100],&Lonpoint1[100],-1},
	{&lon_buffer[101],&Lonpoint1[101],-1},
	{&lon_buffer[102],&Lonpoint1[102],-1},
	{&lon_buffer[103],&Lonpoint1[103],-1},
	{&lon_buffer[104],&Lonpoint1[104],-1},
	{&lon_buffer[105],&Lonpoint1[105],-1},
	{&lon_buffer[106],&Lonpoint1[106],-1},
	{&lon_buffer[107],&Lonpoint1[107],-1},
	{&lon_buffer[108],&Lonpoint1[108],-1},
	{&lon_buffer[109],&Lonpoint1[109],-1},
	{&lon_buffer[110],&Lonpoint1[110],-1},
	{&lon_buffer[111],&Lonpoint1[111],-1},
	{&lon_buffer[112],&Lonpoint1[112],-1},
	{&lon_buffer[113],&Lonpoint1[113],-1},
	{&lon_buffer[114],&Lonpoint1[114],-1},
	{&lon_buffer[115],&Lonpoint1[115],-1},
	{&lon_buffer[116],&Lonpoint1[116],-1},
	{&lon_buffer[117],&Lonpoint1[117],-1},
	{&lon_buffer[118],&Lonpoint1[118],-1},
	{&lon_buffer[119],&Lonpoint1[119],-1},
	
};


f_memTypeDef GPS_Lat_memlist[] = {
	{&lat_buffer[0],&Latpoint1[0],-1},
	{&lat_buffer[1],&Latpoint1[1],-1},
	{&lat_buffer[2],&Latpoint1[2],-1},
	{&lat_buffer[3],&Latpoint1[3],-1},
	{&lat_buffer[4],&Latpoint1[4],-1},
	{&lat_buffer[5],&Latpoint1[5],-1},
	{&lat_buffer[6],&Latpoint1[6],-1},
	{&lat_buffer[7],&Latpoint1[7],-1},
	{&lat_buffer[8],&Latpoint1[8],-1},
	{&lat_buffer[9],&Latpoint1[9],-1},
	{&lat_buffer[10],&Latpoint1[10],-1},
	{&lat_buffer[11],&Latpoint1[11],-1},
	{&lat_buffer[12],&Latpoint1[12],-1},
	{&lat_buffer[13],&Latpoint1[13],-1},
	{&lat_buffer[14],&Latpoint1[14],-1},
	{&lat_buffer[15],&Latpoint1[15],-1},
	{&lat_buffer[16],&Latpoint1[16],-1},
	{&lat_buffer[17],&Latpoint1[17],-1},
	{&lat_buffer[18],&Latpoint1[18],-1},
	{&lat_buffer[19],&Latpoint1[19],-1},
	{&lat_buffer[20],&Latpoint1[20],-1},
	{&lat_buffer[21],&Latpoint1[21],-1},
	{&lat_buffer[22],&Latpoint1[22],-1},
	{&lat_buffer[23],&Latpoint1[23],-1},
	{&lat_buffer[24],&Latpoint1[24],-1},
	{&lat_buffer[25],&Latpoint1[25],-1},
	{&lat_buffer[26],&Latpoint1[26],-1},
	{&lat_buffer[27],&Latpoint1[27],-1},
	{&lat_buffer[28],&Latpoint1[28],-1},
	{&lat_buffer[29],&Latpoint1[29],-1},
	{&lat_buffer[30],&Latpoint1[30],-1},
	{&lat_buffer[31],&Latpoint1[31],-1},
	{&lat_buffer[32],&Latpoint1[32],-1},
	{&lat_buffer[33],&Latpoint1[33],-1},
	{&lat_buffer[34],&Latpoint1[34],-1},
	{&lat_buffer[35],&Latpoint1[35],-1},
	{&lat_buffer[36],&Latpoint1[36],-1},
	{&lat_buffer[37],&Latpoint1[37],-1},
	{&lat_buffer[38],&Latpoint1[38],-1},
	{&lat_buffer[39],&Latpoint1[39],-1},
	{&lat_buffer[40],&Latpoint1[40],-1},
	{&lat_buffer[41],&Latpoint1[41],-1},
	{&lat_buffer[42],&Latpoint1[42],-1},
	{&lat_buffer[43],&Latpoint1[43],-1},
	{&lat_buffer[44],&Latpoint1[44],-1},
	{&lat_buffer[45],&Latpoint1[45],-1},
	{&lat_buffer[46],&Latpoint1[46],-1},
	{&lat_buffer[47],&Latpoint1[47],-1},
	{&lat_buffer[48],&Latpoint1[48],-1},
	{&lat_buffer[49],&Latpoint1[49],-1},
	{&lat_buffer[50],&Latpoint1[50],-1},
	{&lat_buffer[51],&Latpoint1[51],-1},
	{&lat_buffer[52],&Latpoint1[52],-1},
	{&lat_buffer[53],&Latpoint1[53],-1},
	{&lat_buffer[54],&Latpoint1[54],-1},
	{&lat_buffer[55],&Latpoint1[55],-1},
	{&lat_buffer[56],&Latpoint1[56],-1},
	{&lat_buffer[57],&Latpoint1[57],-1},
	{&lat_buffer[58],&Latpoint1[58],-1},
	{&lat_buffer[59],&Latpoint1[59],-1},
	{&lat_buffer[60],&Latpoint1[60],-1},
	{&lat_buffer[61],&Latpoint1[61],-1},
	{&lat_buffer[62],&Latpoint1[62],-1},
	{&lat_buffer[63],&Latpoint1[63],-1},
	{&lat_buffer[64],&Latpoint1[64],-1},
	{&lat_buffer[65],&Latpoint1[65],-1},
	{&lat_buffer[66],&Latpoint1[66],-1},
	{&lat_buffer[67],&Latpoint1[67],-1},
	{&lat_buffer[68],&Latpoint1[68],-1},
	{&lat_buffer[69],&Latpoint1[69],-1},
	{&lat_buffer[70],&Latpoint1[70],-1},
	{&lat_buffer[71],&Latpoint1[71],-1},
	{&lat_buffer[72],&Latpoint1[72],-1},
	{&lat_buffer[73],&Latpoint1[73],-1},
	{&lat_buffer[74],&Latpoint1[74],-1},
	{&lat_buffer[75],&Latpoint1[75],-1},
	{&lat_buffer[76],&Latpoint1[76],-1},
	{&lat_buffer[77],&Latpoint1[77],-1},
	{&lat_buffer[78],&Latpoint1[78],-1},
	{&lat_buffer[79],&Latpoint1[79],-1},
	{&lat_buffer[80],&Latpoint1[80],-1},
	{&lat_buffer[81],&Latpoint1[81],-1},
	{&lat_buffer[82],&Latpoint1[82],-1},
	{&lat_buffer[83],&Latpoint1[83],-1},
	{&lat_buffer[84],&Latpoint1[84],-1},
	{&lat_buffer[85],&Latpoint1[85],-1},
	{&lat_buffer[86],&Latpoint1[86],-1},
	{&lat_buffer[87],&Latpoint1[87],-1},
	{&lat_buffer[88],&Latpoint1[88],-1},
	{&lat_buffer[89],&Latpoint1[89],-1},
	{&lat_buffer[90],&Latpoint1[90],-1},
	{&lat_buffer[91],&Latpoint1[91],-1},
	{&lat_buffer[92],&Latpoint1[92],-1},
	{&lat_buffer[93],&Latpoint1[93],-1},
	{&lat_buffer[94],&Latpoint1[94],-1},
	{&lat_buffer[95],&Latpoint1[95],-1},
	{&lat_buffer[96],&Latpoint1[96],-1},
	{&lat_buffer[97],&Latpoint1[97],-1},
	{&lat_buffer[98],&Latpoint1[98],-1},
	{&lat_buffer[99],&Latpoint1[99],-1},
	{&lat_buffer[100],&Latpoint1[100],-1},
	{&lat_buffer[101],&Latpoint1[101],-1},
	{&lat_buffer[102],&Latpoint1[102],-1},
	{&lat_buffer[103],&Latpoint1[103],-1},
	{&lat_buffer[104],&Latpoint1[104],-1},
	{&lat_buffer[105],&Latpoint1[105],-1},
	{&lat_buffer[106],&Latpoint1[106],-1},
	{&lat_buffer[107],&Latpoint1[107],-1},
	{&lat_buffer[108],&Latpoint1[108],-1},
	{&lat_buffer[109],&Latpoint1[109],-1},
	{&lat_buffer[110],&Latpoint1[110],-1},
	{&lat_buffer[111],&Latpoint1[111],-1},
	{&lat_buffer[112],&Latpoint1[112],-1},
	{&lat_buffer[113],&Latpoint1[113],-1},
	{&lat_buffer[114],&Latpoint1[114],-1},
	{&lat_buffer[115],&Latpoint1[115],-1},
	{&lat_buffer[116],&Latpoint1[116],-1},
	{&lat_buffer[117],&Latpoint1[117],-1},
	{&lat_buffer[118],&Latpoint1[118],-1},
	{&lat_buffer[119],&Latpoint1[119],-1},
	
};



f_memTypeDef f_memList[] = {
    {&data_buffer[0], &Direct_Cam[0], 1},
		{&data_buffer[1], &Direct_Cam[1], 1},
		{&data_buffer[2], &Direct_GPS[0], 1},
		{&data_buffer[3], &Direct_GPS[1], 1},		
		{&data_buffer[4], &seted, 1},		
};

f_memTypeDef memList[] = {
    {&data_buffer[20], &Direct_Cam[0], 1},
		{&data_buffer[21], &Direct_Cam[1], 1},
		{&data_buffer[22], &Direct_GPS[0], 1},
		{&data_buffer[23], &Direct_GPS[1], 1},	
		{&data_buffer[24], &seted, 1},	
};

f_memTypeDef memBack1[] = {
    {&back_buffer[0], &Direct_Cam[0], 1},
		{&back_buffer[1], &Direct_Cam[1], 1},
		{&back_buffer[2], &Direct_GPS[0], 1},
		{&back_buffer[3], &Direct_GPS[1], 1},		
		{&data_buffer[4], &seted, 1},
};

f_memTypeDef memBack2[] = {
    {&back_buffer[10], &Direct_Cam[0], 1},
		{&back_buffer[11], &Direct_Cam[1], 1},
		{&back_buffer[12], &Direct_GPS[0], 1},
		{&back_buffer[13], &Direct_GPS[1], 1},	
		{&data_buffer[14], &seted, 1},		
};

#define MEM_NUM1 sizeof(f_memList) / sizeof(f_memTypeDef)
#define MEM_NUM2 sizeof(GPS_Lon_memlist) / sizeof(f_memTypeDef)
#define MEM_NUM3 sizeof(GPS_Lat_memlist) / sizeof(f_memTypeDef)
	
void memRead(uint8 Area_n)
{
    uint8 i = 0;
    flash_page_read(MEM_SEC, MEM_PAGE, data_buffer, BUFF_NUM1);
    flash_page_read(MEM_SEC_BACK, MEM_PAGE, back_buffer, BUFF_NUM1);
    for (i = 0; i < MEM_NUM1; i++)
    {
        switch (Area_n)
        {
        case 1:
            if (f_memList[i].valDefault == 1)
                *f_memList[i].valPoint = ((float)*f_memList[i].buff / 100);
            else
                *f_memList[i].valPoint = -((float)*f_memList[i].buff / 100);
            break;
        case 2:
            if (memBack1[i].valDefault == 1)
                *memBack1[i].valPoint = ((float)*memBack1[i].buff / 100);
            else
                *memBack1[i].valPoint = -((float)*memBack1[i].buff / 100);
            break;
        case 3:
            if (memBack2[i].valDefault == 1)
                *memBack2[i].valPoint = ((float)*memBack2[i].buff / 100);
            else
                *memBack2[i].valPoint = -((float)*memBack2[i].buff / 100);
            break;
        }
    }
}

void memSave(uint8 Area_n)
{
    uint8 i = 0;
    for (i = 0; i < MEM_NUM1; i++)
    {
        switch (Area_n)
        {
        case 1:
            *f_memList[i].buff = (uint32)(*f_memList[i].valPoint * 100);
            break;
        case 2:
            *memBack1[i].buff = (uint32)(*memBack1[i].valPoint * 100);
            break;
        case 3:
            *memBack2[i].buff = (uint32)(*memBack2[i].valPoint * 100);
            break;
        }
    }
    flash_page_program(MEM_SEC, MEM_PAGE, data_buffer, BUFF_NUM1);
    flash_page_program(MEM_SEC_BACK, MEM_PAGE, back_buffer, BUFF_NUM1);
}


void Read_data()
{
    memRead(1);
}

void Read_n()
{
    memRead(Par_n);
}

void Save_n()
{
    memSave(Par_n);
}

void Read_GPS()
{
	uint8 i = 0;
	flash_page_read(GPS_Lon_SEC, FLASH_PAGE_3, lon_buffer, BUFF_NUM2);
	flash_page_read(GPS_Lat_SEC, FLASH_PAGE_3, lat_buffer, BUFF_NUM2);
	for (i = 0; i < MEM_NUM2; i++)
	{
		if (GPS_Lat_memlist[i].valDefault == -1)
				*GPS_Lat_memlist[i].valPoint = ((float)*GPS_Lon_memlist[i].buff / 1000000);
		else
				*GPS_Lat_memlist[i].valPoint = -((float)*GPS_Lon_memlist[i].buff / 1000000);
		
		if (GPS_Lon_memlist[i].valDefault == -1)
				*GPS_Lon_memlist[i].valPoint = ((float)*GPS_Lat_memlist[i].buff / 1000000);
		else
				*GPS_Lon_memlist[i].valPoint = -((float)*GPS_Lat_memlist[i].buff / 1000000);
//		printf("Lonpoint1 %d is %f",i,Lonpoint1[i]);
//			printf("Latpoint1 %d is %f\n",i,Latpoint1[i]);
	}
}

void Save_GPS()
{
	uint8 i = 0;
	for (i = 0; i < MEM_NUM2; i++)
    {    
			*GPS_Lon_memlist[i].buff = (uint32)(*GPS_Lon_memlist[i].valPoint * 1000000);    
			*GPS_Lat_memlist[i].buff = (uint32)(*GPS_Lat_memlist[i].valPoint * 1000000); 
    }
		flash_page_program(GPS_Lon_SEC, FLASH_PAGE_3, lon_buffer, BUFF_NUM2);
    flash_page_program(GPS_Lat_SEC, FLASH_PAGE_3, lat_buffer, BUFF_NUM2);
}

void GPS_View()//从Flash里面读值
{ 
		
		flash_page_read(GPS_Lon_SEC, FLASH_PAGE_3, lon_buffer, BUFF_NUM2);
    flash_page_read(GPS_Lat_SEC, FLASH_PAGE_3, lat_buffer, BUFF_NUM2);
		if (GPS_Lon_memlist[(int)gps_num].valDefault == -1)
				lon_view = ((float)*GPS_Lon_memlist[(int)gps_num-1].buff / 1000000);
		else
				lon_view = -((float)*GPS_Lon_memlist[(int)gps_num-1].buff / 1000000);
		
		
		if (GPS_Lat_memlist[(int)gps_num].valDefault == -1)
				lat_view = ((float)*GPS_Lat_memlist[(int)gps_num-1].buff / 1000000);
		else
				lat_view = -((float)*GPS_Lat_memlist[(int)gps_num-1].buff / 1000000);
}



void MAP_Mode()
{
	if(MAP_Flag<2)
	{
		MAP_Load();
		MAP_Flash = 1;
	}
}



void MAP_Load()//240*320
{	
	int i = 0;
	int32 x = 0;
	int32 y = 0;
	for(i=1;i<=120;i++)
	{
		x = (*GPS_Lon_memlist[i].buff );
		x = x%10000;
		x = x/13;
		y = (*GPS_Lat_memlist[i].buff );
		y = y%10000;	
		y = y/13;
		ips200_drawpoint(x-160,y-192,BLUE);
		ips200_drawpoint(x-160-1,y-192,BLUE);
		ips200_drawpoint(x-160,y-192-1,BLUE);
		ips200_drawpoint(x-160+1,y-192,BLUE);
		ips200_drawpoint(x-160,y-192+1,BLUE);
	}
	MAP_Flag++;
	
}

void Point_Load()
{
	
	int32 a = 0;
	int32 b = 0;
	if(delay_start_flag==0){
	int m=1;
	while(m)
	{
		if(gps_tau1201_flag)
		{	
			gps_tau1201_flag = 0;
			gps_data_parse();//解析GPS数据
			Longitude = gps_tau1201.longitude;
			Latitude  = gps_tau1201.latitude;
			gps_angle = gps_tau1201.direction;
			m=0;
		}
	}
	}
	
	a = Latitude*1000000;
	a = a%10000;
	a = a/13;

	b = Longitude*1000000;
	b = b%10000;
	b = b/13;
	
	ips200_drawpoint(a-160,b-192,YELLOW);
	ips200_drawpoint(a-160+1,b-192,YELLOW);
	ips200_drawpoint(a-160,b-192+1,YELLOW);
	ips200_drawpoint(a-160-1,b-192,YELLOW);
	ips200_drawpoint(a-160,b-192-1,YELLOW);

}


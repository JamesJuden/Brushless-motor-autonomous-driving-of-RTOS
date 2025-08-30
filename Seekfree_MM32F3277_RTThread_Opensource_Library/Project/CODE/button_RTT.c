/******************************************************************************
* 以下所有内容版权均属戴润泽所有，未经允许不得用于商业用途
* @file
* @date
* @school    湖北工业大学
* @Software  MDK5 V5.32
* @author    戴润泽
* @version   V1.0
* @Target    CORE MM32SPIN2XPs
******************************************************************************/
#include "button_RTT.h"
#include <rthw.h>
#define THREAD_PRIORITY         0
#define THREAD_TIMESLICE        10

//开关状态变量
uint8 UP_status     = 1;
uint8 L_status      = 1;
uint8 R_status 	    = 1;
uint8 DOWN_status   = 1;
uint8 SELECT_status = 1;
//上一次开关状态变量
uint8 UP_last_status;
uint8 L_last_status;
uint8 R_last_status;
uint8 DOWN_last_status;
uint8 SELECT_last_status;
uint8  Select_flag = 0;     // 选中标识

int test;

_UI UI;//UI调参使用

static char button_stack[2048];
static struct rt_thread button_RT;
void button_entry(void *parameter)
{
	
	test = gpio_get(D0);
    LCD_Fill(0, 0, 240,32, BLACK);
    LCD_Fill(3, 3, 237,29, UI_Rgb(48, 83, 111));
    LCD_ShowString(54,3,title,UI_Rgb(255,102,102),BLACK,24,1);
    uint8 i = 0;
    //保存按键状态
    while(1)
    {
        UP_last_status     =     UP_status;
        L_last_status      =      L_status;
        R_last_status      =      R_status;
        DOWN_last_status   =   DOWN_status;
        SELECT_last_status = SELECT_status;
        //读取当前按键状态
        UP_status 	  = gpio_get(KEY_UP);
        L_status	  = gpio_get(KEY_L);
        R_status      = gpio_get(KEY_R);
        DOWN_status   = gpio_get(KEY_DOWN);
        SELECT_status = gpio_get(KEY_SELECT);
        for(i = 0; i < MAX_ListCount; i++) {
            if(Cur_Item[i].value != NULL)
                Menu_Loadvalue(&Cur_Item[i],BG_DefaultColor);
            if(Cur_Item[i].param != NULL)
                Menu_Loadvalue(&Cur_Item[i],BG_DefaultColor);
						if(Cur_Item[i].location != NULL)
							Menu_Loadvalue(&Cur_Item[i],BG_DefaultColor);
        }
        //检测到按键按下之后并放开 释放一次信号量
        if((UP_status && !UP_last_status ) || (!UP_status && !UP_last_status && Select_flag && Cur_Item[ListCount].click == 1)) {
            if(Select_flag) {
                if(Cur_Item[ListCount].param != NULL) {
                    if(gpio_get(D0) == 1) *(Cur_Item[ListCount].param) -= 1;
                    else	               *(Cur_Item[ListCount].param) -= 0.01;
                }
                if(Cur_Item[ListCount].value != NULL) {
                    if(gpio_get(D0) == 1) *(Cur_Item[ListCount].value) -= 1;
                    else				   *(Cur_Item[ListCount].value) -= 0.01;
                }
            }
            else {
                MAX_ListCount = (*Cur_Item).win_size;
                Menu_Load(&Cur_Item[ListCount],BG_DefaultColor,STR_DefaultColor);
                ListCount++;
                if(ListCount >= MAX_ListCount) ListCount = 0;
                Menu_Load(&Cur_Item[ListCount],BG_SelectColor,PEN_SelectColor);
            }
        }
        if((DOWN_status && !DOWN_last_status) || (!DOWN_status && !DOWN_last_status && Select_flag && Cur_Item[ListCount].click == 1)) {
            if(Select_flag) {
//						  	int pppp = gpio_get(F14);
                if(Cur_Item[ListCount].param != NULL) {
                    if(gpio_get(D0) == 1) *(Cur_Item[ListCount].param) += 1;
                    else	               *(Cur_Item[ListCount].param) += 0.01;
                }
                if(Cur_Item[ListCount].value != NULL) {
                    if(gpio_get(D0) == 1) *(Cur_Item[ListCount].value) += 1;
                    else				   *(Cur_Item[ListCount].value) += 0.01;
                }
            }
            else {
                MAX_ListCount = (*Cur_Item).win_size;
                Menu_Load(&Cur_Item[ListCount],BG_DefaultColor,STR_DefaultColor);
                ListCount--;
                if(ListCount == -1) ListCount = MAX_ListCount - 1;
                Menu_Load(&Cur_Item[ListCount],BG_SelectColor,PEN_SelectColor);
            }
        }
        if(L_status    && !L_last_status) {
					if(Set_Mode == 1)Set_Mode = 0;					
            if(Prev_Item != NULL) {
                LCD_Fill(0, 0, 240,32, BLACK);
                LCD_Fill(3, 3, 237,29, UI_Rgb(48, 83, 111));
                LCD_ShowString(54,3,title,UI_Rgb(255,102,102),BLACK,24,1);
                UI.camera   = 0;
                Select_flag = 0;
                Cur_Item = Prev_Item;  //设置上一级菜单为当前菜单
                Prev_Item = Cur_Item[ListCount].PREV;  //设置当前菜单的上一级菜单
                MAX_ListCount = (*Cur_Item).win_size;
                ListCount = 0;//重置子菜单项索引
                Menu_LoadWin(Cur_Item,MAX_ListCount);
                Menu_Load(&Cur_Item[ListCount],BG_SelectColor,PEN_SelectColor);

            }
        }
				
				
        if(R_status    && !R_last_status) {
					if(Set_Mode == 1){
						Set_Flag = 1;
					}
            if(Cur_Item[ListCount].Run != NULL) {
                Cur_Item[ListCount].Run();
            }
            if(Cur_Item[ListCount].NEXT != NULL) {
                Prev_Item = Cur_Item;//此级菜单变成了上一级菜单
                Cur_Item = Cur_Item[ListCount].NEXT;//将指向的下一级菜单设置为当前菜单
                MAX_ListCount = (*Cur_Item).win_size;
                ListCount = 0;//重置子菜单项索引
                Menu_LoadWin(Cur_Item,MAX_ListCount);
                Menu_Load(&Cur_Item[ListCount],BG_SelectColor,PEN_SelectColor);
								     if(Cur_Item[ListCount].MENU_FUN != NULL)
												Cur_Item[ListCount].MENU_FUN();
            }
        }
				
        if(SELECT_status && !SELECT_last_status) {
            if(Cur_Item[ListCount].param != NULL || Cur_Item[ListCount].value != NULL) {
                if(Select_flag == 1) Select_flag = 0;
                else                 Select_flag = 1;
            }

        }
				
				
				
				if(MAP_Flash == 1)
				{
					Point_Load();
				}
        rt_thread_mdelay(30);
    }

}

void button_thread(void)
{
    gpio_init(    KEY_UP, GPI, GPIO_HIGH, GPI_PULL_UP);          // 初始化为GPIO浮空输入 默认上拉高电平
    gpio_init(     KEY_L, GPI, GPIO_HIGH, GPI_PULL_UP);
    gpio_init(     KEY_R, GPI, GPIO_HIGH, GPI_PULL_UP);
    gpio_init(  KEY_DOWN, GPI, GPIO_HIGH, GPI_PULL_UP);
    gpio_init(KEY_SELECT, GPI, GPIO_HIGH, GPI_PULL_UP);

    rt_thread_init(&button_RT,
                   "button_RT",
                   button_entry,
                   RT_NULL,
                   &button_stack[0],
                   sizeof(button_stack),
                   THREAD_PRIORITY, THREAD_TIMESLICE);

    rt_thread_startup(&button_RT);
}

#ifndef _BUTTON_RTT_H
#define _BUTTON_RTT_H

#include "headfile.h"

typedef struct
{
    uint8 camera;				// 选择是否要在屏幕上显示相机信息，用于UI
} _UI ;
extern _UI UI;//UI调参使用

//#define KEY_UP       C12  // 定义主板上按键对应引脚
//#define KEY_L        C11  // 定义主板上按键对应引脚
//#define KEY_R        D3  // 定义主板上按键对应引脚
//#define KEY_DOWN     D2  // 定义主板上按键对应引脚
//#define KEY_SELECT   C10  // 定义主板上按键对应引脚

#define KEY_UP       D3  // 定义主板上按键对应引脚
#define KEY_L        C12  // 定义主板上按键对应引脚
#define KEY_R        D2  // 定义主板上按键对应引脚
#define KEY_DOWN     C11  // 定义主板上按键对应引脚
#define KEY_SELECT   C10  // 定义主板上按键对应引脚

extern rt_sem_t UP_sem;
extern rt_sem_t L_sem;
extern rt_sem_t R_sem;
extern rt_sem_t DOWN_sem;
extern rt_sem_t SELECT_sem;

void button_thread(void);

#endif

#ifndef __PROCESS_RTT_H
#define __PROCESS_RTT_H

#include "headfile.h"

void handle_thread(void);

struct _flag
{
    char stop;
    char fork;
    char ring;
    char ramp;
};

extern struct _flag flag;

#endif


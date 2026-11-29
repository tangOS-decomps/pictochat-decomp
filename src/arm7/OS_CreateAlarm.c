// decomp: module=arm7 addr=0x022c63e0 name=OS_CreateAlarm
// flags: -O4,s -noThumb
#include "include/nitro/os/alarm.h"

typedef struct OSAlarm {
    void (*handler)(void *);
    void *arg;
    unsigned int tag;
} OSAlarm;

void OS_CreateAlarm(OSAlarm *alarm)
{
    alarm->handler = 0;
    alarm->tag = 0;
}

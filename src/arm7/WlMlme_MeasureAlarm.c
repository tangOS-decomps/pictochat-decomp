// decomp: module=arm7 addr=0x022dbae4 name=WlMlme_MeasureAlarm
// flags: -O4,s -noThumb
//
// Alarm handler of WlMlme_StepMeasureChannel: the measuring time for this
// channel is over, so the job moves to state 0x83 and the task (2,5) runs.
#include "include/os_wram_arm7.h"

typedef struct Job {
    unsigned short state;           /* +0x404 */
} Job;

typedef struct Base {
    char pad000[0x404];
    Job job;                        /* +0x404 */
} Base;

void WlMlme_MeasureAlarm(void)
{
    (*(Base **)0x0380fff4)->job.state = 0x83;
    FUN_037f88d8(2, 5);
}

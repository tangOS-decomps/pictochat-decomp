// decomp: module=arm7 addr=0x022da71c name=WlMlme_Reset
// flags: -noThumb -O4,s
#include "include/nds/types.h"

extern void FUN_037c6220(u16 val);
extern void WlWork_ClearCounters(void);

int WlMlme_Reset(void *param_1, void *param_2)
{
    *(u16 *)((char *)param_2 + 2) = 1;
    u16 val = *(u16 *)((char *)param_1 + 0x10);
    if (val > 1) {
        return 5;
    }
    FUN_037c6220(val);
    if (*(u16 *)((char *)param_1 + 0x10) == 1) {
        WlWork_ClearCounters();
    }
    return 0;
}

// decomp: module=arm7 addr=0x022d14e4 name=WMSP_ReplyEndParentError
// flags: -noThumb
#include "include/nitro/wm/wm_sp.h"

// Posts a type-9, length-1 message carrying two halfword arguments - the
// WMSP_StartTestMode shape with a payload.

extern unsigned short *FUN_037d14bc(void);
extern void FUN_037d1464(void);
void WMSP_ReplyEndParentError(unsigned short a, unsigned short b)
{
    unsigned short *p = FUN_037d14bc();
    p[0] = 9;
    p[1] = 1;
    p[2] = a;
    p[3] = b;
    FUN_037d1464();
}

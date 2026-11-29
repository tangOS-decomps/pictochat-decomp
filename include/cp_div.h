#ifndef CP_DIV_H
#define CP_DIV_H

// NitroSDK hardware divider (CP) registers and the inline helpers that
// drive them. The divider is not reentrant, so callers keep IRQs off.

#include "include/nds/types.h"

#define REG_CP_DIVCNT       (*(volatile u16 *)0x04000280)
#define REG_CP_DIV_NUMER_L  (*(volatile u32 *)0x04000290)
#define REG_CP_DIV_NUMER    (*(volatile u64 *)0x04000290)
#define REG_CP_DIV_DENOM    (*(volatile u64 *)0x04000298)
#define REG_CP_DIV_RESULT_L (*(volatile u32 *)0x040002A0)

#define CP_DIVCNT_BUSY      0x8000
#define CP_DIV_32_32_MODE   0
#define CP_DIV_64_32_MODE   1
#define CP_DIV_64_64_MODE   2

static inline void CP_SetDiv32_32(u32 numer, u32 denom)
{
    REG_CP_DIVCNT = CP_DIV_32_32_MODE;
    REG_CP_DIV_NUMER_L = numer;
    REG_CP_DIV_DENOM = denom;
}

static inline void CP_WaitDiv(void)
{
    while (REG_CP_DIVCNT & CP_DIVCNT_BUSY) {
    }
}

static inline u32 CP_GetDivResult32(void)
{
    CP_WaitDiv();
    return REG_CP_DIV_RESULT_L;
}

#endif // CP_DIV_H

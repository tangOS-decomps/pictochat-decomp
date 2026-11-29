// decomp: module=unk_autoload_0 addr=0x02321198 name=Input_Init
#pragma optimize_for_size on
#include "include/input.h"

extern void FUN_0233746c(u32 value, void *dest, u32 size);

/* The same block as G_0236d50c, as the raw bytes the clear is given. */
extern u8 D_0236d50c[];

void Input_Init(void)
{
    FUN_0233746c(0, D_0236d50c, sizeof(InputState));
    G_0236d50c.touchEnabled = TRUE;
}

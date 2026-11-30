// decomp: module=unk_autoload_0 addr=0x02322da8 name=FUN_02322da8
// Returns the word at +0x34 of the block at 0x0238edf8 (it sits between the
// colour-cycle state 0x0238ede0 and the melody queue 0x0238ee3c). No other
// matched code touches the block and the only caller, FUN_02323840 (the
// keyboard step), is not matched yet, so the block has no known type: only the
// word this function reads is modelled.
#include "include/nds/types.h"

typedef struct Block0238edf8 {
    u8 unknown[0x34];
    int word34;
} Block0238edf8;

extern Block0238edf8 G_0238edf8;

int FUN_02322da8(void)
{
    return G_0238edf8.word34;
}

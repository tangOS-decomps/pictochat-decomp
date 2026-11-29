// decomp: module=arm7 addr=0x022c826c name=SND_SetExChannelRelease
#include "include/nds/types.h"
#include "include/nitro/snd/snd.h"

extern u16 SndEx_CalcDecayCoeff(u32 param_1);

#pragma thumb on

void SND_SetExChannelRelease(u8 *param_1, u32 param_2) {
    *(u16 *)(param_1 + 0x20) = SndEx_CalcDecayCoeff(param_2);
}

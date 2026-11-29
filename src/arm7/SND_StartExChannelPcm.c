// decomp: module=arm7 addr=0x022c8150 name=SND_StartExChannelPcm
#include "include/nds/types.h"

extern void SndEx_StartChannel(void *a, u32 b);

#pragma thumb on

typedef struct Target41Struct {
    u32 words[3];
} Target41Struct;

u32 SND_StartExChannelPcm(u8 *param_1, const struct Target41Struct *param_2, u32 param_3, u32 param_4) {
    param_1[1] = 0;
    *(struct Target41Struct *)(param_1 + 0x38) = *param_2;
    *(u32 *)(param_1 + 0x44) = param_3;
    SndEx_StartChannel(param_1, param_4);
    return 1;
}

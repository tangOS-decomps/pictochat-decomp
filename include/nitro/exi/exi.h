#ifndef NITRO_EXI_EXI_H
#define NITRO_EXI_EXI_H

// NitroSDK exi (ARM7): the RCNT register (0x04000134) that selects what the
// extension port pins do; the X/Y buttons are read through it.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void EXIi_SetBitRcnt0L(u16 mask, u16 value);
void EXIi_SelectRcnt(u32 rcnt);

#ifdef __cplusplus
}
#endif

#endif // NITRO_EXI_EXI_H

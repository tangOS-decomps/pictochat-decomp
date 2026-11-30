#ifndef NITRO_CRT0_H
#define NITRO_CRT0_H

// NitroSDK crt0 (ARM9 start-up, src/arm9/_start.c and its helpers).

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

// Fills size bytes at destp with the word data (start-up has no MI_ yet).
void INITi_CpuClear32(u32 data, void *destp, u32 size);

#ifdef __cplusplus
}
#endif

#endif // NITRO_CRT0_H

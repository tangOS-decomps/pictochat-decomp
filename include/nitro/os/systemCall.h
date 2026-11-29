#ifndef NITRO_OS_SYSTEMCALL_H
#define NITRO_OS_SYSTEMCALL_H

// NitroSDK os_systemCall: the BIOS calls (wait, divide, decompress, CRC).

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void SVC_CpuSet(const void *srcp, void *destp, u32 dmaCntData);
void SVC_CpuSetFast(const void *srcp, void *destp, u32 dmaCntData);
u16 SVC_GetCRC16(u32 start, const void *datap, u32 size);
u8 SVC_GetVolumeTable(int index);
void SVC_Halt(void);
void SVC_SoundBiasReset(int step);
void SVC_SoundBiasSet(int step);
void SVC_WaitByLoop(s32 count);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_SYSTEMCALL_H

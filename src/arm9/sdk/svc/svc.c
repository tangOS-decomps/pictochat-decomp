// flags: -O4,p -noThumb
#include "include/nds/types.h"
#include "include/nitro/os/systemCall.h"
#include "include/logo.h"

#pragma push
#pragma thumb on
asm void SVC_SoftReset(void) {
    swi 0
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm void SVC_WaitByLoop(s32 count) {
    swi 0x3
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm void SVC_WaitIntr(BOOL clear, u32 irqFlags) {
    mov r2, #0
    swi 4
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm void SVC_WaitVBlankIntr(void) {
    mov r2, #0
    swi 5
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm void SVC_Halt(void) {
    swi 6
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm s32 SVC_Div(s32 number, s32 denom) {
    swi 9
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm s32 SVC_DivRem(s32 number, s32 denom) {
    swi 9
    mov r0, r1
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm void SVC_CpuSet(const void *srcp, void *destp, u32 dmaCntData) {
    swi 0xb
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm void SVC_CpuSetFast(const void *srcp, void *destp, u32 dmaCntData) {
    swi 0xc
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm u16 SVC_Sqrt(u32 src) {
    swi 0xd
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm u16 SVC_GetCRC16(u32 start, const void *datap, u32 size) {
    swi 0xe
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm BOOL SVC_IsMmemExpanded(void) {
    swi 0xf
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm void SVC_UnpackBits(const void *srcp, void *destp, const MIUnpackBitsParam *paramp) {
    swi 0x10
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm void SVC_UncompressLZ8(const void *srcp, void *destp) {
    swi 0x11
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm s32 SVC_UncompressLZ16FromDevice(const void *srcp, void *destp, const void *paramp, const void *callbacks) {
    swi 0x12
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm void SVC_UncompressHuffmanFromDevice(const void *srcp, void *destp, u8 *tableBufp, const MIReadStreamCallbacks *callbacks) {
    swi 0x13
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm void SVC_UncompressRL8(const void *srcp, void *destp) {
    swi 0x14
    bx lr
}
#pragma pop

#pragma push
#pragma thumb on
asm s32 SVC_UncompressRL16FromDevice(const void *srcp, void *destp, const void *paramp, const void *callbacks) {
    swi 0x15
    bx lr
}
#pragma pop

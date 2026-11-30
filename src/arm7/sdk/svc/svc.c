// flags: -O4,s
#include "include/nitro/os/systemCall.h"

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0 (SoftReset).

#pragma thumb on
asm void SVC_SoftReset(void)
{
    swi 0
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 3 (WaitByLoop).

#pragma thumb on
asm void SVC_WaitByLoop(s32 count)
{
    swi 3
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 4 (IntrWait) with r2 = 0 and ip = 0x04000000.

#pragma thumb on
asm void SVC_WaitIntr(void)
{
    ldr r2, [pc, #8]
    mov ip, r2
    mov r2, #0
    swi 4
    bx lr
    lsl r0, r0, #0
    dcd 0x04000000
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 5 (VBlankIntrWait).

#pragma thumb on
asm void SVC_WaitVBlankIntr(void)
{
    mov r2, #0
    swi 5
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 6 (Halt).

#pragma thumb on
asm void SVC_Halt(void)
{
    swi 6
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 7 (Sleep).

#pragma thumb on
asm void SVC_Sleep(void)
{
    swi 7
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 8 (SoundBias) with the caller's level and delay.

#pragma thumb on
asm void SVC_SoundBias(void)
{
    swi 8
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 8 (SoundBias) raising the bias, delay from the argument.

#pragma thumb on
asm void SVC_SoundBiasSet(int step)
{
    add r1, r0, #0
    mov r0, #1
    swi 8
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 8 (SoundBias) lowering the bias, delay from the argument.

#pragma thumb on
asm void SVC_SoundBiasReset(int step)
{
    add r1, r0, #0
    mov r0, #0
    swi 8
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 9 (Div), returns the quotient.

#pragma thumb on
asm void SVC_Div(void)
{
    swi 9
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 9 (Div), returns the remainder.

#pragma thumb on
asm void SVC_DivRem(void)
{
    swi 9
    add r0, r1, #0
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0xb (CpuSet).

#pragma thumb on
asm void SVC_CpuSet(const void *srcp, void *destp, u32 dmaCntData)
{
    swi 0xb
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0xc (CpuFastSet).

#pragma thumb on
asm void SVC_CpuSetFast(const void *srcp, void *destp, u32 dmaCntData)
{
    swi 0xc
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0xd (Sqrt).

#pragma thumb on
asm void SVC_Sqrt(void)
{
    swi 0xd
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0xe (GetCRC16).

#pragma thumb on
asm u16 SVC_GetCRC16(u32 start, const void *datap, u32 size)
{
    swi 0xe
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0xf (IsDebugger: main memory expanded check).

#pragma thumb on
asm void SVC_IsMmemExpanded(void)
{
    swi 0xf
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0x10 (BitUnPack).

#pragma thumb on
asm void SVC_UnpackBits(const void *srcp, void *destp, const MIUnpackBitsParam *paramp)
{
    swi 0x10
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0x11 (LZ77UnCompWram).

#pragma thumb on
asm void SVC_UncompressLZ8(void)
{
    swi 0x11
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0x12 (LZ77UnCompReadByCallback).

#pragma thumb on
asm void SVC_UncompressLZ16FromDevice(void)
{
    swi 0x12
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0x13 (HuffUnCompReadByCallback).

#pragma thumb on
asm void SVC_UncompressHuffmanFromDevice(const void *srcp, void *destp, u8 *tableBufp, const MIReadStreamCallbacks *callbacks)
{
    swi 0x13
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0x14 (RLUnCompWram).

#pragma thumb on
asm void SVC_UncompressRL8(void)
{
    swi 0x14
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0x15 (RLUnCompReadByCallback).

#pragma thumb on
asm void SVC_UncompressRL16FromDevice(void)
{
    swi 0x15
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0x1a (GetSineTable).

#pragma thumb on
asm void SVC_GetSinTable(void)
{
    swi 0x1a
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0x1b (GetPitchTable). When the BIOS flag
// byte at 0x03ffffc8 has bit 2 set and bit 5 clear, the index is shifted
// down by 0x46a first. The pool words sit after SVC_GetVolumeTable,
// so the loads use explicit pc offsets.

#pragma thumb on
asm void SVC_GetPitchTable(void)
{
    ldr r3, [pc, #0x18]
    ldrb r2, [r3, #0]
    lsl r1, r2, #0x1e
    bcc @call
    lsl r1, r2, #0x1b
    bcs @call
    ldr r1, [pc, #0x10]
    sub r0, r0, r1
    @call:
    swi 0x1b
    lsl r0, r0, #0x10
    lsr r0, r0, #0x10
    bx lr
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0x1c (GetVolumeTable).

#pragma thumb on
asm u8 SVC_GetVolumeTable(int index)
{
    swi 0x1c
    bx lr
}
#pragma pop

// flags: -O4,p -noThumb
#include "include/os_wram_arm7.h"

// HAND-ASM PRIMITIVE: word copy of `size` bytes from src to dst. This block is
// autoloaded to 0x0380f600; Boot_CopyRegions reaches it through the veneer at
// 0x022c029c.

asm void Boot_CopyWords(void *src, void *dst, unsigned int size)
{
        add     r12, r1, r2
@loop:
        cmp     r1, r12
        ldmltia r0!, {r2}
        stmltia r1!, {r2}
        blt     @loop
        bx      lr
}

#pragma push
#pragma optimize_for_size on
// Walks the three 16-byte region records that follow the 0xc-byte header of
// `set` and copies each one whose one-bit `flag` matches the caller's
// (src -> dst, size bytes) when src and dst differ. The bl goes through the
// Thumb->ARM veneer at 0x022c029c to the word-copy routine that is autoloaded
// from 0x022c024c to 0x0380f600.

#pragma thumb on

typedef struct Region {
    void *src;
    void *dst;
    u32 size;
    unsigned int flag : 1;
} Region;

typedef struct RegionSet {
    char header[0xc];
    Region ch[3];
} RegionSet;

void Boot_CopyRegions(RegionSet *set, unsigned int flag)
{
    int i;

    if (set == 0) return;

    for (i = 0; i < 3; i++) {
        Region *c = &set->ch[i];
        if (c->flag == flag) {
            if (c->src != c->dst)
                FUN_022c029c(c->src, c->dst, c->size);
        }
    }
}
#pragma pop

#pragma push
// Runs the callback Reset_Init stored at 0x0380f6d8 when both arguments are 1.
// Reset_Init registers this function (as 0x0380f65c, its WRAM address).
// This block runs 0x0154f3b4 above its ROM address, so the call through
// __call_via_r0 (0x037fbec4 in WRAM) is named by its ROM-space target.

#pragma thumb on
typedef void (*Callback)(void);
extern void FUN_022acb10(Callback cb);

void Reset_OnNotify(int a, int b)
{
    Callback cb;
    if (a == 1 && b == 1) {
        cb = *(Callback *)0x0380f6d8;
        if (cb != 0)
            FUN_022acb10(cb);
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on
// On a download-play boot (boot type 2 at 0x02fffc40), copies the region table
// at 0x023fe840 in two passes (flag 0, then flag 1). Reset_DoBoot calls it
// through its WRAM address 0x0380f67c.

#pragma thumb on
void Boot_CopyDownloadRegions(void)
{
    if (*(volatile unsigned short *)0x02fffc40 == 2) {
        Boot_CopyRegions((void *)0x023fe840, 0);
        Boot_CopyRegions((void *)0x023fe840, 1);
    }
}
#pragma pop

#pragma push
// Stores the reset callback, forces the boot type to 1 unless it is a
// download-play boot, and registers Reset_OnNotify (WRAM 0x0380f65c).

#pragma thumb on
extern void FUN_022af9c4(void);
extern void FUN_022afa7c(int a, void *cb);
extern void FUN_0380f65c(void);
void Reset_Init(void *arg)
{
    FUN_022af9c4();
    *(void **)0x0380f6d8 = arg;
    if (*(unsigned short *)0x02fffc40 != 2)
        *(unsigned short *)0x02fffc40 = 1;
    FUN_022afa7c(1, FUN_0380f65c);
}
#pragma pop

// HAND-ASM PRIMITIVE: clears the ARM7 main-RAM and WRAM areas and, unless this
// is a download-play boot, reloads the ARM7 image named in the ROM header
// (0x02fffe38/0x02fffe3c) to the address saved at 0x02fff860.

extern void Reset_ClearRange(void *start, void *end);
/* One word before Boot_CopyWords: the zero word there runs as a no-op. */
asm void Reset_ClearMemory(void)
{
        mov     r11, lr
        ldr     r0, =0x02300000
        ldr     r1, =0x023fe800
        bl      Reset_ClearRange
        ldr     r0, =0x037f8000
        ldr     r1, =0x0380f600
        bl      Reset_ClearRange
        ldr     r3, =0x02fffc40
        ldrh    r1, [r3]
        cmp     r1, #2
        beq     @done
        ldr     r3, =0x02fff860
        ldr     r1, [r3]
        cmp     r1, #0
        beq     @done
        ldr     r3, =0x02fffe00
        ldr     r0, [r3, #0x38]
        ldr     r2, [r3, #0x3c]
        str     r1, [r3, #0x38]
        bl      FUN_022c0248
        ldr     r0, =0x022c0000
        add     r1, r0, #0x40000
        bl      Reset_ClearRange
@done:
        bx      r11
}

// HAND-ASM PRIMITIVE: clears the shared system areas at 0x02fff000, copies
// the 0x1000-byte block to 0x027ff000, rebuilds the IRQ/SVC/system stacks and
// clears the WRAM system work below 0x03810000.

/* One word before Boot_CopyWords: the zero word there runs as a no-op. */
extern void Reset_ClearSystemWork(void);
asm void Reset_InitSystemArea(void)
{
        mov     r11, lr
        ldr     r2, =0x02fff000
        mov     r0, r2
        add     r1, r2, #0x800
        bl      Reset_ClearRange
        add     r0, r2, #0xd80
        add     r1, r0, #0x80
        bl      Reset_ClearRange
        add     r0, r2, #0xf80
        add     r1, r0, #0x80
        bl      Reset_ClearRange
        ldr     r0, =0x02fff000
        ldr     r1, =0x027ff000
        mov     r2, #0x1000
        bl      FUN_022c0248
        mov     r0, #0xd3
        msr     cpsr_fsxc, r0
        ldr     sp, =0x0380ffc0
        mov     lr, #0
        msr     spsr_fsxc, lr
        mov     r0, #0xd2
        msr     cpsr_fsxc, r0
        ldr     r2, =0x0380ff80
        mov     sp, r2
        mov     lr, #0
        msr     spsr_fsxc, lr
        mov     r0, #0xdf
        msr     cpsr_fsxc, r0
        mov     r1, #0x200
        sub     r1, r2, r1
        mov     sp, r1
        bl      Reset_ClearSystemWork
        ldr     r2, =0x03810000
        sub     r0, r2, #0x600
        sub     r1, r2, #0x40
        bl      Reset_ClearRange
        add     r0, r0, #0x20
        mov     r1, r2
        bl      Reset_ClearRange
        sub     r0, r2, #0xa00
        ldr     r1, =0x0380f6dc
        bl      Reset_ClearRange
        bx      r11
}

// HAND-ASM PRIMITIVE: the reset handshake. Steps the PXI sync value with the
// ARM9 (2, 1, 0), clearing memory and system areas between steps, then
// clears r0-r10 and jumps to the ARM7 entry in the ROM header (0x02fffe34).

extern void Reset_CallR1(void);
extern void FUN_0380f67c(void);
asm void Reset_DoBoot(void)
{
        ldr     r1, =0x04000180
        mov     r0, #0x200
        strh    r0, [r1]
@wait1:
        ldrh    r0, [r1]
        and     r0, r0, #0xf
        cmp     r0, #2
        bne     @wait1
        bl      Reset_ClearMemory
        ldr     r1, =FUN_0380f67c
        bl      Reset_CallR1
        ldr     r1, =0x04000180
        mov     r0, #0x100
        strh    r0, [r1]
@wait2:
        ldrh    r0, [r1]
        and     r0, r0, #0xf
        cmp     r0, #1
        bne     @wait2
        bl      Reset_InitSystemArea
        ldr     r1, =0x04000180
        mov     r0, #0
        strh    r0, [r1]
@wait3:
        ldrh    r0, [r1]
        cmp     r0, #1
        beq     @wait3
        ldr     r3, =0x03000000
        ldr     r12, [r3, #-0x1cc]
        mov     lr, r12
        mov     r11, #0x04000000
        ldmdb   r11, {r0-r10}
        mov     r11, #0
        bx      r12
}

// HAND-ASM PRIMITIVE: calls the address in r1 (Reset_DoBoot uses it to reach a
// Thumb routine).

asm void Reset_CallR1(void)
{
        bx      r1
}

// HAND-ASM PRIMITIVE: zeroes [start, end) 32 bytes at a time with r3-r10
// (no registers are saved; only the reset path calls it).

asm void Reset_ClearRange(void *start, void *end)
{
        mov     r3, #0
        mov     r4, r3
        mov     r5, r3
        mov     r6, r3
        mov     r7, r3
        mov     r8, r3
        mov     r9, r3
        mov     r10, r3
@loop:
        cmp     r0, r1
        stmltia r0!, {r3-r10}
        blt     @loop
        bx      lr
}

// HAND-ASM PRIMITIVE: zeroes the halfword system-work fields at 0x0380ffc0.
// (+0, +2, +0xa..+0x20).

asm void Reset_ClearSystemWork(void)
{
        ldr     r2, =0x03810000
        sub     r1, r2, #0x40
        mov     r3, #0
        strh    r3, [r1]
        strh    r3, [r1, #2]
        strh    r3, [r1, #0xa]
        strh    r3, [r1, #0xc]
        strh    r3, [r1, #0xe]
        strh    r3, [r1, #0x10]
        strh    r3, [r1, #0x12]
        strh    r3, [r1, #0x14]
        strh    r3, [r1, #0x16]
        strh    r3, [r1, #0x18]
        strh    r3, [r1, #0x1a]
        strh    r3, [r1, #0x1c]
        strh    r3, [r1, #0x1e]
        strh    r3, [r1, #0x20]
        bx      lr
}

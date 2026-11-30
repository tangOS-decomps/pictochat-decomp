// flags: -O4,s
#include "include/os_wram_arm7.h"
#include "include/sp_main.h"
#include "include/nitro/os/systemCall.h"

#pragma push
// ORs bits into the ARM9/ARM7 handshake word at 0x02fff890 while holding
// the lock word in front of it, with interrupts off. The unused REG_IME
// read before the restore is what an inlined OS_RestoreIrq leaves behind.

#pragma thumb on
#define REG_IME (*(volatile unsigned short *)0x04000208)
extern unsigned short Main_DisableIrq(void);
void Main_SetSyncFlags(unsigned int bits)
{
    SpSyncArea *sync = &SP_BOOT_INFO->sync;
    unsigned short ime = Main_DisableIrq();
    unsigned short prev;
    FUN_022c0a98(0xae, &sync->lock, 0);
    sync->flags |= bits;
    FUN_022c0aa4(0xae, &sync->lock, 0);
    prev = REG_IME;
    REG_IME = ime;
}
#pragma pop

#pragma push
// PXI receive callback (registered for tag 2 by NitroSpMain): turns the
// ARM9's command into the boot state the main loop should publish next.

#pragma thumb on
void Main_OnPxiCommand(int tag, unsigned int data)
{
    if (data == 3)
        SP_MAIN_WORK->nextState = 7;
    else if (data == 7)
        SP_MAIN_WORK->nextState = 6;
    else if (data == 4)
        SP_MAIN_WORK->nextState = 10;
    else if (data == 8)
        SP_MAIN_WORK->nextState = 9;
    else if (data == 9)
        SP_MAIN_WORK->nextState = 14;
}
#pragma pop

#pragma push
// Callback NitroSpMain hands to FUN_022d7c14: asks the main loop for
// state 7, the reset path.

#pragma thumb on
void Main_OnResetRequest(void)
{
    SP_MAIN_WORK->nextState = 7;
}
#pragma pop

#pragma push
// V-blank handler: runs FUN_022caae4 when it is enabled, then sets the
// V-blank bit of the IRQ check flag at 0x0380fff8.

#pragma thumb on
extern void FUN_022caae4(void);
void Main_VBlankIntr(void)
{
    if (*(int *)0x03806e9c != 0)
        FUN_022caae4();
    *(volatile unsigned int *)0x0380fff8 |= 1;
}
#pragma pop

#pragma push
// Copy thread started by NitroSpMain. On request it first reads the 3-byte
// length word, then copies romSize bytes from the card in 0x2000-byte chunks
// under the card lock, sleeping two ticks between chunks.

#pragma thumb on
extern void FUN_022ca1b4(int lockId);
extern void FUN_022ca1fc(int lockId);
extern void FUN_022cafd8(unsigned int src, unsigned int len, void *dst);
void Main_RomLoadThread(void *arg)
{
    int left;
    int chunk;
    for (;;) {
        if (SP_MAIN_WORK->romPending != 0) {
            SP_MAIN_WORK->romSize = 0;
            FUN_022ca1b4(SP_MAIN_WORK->cardLockId);
            FUN_022cafd8(SP_MAIN_WORK->romSrc, 3, &SP_MAIN_WORK->romSize);
            FUN_022ca1fc(SP_MAIN_WORK->cardLockId);
            SP_MAIN_WORK->romSize >>= 2;
            if (SP_MAIN_WORK->romSize > SP_MAIN_WORK->romSizeMax)
                for (;;) {
                }
        }
        left = SP_MAIN_WORK->romSize;
        for (;;) {
            chunk = 0x2000;
            if (left < 0x2000)
                chunk = left;
            FUN_022ca1b4(SP_MAIN_WORK->cardLockId);
            FUN_022cafd8(SP_MAIN_WORK->romSrc, chunk, (void *)SP_MAIN_WORK->romDest);
            FUN_022ca1fc(SP_MAIN_WORK->cardLockId);
            SP_MAIN_WORK->romSrc += chunk;
            SP_MAIN_WORK->romDest += chunk;
            left -= chunk;
            if (left == 0)
                break;
            FUN_022c0bb0(2);
        }
        SP_MAIN_WORK->busy = 0;
        FUN_022c0bbc(NULL);
    }
}
#pragma pop

#pragma push
// HAND-ASM PRIMITIVE: BIOS call 0x1d (GetBootProcs); stores the three
// returned pointers XOR-scrambled with the key word at 0x03804318+0x34.

#pragma thumb on
asm void Main_GetBootProcs(void)
{
    swi 0x1d
    nop
    ldr r2, =0x03804318
    ldr r2, [r2, #0x34]
    eor r1, r2
    ldr r2, =0x038049f0
    str r1, [r2]
    eor r1, r0
    ldr r2, =0x038049ec
    str r1, [r2]
    eor r1, r3
    ldr r2, =0x038049f4
    str r1, [r2]
    bx lr
}
#pragma pop

#pragma push
// Before a reset: if the ARM9 image is one it knows, finds the routine to
// patch in this ARM7 image and either patches it in place or stages the
// patch plus Main_BootStub at 0x02fff800 and points the ARM7 entry
// (0x02fffe34) at the stub, so the patch lands after the next load.

#pragma thumb on
extern const unsigned int G_0380431c[];
extern const unsigned int G_03804324[];
extern const unsigned int G_03804338[];
extern const unsigned int G_0380434c[];
extern const unsigned int G_03804384[];
void Main_PatchBootEntry(void)
{
    unsigned int *hit;
    int ok;
    unsigned int *dst;
    const unsigned int *patch;
    const unsigned int *stub;
    int i;
    unsigned int target;
    unsigned int base;

    hit = FUN_022c0cec(G_0380431c, 2, -4);
    if (hit == 0) {
        ok = 0;
    } else if (*hit >= 0x03000000) {
        if (*hit < 0x03004f4c)
            goto good;
        ok = 0;
    } else {
        if (*hit < 0x02027533)
            goto good;
        ok = 0;
    }
    goto done;
good:
    ok = 1;
done:
    if (ok == 0)
        return;

    patch = G_03804338;
    hit = FUN_022c0cec(G_03804384, 14, 0x18);
    if (hit == 0) {
        patch = G_03804324;
        hit = FUN_022c0cec(G_0380434c, 14, 4);
    }
    if (hit == 0)
        return;

    if (*(unsigned char *)0x02fff87a == 1) {
        SVC_CpuSetFast(patch, hit, 5);
        return;
    }
    if (*(unsigned short *)0x02fffc40 == 2)
        base = *(unsigned int *)0x02fffe38;
    else
        base = *(unsigned int *)0x02fff860;
    target = (unsigned int)hit - 0x022c0000 + base;

    dst = (unsigned int *)0x02fff800;
    stub = (const unsigned int *)0x037f87f8;
    for (i = 0; i < 5; i++)
        *dst++ = *patch++;
    *dst++ = target;
    *dst++ = *(unsigned int *)0x02fffe34;
    for (i = 0; i < 10; i++)
        *dst++ = *stub++;
    *(unsigned int *)0x02fffe34 = 0x02fff81c;
}
#pragma pop

#pragma push
#pragma thumb off
// HAND-ASM PRIMITIVE: position-independent stub that Main_PatchBootEntry
// copies to 0x02fff81c. It copies the five staged patch words to the saved
// target with BIOS CpuSet and jumps to the real ARM7 entry.

asm void Main_BootStub(void)
{
    sub r0, pc, #0x24
    ldr r1, [pc, #-0x14]
    mov r2, #5
    swi 0xc0000
    ldr ip, [pc, #-0x1c]
    mov lr, ip
    mov r0, #0
    mov r1, r0
    mov r2, r0
    bx ip
}
#pragma pop

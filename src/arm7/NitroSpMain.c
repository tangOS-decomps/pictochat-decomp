// decomp: module=arm7 addr=0x022c057c name=NitroSpMain
// flags: -O4,s

// Entry of the ARM7 component (crt0 jumps here; this block runs from WRAM
// at 0x037f8000). Sets up the WRAM heap, sound, the card lock and the PXI
// and IRQ callbacks, reads the 0x2c-byte header with Main_RomLoadThread,
// handshakes with the ARM9 through SP_BOOT_INFO, then loops once per
// V-blank: state 3 clears 0x2a0000 bytes of main RAM in 0x30000 chunks,
// state 2 publishes the state the ARM9 asked for, and state 7 with reset
// code 7 shuts the hardware down and jumps to the reset routine.

#pragma thumb on
#include "include/sp_main.h"

#define REG_DISPSTAT    (*(volatile unsigned short *)0x04000004)
#define REG_IME         (*(volatile unsigned short *)0x04000208)
#define REG_IPCSYNC     (*(volatile unsigned short *)0x04000180)
#define REG_IPCFIFOCNT  (*(volatile unsigned short *)0x04000184)
#define REG_SPICNT      (*(volatile unsigned short *)0x040001c0)

#define CPU_SET_FILL    0x01000000

typedef struct Settings {
    unsigned short mode : 4;
    unsigned short unk4 : 2;
    unsigned short flag6 : 1;
    unsigned short rest : 9;
    unsigned short extra;
} Settings;

typedef struct RomHeaderBuf {
    unsigned char pad[0x20];
    unsigned short unk20;
} RomHeaderBuf;

extern unsigned char G_03807258[];
extern unsigned char G_0380f600[];
/* The ROM holds two separate pool words for this buffer, so the copy
   destination and the header read go through two names. */
extern unsigned char D_03804a20[0x2c];
extern RomHeaderBuf G_03804a20;
extern unsigned char G_03804a48[];
extern unsigned long long G_03804aec[0x80];

extern void FUN_022c08c0(Settings *s);
extern void FUN_022c08d0(Settings *s);
extern void FUN_022c08e0(unsigned int *p);
extern void FUN_022c08f0(unsigned int *p);
extern void FUN_022c0900(unsigned int *p);
extern void FUN_022c0910(unsigned int *p);
extern void FUN_022c0920(unsigned short *p);
extern void FUN_022c0930(unsigned int *p);
extern void FUN_022c0940(void);
extern void FUN_022c094c(void);
extern void FUN_022c0958(void);
extern void FUN_022d7c14(void (*cb)(void));
extern void FUN_022c0964(int id, void *lo);
extern void FUN_022c0970(int id, void *hi);
extern void *FUN_022c097c(int id, void *lo, void *hi, int max);
extern void *FUN_022c0988(int id);
extern void *FUN_022c0994(int id);
extern int FUN_022c09a0(int id, void *start, void *end);
extern void FUN_022c09ac(void);
extern void FUN_022c09b8(int id, int heap);
extern void SND_CreateThread(int prio);
extern void PAD_InitXYButton(void);
extern void FUN_022c09c4(int id);
extern void FUN_022ca0ec(int n);
extern int FUN_022c09d4(void);
extern void PXI_SetFifoRecvCallback(int tag, void (*cb)(int tag, unsigned int data));
extern void FUN_022c09e0(void *thread, void (*proc)(void *), void *arg, void *stack, unsigned int size, unsigned int prio);
extern void Main_GetBootProcs(void);
extern void FUN_022c09ec(unsigned int mask, void (*fn)(void));
extern void FUN_022c09f8(unsigned int mask);
extern void FUN_022c0a04(void);
extern void FUN_022c0a10(int heap);
extern void FUN_022c0a20(void *thread);
extern void SVC_Halt(void);
extern void Main_SetSyncFlags(unsigned int bits);
extern void SVC_WaitByLoop(unsigned int count);
extern void FUN_022c0a2c(int clear, unsigned int mask);
extern unsigned int Main_GetBootState(void);
extern void SVC_CpuSetFast(const void *src, void *dst, unsigned int ctrl);
extern unsigned short Main_DisableIrq(void);
extern void FUN_022c0a38(unsigned int mask);
extern void Main_PatchBootEntry(void);
extern void MI_StopDma(int dma);
extern void FUN_022c0a44(void);
/* Callbacks are passed by their WRAM run addresses (this block runs at
   0x037f8000): Main_OnResetRequest, Main_OnPxiCommand, Main_VBlankIntr and
   Main_RomLoadThread. */
extern void FUN_037f8580(void);
extern void FUN_037f8540(int tag, unsigned int data);
extern void FUN_037f858c(void);
extern void FUN_037f85b4(void *arg);

void NitroSpMain(void)
{
    unsigned int unk24;
    unsigned int zero0;
    unsigned int zero4;
    unsigned int zero3;
    unsigned int zero2;
    unsigned int zero1;
    Settings saved;
    Settings settings;
    unsigned char *arenaLo;
    void *arenaHi;
    int heap;
    unsigned int clearCtrl;
    int chunk;
    int dma;
    unsigned short prev;

    FUN_022c08c0(&settings);
    settings.mode = 4;
    settings.flag6 = 1;
    FUN_022c08d0(&settings);
    FUN_022c08e0(&SP_MAIN_WORK->unk08);
    FUN_022c08f0(&SP_MAIN_WORK->unk08);
    FUN_022c0900(&SP_MAIN_WORK->unk08);
    FUN_022c0910(&SP_MAIN_WORK->unk08);
    settings.mode = 0;
    settings.flag6 = 0;
    FUN_022c08d0(&settings);
    FUN_022c0920(&settings.extra);
    FUN_022c08c0(&saved);
    FUN_022c0930(&unk24);
    FUN_022c0940();
    FUN_022c094c();
    FUN_022c0958();
    FUN_022d7c14(FUN_037f8580);
    SP_MAIN_WORK->bootInfo = SP_BOOT_INFO;

    arenaLo = G_03807258;
    FUN_022c0964(8, arenaLo);
    FUN_022c0970(8, G_0380f600);
    FUN_022c0964(8, FUN_022c097c(8, arenaLo, G_0380f600, 1));
    arenaHi = FUN_022c0988(8);
    if ((heap = FUN_022c09a0(8, FUN_022c0994(8), arenaHi)) < 0)
        FUN_022c09ac();
    FUN_022c09b8(8, heap);
    SP_MAIN_WORK->heap = heap;

    SND_CreateThread(3);
    PAD_InitXYButton();
    FUN_022c09c4(8);
    FUN_022ca0ec(2);
    SP_MAIN_WORK->cardLockId = FUN_022c09d4();
    PXI_SetFifoRecvCallback(2, FUN_037f8540);
    FUN_022c09e0(G_03804a48, FUN_037f85b4, 0, G_03804aec + 0x80, 0x400, 14);
    Main_GetBootProcs();
    FUN_022c09ec(0x80000, SP_MAIN_WORK->irqHandler);
    FUN_022c09ec(1, FUN_037f858c);
    FUN_022c09f8(1);
    FUN_022c0a04();
    /* Inlined enable helpers: each reads the old value and drops it. */
    prev = REG_DISPSTAT;
    REG_DISPSTAT |= 8;
    prev = REG_IME;
    REG_IME = 1;
    FUN_022c0a10(SP_MAIN_WORK->heap);

    SP_MAIN_WORK->romPending = 0;
    SP_MAIN_WORK->romSrc = 0;
    SP_MAIN_WORK->romDest = (unsigned int)D_03804a20;
    SP_MAIN_WORK->romSize = 0x2c;
    SP_MAIN_WORK->romSizeMax = 0x2c;
    SP_MAIN_WORK->busy = 1;
    FUN_022c0a20(G_03804a48);
    while (SP_MAIN_WORK->busy != 0)
        SVC_Halt();
    SP_BOOT_INFO->unk08 = G_03804a20.unk20 << 3;

    Main_SetSyncFlags(0x4000);
    while ((SP_BOOT_INFO->syncFlags & 0x8000) == 0)
        SVC_WaitByLoop(0x1000);

    SP_MAIN_WORK->copyDest = 0x02000000;
    SP_MAIN_WORK->copyRemain = 0x2a0000;
    SP_BOOT_INFO->state = 3;
    clearCtrl = CPU_SET_FILL | (((unsigned int)(G_0380f600 - arenaLo) >> 2) & 0x1fffff);

    for (;;) {
        SP_MAIN_WORK->bootInfo = SP_BOOT_INFO;
        FUN_022c0a2c(1, 1);
        Main_GetBootState(); /* result unused */
        if (SP_MAIN_WORK->bootInfo->state == 3) {
            if (SP_MAIN_WORK->copyRemain != 0) {
                chunk = 0x30000;
                if (SP_MAIN_WORK->copyRemain < 0x30000)
                    chunk = SP_MAIN_WORK->copyRemain;
                zero0 = 0;
                SVC_CpuSetFast(&zero0, (void *)SP_MAIN_WORK->copyDest, CPU_SET_FILL | ((chunk / 4) & 0x1fffff));
                SP_MAIN_WORK->copyDest += chunk;
                SP_MAIN_WORK->copyRemain -= chunk;
            }
            if (SP_MAIN_WORK->copyRemain == 0)
                SP_BOOT_INFO->state = 2;
        } else if (SP_MAIN_WORK->bootInfo->state == 2) {
            if (SP_MAIN_WORK->nextState != 0) {
                SP_BOOT_INFO->state = SP_MAIN_WORK->nextState;
                SP_MAIN_WORK->nextState = 0;
            }
        } else if (SP_MAIN_WORK->bootInfo->state == 7 && SP_BOOT_INFO->resetCode == 7) {
            *(volatile unsigned short *)0x027ff810 = 6;
            Main_DisableIrq();
            FUN_022c0a38(0);
            Main_PatchBootEntry();
            zero1 = 0;
            SVC_CpuSetFast(&zero1, arenaLo, clearCtrl);
            for (dma = 0; dma <= 3; dma++)
                MI_StopDma(dma);
            zero2 = 0;
            SVC_CpuSetFast(&zero2, (void *)0x040000b0, CPU_SET_FILL | 0x23);
            zero3 = 0;
            SVC_CpuSetFast(&zero3, (void *)0x04000400, CPU_SET_FILL | 0x41);
            zero4 = 0;
            SVC_CpuSetFast(&zero4, (void *)0x04000508, CPU_SET_FILL | 5);
            REG_DISPSTAT = 0;
            REG_SPICNT = 0;
            REG_IPCFIFOCNT = 0x4008;
            REG_IPCSYNC = 0x2100;
            FUN_022c0a44();
        }
    }
}

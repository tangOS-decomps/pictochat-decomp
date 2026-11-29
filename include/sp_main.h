// State of the ARM7 component main (NitroSpMain) and its ROM copy thread.
#ifndef SP_MAIN_H
#define SP_MAIN_H

// Block the ARM9 and ARM7 share at 0x02fff860 across a reset.
typedef struct SpBootInfo {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;             // 0x08 loaded header halfword << 3
    unsigned char pad0c[0x0e];
    unsigned char patchInPlace;     // 0x1a
    unsigned char pad1b[5];
    unsigned int resetCode;         // 0x20 7 = reset now
    volatile unsigned int state;    // 0x24
    unsigned int lockFlag;          // 0x28 lock word guarding syncFlags
    unsigned short lockOwner;
    unsigned short lockExtension;
    unsigned int syncFlags;         // 0x30
} SpBootInfo;

#define SP_BOOT_INFO ((SpBootInfo *)0x02fff860)

typedef struct SpMainWork {
    int copyRemain;             // 0x00 bytes left to copy into the reload area
    int heap;                   // 0x04 heap handle made from the WRAM arena
    unsigned int unk08;
    unsigned int unk0c;
    void (*irqHandler)(void);   // 0x10 handler for IRQ bit 19
    unsigned int unk14;
    SpBootInfo *bootInfo;       // 0x18 always SP_BOOT_INFO
    unsigned int nextState;     // 0x1c state requested over PXI
    int cardLockId;             // 0x20
    int busy;                   // 0x24 copy thread still running
    unsigned int copyDest;      // 0x28
    unsigned int romPending;    // 0x2c
    unsigned int romSrc;        // 0x30
    unsigned int romDest;       // 0x34
    unsigned int romSize;       // 0x38
    unsigned int romSizeMax;    // 0x3c
} SpMainWork;

extern SpMainWork G_038049e0;
#define SP_MAIN_WORK (&G_038049e0)

#endif

// State of the ARM7 component main (NitroSpMain) and its ROM copy thread.
#ifndef SP_MAIN_H
#define SP_MAIN_H

typedef struct SpMainWork {
    unsigned int copyRemain;    // 0x00 bytes left to copy into the reload area
    int threadPrio;             // 0x04
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;         // 0x10 IRQ handler argument
    unsigned int unk14;
    void *bootInfo;             // 0x18 0x02fff860 shared boot block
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

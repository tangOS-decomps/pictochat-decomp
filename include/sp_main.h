// State of the ARM7 component main (NitroSpMain) and its ROM copy thread.
#ifndef SP_MAIN_H
#define SP_MAIN_H

#include "include/os_spinlock.h"

// ARM9/ARM7 handshake word and the lock word in front of it (lock ID 0xae is
// taken around every update, see Main_SetSyncFlags).
typedef struct SpSyncArea {
    OSLockWord lock;                // 0x00
    unsigned int flags;             // 0x08 NitroSpMain sets 0x4000, then waits for 0x8000
} SpSyncArea;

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
    SpSyncArea sync;                // 0x28
} SpBootInfo;

// The two halfwords NitroSpMain reads, changes and writes back through the
// helpers at 0x02300d10 / 0x02300d30 (FUN_022c08c0 / FUN_022c08d0) before
// OS_Init; the bit-fields are named by how it uses them (mode is set to 4
// with flag6, later back to 0).
typedef struct SpSettings {
    unsigned short mode : 4;
    unsigned short unk4 : 2;
    unsigned short flag6 : 1;
    unsigned short rest : 9;
    unsigned short extra;           // read on its own by the helper at 0x02300cc4
} SpSettings;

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

// decomp: module=arm7 addr=0x022c73a0 name=PXI_SetFifoRecvCallback
// flags: -O4,s
#include "include/nitro/pxi/fifo.h"

// Installs (or clears) the receive callback for `fifotag` and keeps this
// CPU's bit in the shared handle-checker mask in sync, with interrupts held
// off across the pair.
//
// The mask has to be reached through a plain pointer local rather than an
// extern array: with a symbol the compiler folds 0x380 of the 0x38c byte
// offset into the literal-pool word and uses `ldr rX, [base, #0xc]`, while the
// ROM keeps 0x02fffc00 whole in the pool and materialises 0x38c into a
// register (`movs #0xe3; lsls #2`) for a register-offset load.

#pragma thumb on

// Thumb veneers to OS_DisableInterrupts / OS_RestoreInterrupts.
extern u32 FUN_022c6f28(void);
extern void FUN_022c6f34(u32 state);

void PXI_SetFifoRecvCallback(PXIFifoTag fifotag, PXIFifoCallback callback)
{
    PXISystemWork *work = PXI_SYSTEM_WORK;
    u32 state;

    state = FUN_022c6f28();
    PXIi_FifoRecvCallbackTable[fifotag] = callback;
    if (callback != NULL) {
        work->pxiHandleChecker[PXI_PROC_ARM7] |= 1 << fifotag;
    } else {
        work->pxiHandleChecker[PXI_PROC_ARM7] &= ~(1 << fifotag);
    }
    FUN_022c6f34(state);
}

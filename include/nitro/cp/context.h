#ifndef NITRO_CP_CONTEXT_H
#define NITRO_CP_CONTEXT_H

// NitroSDK cp: the ARM9 divider and square-root units, and saving their
// state across a thread switch.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

// State of the divider and square-root units, saved with each ARM9 thread.
typedef struct CPContext {
    u64 div_numer;              // 0x00
    u64 div_denom;              // 0x08
    u64 sqrt;                   // 0x10
    u16 div_mode;               // 0x18
    u16 sqrt_mode;              // 0x1a
} CPContext;

void CP_SaveContext(CPContext *context);
void CPi_RestoreContext(const CPContext *context);

#ifdef __cplusplus
}
#endif

#endif // NITRO_CP_CONTEXT_H

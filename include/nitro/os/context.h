#ifndef NITRO_OS_CONTEXT_H
#define NITRO_OS_CONTEXT_H

// NitroSDK os/context: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/os_thread.h"

#ifdef __cplusplus
extern "C" {
#endif

void OS_InitContext(OSContext *context, void (*newpc)(void *), void *newsp);
void OS_LoadContext(OSContext *context);
int OS_SaveContext(OSContext *context);
void OSi_DisplayExContext(void);
void OSi_GetAndDisplayContext(void);
void OSi_SetExContext(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_CONTEXT_H

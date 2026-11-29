#ifndef NITRO_CP_CONTEXT_H
#define NITRO_CP_CONTEXT_H

// NitroSDK cp/context: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void CP_SaveContext(void *out);

#ifdef __cplusplus
}
#endif

#endif // NITRO_CP_CONTEXT_H

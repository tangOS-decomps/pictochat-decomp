#ifndef NITRO_OS_VALARM_H
#define NITRO_OS_VALARM_H

// NitroSDK os/valarm: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

void OS_CancelVAlarm(int *work);
void OS_InitVAlarm(void);
void OSi_WaitVCount0(void);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_VALARM_H

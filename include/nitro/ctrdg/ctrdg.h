#ifndef NITRO_CTRDG_CTRDG_H
#define NITRO_CTRDG_CTRDG_H

// NitroSDK ctrdg/ctrdg: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

#include "include/nds/types.h"
#include "include/ctrdg_common.h"

#ifdef __cplusplus
extern "C" {
#endif

void CTRDG_Init(void);
int CTRDG_IsExisting(void);
void CTRDGi_InitModuleInfo(void);
void CTRDGi_InitTaskInfo(CTRDGTaskInfo *pt);
void CTRDGi_InitTaskThread(CTRDGiTaskWork *work);
void CTRDGi_SendtoPxi(u32 data);
void CTRDGi_TaskThread(void *arg);

#ifdef __cplusplus
}
#endif

#endif // NITRO_CTRDG_CTRDG_H

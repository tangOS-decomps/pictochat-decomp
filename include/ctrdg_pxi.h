#ifndef CTRDG_PXI_H
#define CTRDG_PXI_H

// NitroSDK ctrdg.c: start-up of the Game Pak library and the PXI handlers
// for the module info request, pull-out reports and the PHI clock answer.

#include "include/ctrdg_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NULL
#define NULL 0
#endif

#define PXI_FIFO_TAG_CTRDG 0xd
#define PXI_FIFO_TAG_CTRDG_PHI 0x11
#define PXI_PROC_ARM7 1

#define CTRDG_PXI_COMMAND_MASK 0x3f
#define CTRDG_PXI_COMMAND_INIT_MODULE_INFO 0x01
#define CTRDG_PXI_COMMAND_PULLED_OUT 0x11

// Return TRUE to terminate at once.
typedef BOOL (*CTRDGPulledOutCallback)(void);

typedef struct CTRDGiStatics {
    u32 unk_00;
    u32 phiWait;                    // 0x04: cleared when the ARM7 answers on the PHI tag
    u32 initialized;                // 0x08
    u32 isPulledOut;                // 0x0c
    u32 unk_10;
    u32 unk_14;
    CTRDGPulledOutCallback callback;    // 0x18: set by the program
} CTRDGiStatics;

extern CTRDGiStatics G_023c1320;
#define CTRDGi_Statics G_023c1320

// The ARM7's answer flag and, after it, the lock ID of CTRDGWork.
typedef struct CTRDGiPxiWork {
    vu16 moduleInfoReady;           // set when the ARM7 has filled in the module info
    u16 lockID;
} CTRDGiPxiWork;

extern CTRDGiPxiWork G_023c1310;
#define CTRDGi_ModuleInfoReady G_023c1310.moduleInfoReady

void CTRDG_Init(void);
void CTRDGi_InitCommon(void);
void CTRDG_Enable(BOOL enable);
void CTRDG_TerminateForPulledOut(void);
void CTRDGi_CallbackForInitModuleInfo(u32 tag, u32 data, BOOL err);
void CTRDGi_PulledOutCallback(u32 tag, u32 data, BOOL err);
void CTRDGi_CallbackForSetPhi(u32 tag, u32 data, BOOL err);

#ifdef __cplusplus
}
#endif

#endif // CTRDG_PXI_H

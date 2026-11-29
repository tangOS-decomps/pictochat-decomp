#ifndef CARD_PULLOUT_H
#define CARD_PULLOUT_H

// NitroSDK card_pullOut.c: the ARM7 reports over PXI when the card is pulled
// out or the slot is reset.

#include "include/nds/types.h"

#ifndef NULL
#define NULL 0
#endif
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define PXI_FIFO_TAG_PULLED_OUT 0xe

#define CARD_PXI_COMMAND_MASK 0x3f
#define CARD_PXI_COMMAND_RESET_SLOT 0x02
#define CARD_PXI_COMMAND_PULLED_OUT 0x11

// Events for CARDi_NotifyEvent.
#define CARD_EVENT_PULLEDOUT 1
#define CARD_EVENT_SLOTRESET 2

// Return TRUE to terminate at once, FALSE to let the program do it.
typedef int (*CARDPulledOutCallback)(void);

typedef struct CARDiPullOutStatics {
    u32 slotResetCount;             // 0x00
    u32 isPulledOut;                // 0x04
    CARDPulledOutCallback callback; // 0x08: set by the program
} CARDiPullOutStatics;

extern CARDiPullOutStatics G_023c1300;
#define CARDi_PullOut G_023c1300

void CARD_InitPulledOutCallback(void);
void CARDi_PulledOutCallback(u32 tag, u32 data, int err);
void CARDi_NotifyEvent(u32 event, void *arg);
void CARD_TerminateForPulledOut(void);

#ifdef __cplusplus
}
#endif

#endif // CARD_PULLOUT_H

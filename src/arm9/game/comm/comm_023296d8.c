// flags: -O4,p
#include "include/comm_link.h"
#include "include/comm_channel.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/tick.h"
#include "include/comm_state.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"
#include "include/game_common.h"
#include "include/nitro/mi/memory.h"

#pragma push
#pragma optimize_for_size on

#define COMM_WORK_SIZE 0xf00
#define COMM_WORK_ALIGN 0x20

BOOL Comm_Init(u16 unk, void *(*alloc)(u32 size, int align), void (*free)(void *block))
{
    OS_InitTick();
    OS_InitAlarm();
    G_023bd5e0.retryCount = 0;
    if (Comm_GetState() == 0) {
        G_023bd5e0.dmaNo = unk;
        G_023bd5e0.alloc = alloc;
        G_023bd5e0.free = free;
        G_023bd5e0.endMode = TRUE;
        G_023bd5e0.work = alloc(COMM_WORK_SIZE, COMM_WORK_ALIGN);
        if (Comm_InitializeWM()) {
            CommChannels_Init(4, 8);
            CommLink_Init();
            return TRUE;
        }
        Comm_Release();
    }
    return FALSE;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Comm_ScheduleReset(void)
{
    G_023bd5e0.endMode = TRUE;
    if (Comm_GetState() == 1 || (Comm_GetState() >= COMM_STATE_FAILED && Comm_GetState() != COMM_STATE_ENDED)) {
        Comm_RequestReset();
        return;
    }
    if (Comm_GetState() != 0 && Comm_GetState() != 11 && Comm_GetState() < COMM_STATE_FAILED) {
        G_023bd5e0.request = 1;
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Comm_ScheduleEnd(void)
{
    G_023bd5e0.endMode = FALSE;
    if (Comm_GetState() == 1 || (Comm_GetState() >= COMM_STATE_FAILED && Comm_GetState() != COMM_STATE_ENDED)) {
        Comm_RequestEnd();
        return;
    }
    if (Comm_GetState() == 11) {
        Comm_Release();
        Comm_SetState(0);
        return;
    }
    if (Comm_GetState() != 0 && Comm_GetState() < COMM_STATE_FAILED) {
        G_023bd5e0.request = 2;
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define COMM_STATE_IDLE 0
#define COMM_STATE_STOPPED 11

void Comm_StopAndWait(void)
{
    if (Comm_GetState() == COMM_STATE_STOPPED) {
        return;
    }
    Comm_LeaveRoom();
    Comm_WaitForReady(1);
    if (Comm_GetState() == COMM_STATE_IDLE) {
        return;
    }
    Comm_RequestStop();
    while (Comm_GetState() != COMM_STATE_STOPPED) {
    }
}
#pragma pop

void Comm_Start(void)
{
    G_023bd5e0.endMode = 1;
    Comm_InitializeWM();
    Comm_WaitForReady(FALSE);
}

#pragma push
#pragma optimize_for_size on

/* Carries out a pending request; TRUE when something was busy or done. */
BOOL Comm_HandleRequest(void)
{
    BOOL handled = FALSE;

    if (G_023bd5e0.busy != 0) {
        handled = TRUE;
    } else {
        switch (G_023bd5e0.request) {
        case 1:
            Comm_RequestReset();
            handled = TRUE;
            break;
        case 2:
            Comm_RequestEnd();
            handled = TRUE;
            break;
        case 3:
            Comm_RequestStop();
            handled = TRUE;
            break;
        }
    }
    return handled;
}
#pragma pop

// Clears G_023bd5e0.endMode and re-arms the Comm_OnBeginRequest callback,
// but only while Comm_GetState reports active.

void Comm_RequestEnd(void)
{
    if (Comm_GetState() != 0) {
        G_023bd5e0.endMode = 0;
        Comm_BeginRequest(Comm_OnBeginRequest, 1);
    }
}

// The Comm_RequestEnd shape, setting the state word to 0xb instead of clearing it.

void Comm_RequestStop(void)
{
    if (Comm_GetState() != 0) {
        G_023bd5e0.endMode = 0xb;
        Comm_BeginRequest(Comm_OnBeginRequest, 1);
    }
}

#pragma push
#pragma optimize_for_size on

void Comm_Release(void)
{
    G_023bd5e0.free(G_023bd5e0.work);
    CommLink_Release();
    CommChannels_Release();
    G_023bd5e0.alloc = NULL;
    G_023bd5e0.free = NULL;
}
#pragma pop

// Registers Comm_OnBeginRequest through Comm_BeginRequest when Comm_GetState reports
// non-zero - the callback-pool-word shape of Comm_EndWMScan.

void Comm_RequestReset(void)
{
    if (Comm_GetState() != 0) Comm_BeginRequest(Comm_OnBeginRequest, 1);
}

#define COMM_WAIT_TIMEOUT_MS 2000
#define TICKS_PER_64MS       0x82ea   /* (ticks << 6) / this = milliseconds */

void Comm_WaitForReady(BOOL stateZeroEndsWait)
{
    u64 start = OS_GetTick();

    while (Comm_GetState() != 1 && (!stateZeroEndsWait || Comm_GetState() != 0)) {
        if (Comm_GetState() == COMM_STATE_ENDED) {
            return;
        }
        if (!stateZeroEndsWait && Comm_GetState() == 0) {
            Comm_SetState(COMM_STATE_ENDED);
            return;
        }
        if (((OS_GetTick() - start) << 6) / TICKS_PER_64MS > COMM_WAIT_TIMEOUT_MS || Comm_GetState() >= COMM_STATE_FAILED) {
            G_023bd5e0.busy = 0;
            Comm_RequestReset();
            Comm_SetState(2);
            start = OS_GetTick();
        }
    }
}

int Comm_GetState(void)
{
    return G_023bd5e0.state;
}

#pragma push
#pragma optimize_for_size on

#define COMM_STATUS_SIZE 0x7d0

/* The WM status block the ARM7 keeps up to date, freshly read from memory. */
WMStatus *Comm_GetStatusBuffer(void)
{
    DC_InvalidateRange(G_023bd5e0.work->status, COMM_STATUS_SIZE);
    return G_023bd5e0.work->status;
}
#pragma pop

/* This console's MAC address, or NULL before WM is up. */
const u8 *Comm_GetMacAddress(void)
{
    if (Comm_GetState() == 0) {
        return NULL;
    }
    return G_023bd5e0.macAddress;
}

#pragma push
#pragma optimize_for_size on

int Comm_GetLinkLevel(void)
{
    if (Comm_GetState() == 0 || Comm_GetState() >= COMM_STATE_FAILED) {
        return 5;
    }
    if (Comm_GetState() == 7 || Comm_GetState() == 6) {
        switch (WM_GetLinkLevel()) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        }
        return 5;
    }
    return 4;
}
#pragma pop

int FUN_02329a08(void *p) {
    if (p != 0) {
        unsigned char v = *((unsigned char *)p + 0xa);
        switch (v) {
            case 0: return 0;
            case 1: return 1;
            case 2: return 2;
            case 3: return 3;
        }
    }
    return 5;
}

u8 Comm_GetBeaconMemberCount(const u8 *beacon)
{
    u8 info[8];

    if (beacon != NULL) {
        MI_CpuCopy8(beacon + 0x70, info, sizeof(info));
        return info[5];
    }
    return 0;
}

int Comm_InitializeWM(void)
{
    WMCallbackFunc cb = Comm_OnInitialized;
    int result;

    do {
        result = WM_Initialize(G_023bd5e0.work, cb, G_023bd5e0.dmaNo);
    } while (result == WM_ERRCODE_WM_DISABLE);

    if (result != WM_ERRCODE_OPERATING) {
        Comm_SetState(0);
        return 0;
    }
    return 1;
}

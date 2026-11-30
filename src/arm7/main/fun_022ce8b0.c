// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

void FUN_022cfa44(void *msg)
{
    u32 state = FUN_037cb520();
    FUN_037ca570(wmspW.arenaId, wmspW.heapHandle, msg);
    FUN_037cb534(state);
}

int FUN_022cfa7c(int a) {
    int v = a >> 2;
    if ((a & 2) == 0) v += 0x19;
    return v & 0xff;
}

void FUN_022cfa90(void)
{
    WMStatus *status = wmspW.status;
    WMRequestSlot *req = FUN_022ce718();
    int r;
    if (req != NULL) {
        req->apiid = 0x2d;
        req->arg[0] = status->mp_prevPollBitmap;
        r = FUN_037c9e90(&wmspW.requestQ, req, 0);
    } else {
        r = 0;
    }
    if (r != 0) {
        status->mp_resumeFlag = 1;
        return;
    }
    u16 *ind = FUN_037d14bc();
    ind[0] = 0x80;
    ind[1] = 8;
    ind[2] = 0x16;
    ind[3] = 0x2d;
    FUN_037d1464(ind);
}

void FUN_022cfb24(int param)
{
    WMRequestSlot *req = FUN_022ce718();
    WMSPWork *w = &wmspW;
    int r;
    if (req != NULL) {
        req->apiid = 0x2b;
        req->arg[0] = param;
        r = FUN_037c9e90(&w->requestQ, req, 0);
    } else {
        r = 0;
    }
    if (r == 0) {
        if (w->wm7buf != NULL) {
            u16 *ind = FUN_037d14bc();
            ind[0] = 0x80;
            ind[1] = 8;
            ind[2] = 0x16;
            ind[3] = 0x2b;
            FUN_037d1464(ind);
        }
    }
}

void FUN_022cfba4(void)
{
    WMSPWork *w = &wmspW;
    WlRequest *msg = FUN_037ca460(wmspW.arenaId, wmspW.heapHandle, 0x40);

    msg->code = 0x185;
    msg->length = 0;
    if (FUN_037c9e90(&wmspW.wlIndicationQ, msg, 0) == 0) {
        FUN_022cfa44(msg);
        if (w->wm7buf != NULL) {
            u16 *ind = FUN_037d14bc();
            ind[0] = 0x80;
            ind[1] = 8;
            ind[2] = 0x16;
            ind[3] = 0x80;
            FUN_037d1464(ind);
        }
    }
}

void FUN_022cfc48(void)
{
    WMRequestSlot *req = FUN_022ce718();
    WMStatus *status = wmspW.status;
    status->mp_vsyncOrderedFlag = 0;
    status->mp_vsyncFlag = 0;
    WMSPWork *w = &wmspW;
    status->mp_newFrameFlag = 0;
    int r;
    if (req != NULL) {
        req->apiid = 0x2c;
        r = FUN_037c9e90(&w->requestQ, req, 0);
    } else {
        r = 0;
    }
    if (r == 0) {
        if (w->wm7buf != NULL) {
            u16 *ind = FUN_037d14bc();
            ind[0] = 0x80;
            ind[1] = 8;
            ind[2] = 0x16;
            ind[3] = 0x2c;
            FUN_037d1464(ind);
        }
    }
}

// Creates the two wm_sp alarms (OS_CreateAlarm on the OSAlarms at 0x03807204
// and 0x038071d8).
void FUN_022cfcd8(void)
{
    FUN_037cabc0((OSAlarm *)0x03807204);
    FUN_037cabc0((OSAlarm *)0x038071d8);
}

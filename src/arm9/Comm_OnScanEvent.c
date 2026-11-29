// decomp: module=unk_autoload_0 addr=0x0232a0e4 name=Comm_OnScanEvent
#include "include/comm_scan.h"
#include "include/nitro/os/alarm.h"

#define OS_MilliSecondsToTicks(ms) (((u64)(ms) * 33514) / 64)

BOOL Comm_HandleRequest(void);
void Comm_SetState(int state);
BOOL Comm_RunPhase(void);
void Comm_OnScanResult(const WMStartScanCallback *scan);
void CommChannels_OnScanAlarm(void *arg);

void Comm_OnScanEvent(void *arg)
{
    const WMStartScanCallback *cb = arg;

    if (!Comm_HandleRequest()) {
        if (cb->errcode == 0) {
            if (G_023bd60c.scanAlarmPending != 0 && (s32)G_023bd60c.scanAlarmMs > 0) {
                G_023bd60c.scanAlarmPending = 0;
                OS_CancelAlarm(&G_023bd60c.scanAlarm);
                OS_SetAlarm(&G_023bd60c.scanAlarm, OS_MilliSecondsToTicks((s32)G_023bd60c.scanAlarmMs),
                            CommChannels_OnScanAlarm, NULL);
            }
            if (cb->state != COMM_SCAN_STATE_START) {
                if (cb->state == COMM_SCAN_STATE_FOUND) {
                    Comm_OnScanResult(cb);
                }
            } else {
                Comm_RunPhase();
            }
        } else {
            Comm_SetState(12);
        }
    }
}

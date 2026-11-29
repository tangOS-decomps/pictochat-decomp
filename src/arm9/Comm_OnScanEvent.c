// decomp: module=unk_autoload_0 addr=0x0232a0e4 name=Comm_OnScanEvent
#include "include/comm_state.h"

#define OS_MilliSecondsToTicks(ms) (((u64)(ms) * 33514) / 64)

/* Laid out like WMStartScanCallback. */
typedef struct {
    u16 command;
    u16 result;
    u16 unk_4;
    u16 unk_6;
    u16 state;
} CommScanArg;

enum {
    COMM_SCAN_STATE_START = 4,
    COMM_SCAN_STATE_FOUND = 5
};

BOOL Comm_HandleRequest(void);
void Comm_SetState(int state);
BOOL Comm_RunPhase(void);
void Comm_OnScanResult(void *result);
void CommChannels_OnScanAlarm(void *arg);
void OS_CancelAlarm(void *alarm);
void OS_SetAlarm(void *alarm, u64 ticks, void (*handler)(void *arg), void *arg);

void Comm_OnScanEvent(CommScanArg *arg)
{
    if (!Comm_HandleRequest()) {
        if (arg->result == 0) {
            if (G_023bd60c.unk_28 != 0 && (s32)G_023bd60c.unk_2c > 0) {
                G_023bd60c.unk_28 = 0;
                OS_CancelAlarm(G_023bd60c.alarm_60);
                OS_SetAlarm(G_023bd60c.alarm_60, OS_MilliSecondsToTicks((s32)G_023bd60c.unk_2c),
                            CommChannels_OnScanAlarm, NULL);
            }
            if (arg->state != COMM_SCAN_STATE_START) {
                if (arg->state == COMM_SCAN_STATE_FOUND) {
                    Comm_OnScanResult(arg);
                }
            } else {
                Comm_RunPhase();
            }
        } else {
            Comm_SetState(12);
        }
    }
}

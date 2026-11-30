// flags: -O4,p
#include "include/rtc.h"
#include "include/pxi_fifo.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/rtc/rtc.h"
#include "include/nitro/os/interrupt.h"

#pragma push
// One-time setup: clear the request state and hook PXI tag 5 once the
// ARM7 side is listening.

#pragma thumb on

void RTC_Init(void)
{
    if (G_023c35a0.initialized) {
        return;
    }
    G_023c35a0.initialized = TRUE;

    G_023c35a0.lock = RTC_LOCK_OFF;
    G_023c35a0.callback = NULL;
    G_023c35a0.interrupt = NULL;
    G_023c35a0.buffer[0] = NULL;
    G_023c35a0.buffer[1] = NULL;

    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_RTC, PXI_PROC_ARM7)) {
    }
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_RTC, (PXIFifoCallback)RtcCommonCallback);
}
#pragma pop

#pragma push
// Starts reading the date and time; the converted values land in *date and
// *time when the ARM7 answers.

#pragma thumb on

RTCResult RTC_GetDateTimeAsync(RTCDate *date, RTCTime *time, RTCCallback callback, void *arg)
{
    u32 enabled;

    enabled = OS_DisableInterrupts();
    if (G_023c35a0.lock != RTC_LOCK_OFF) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    G_023c35a0.lock = RTC_LOCK_ON;
    OS_RestoreInterrupts(enabled);

    G_023c35a0.sequence = RTC_SEQ_GET_DATETIME;
    G_023c35a0.index = 0;
    G_023c35a0.buffer[0] = date;
    G_023c35a0.buffer[1] = time;
    G_023c35a0.callback = callback;
    G_023c35a0.callbackArg = arg;

    if (RTCi_ReadRawDateTimeAsync()) {
        return RTC_RESULT_SUCCESS;
    }
    G_023c35a0.lock = RTC_LOCK_OFF;
    return RTC_RESULT_SEND_ERROR;
}
#pragma pop

#pragma push
// Synchronous RTC_GetDateTimeAsync.

#pragma thumb on

RTCResult RTC_GetDateTime(RTCDate *date, RTCTime *time)
{
    G_023c35a0.commonResult = RTC_GetDateTimeAsync(date, time, RtcGetResultCallback, NULL);
    if (G_023c35a0.commonResult == RTC_RESULT_SUCCESS) {
        RtcWaitBusy();
    }
    return G_023c35a0.commonResult;
}
#pragma pop

#pragma push
// Starts writing the clock adjust register.

#pragma thumb on

RTCResult RTCi_SetRegAdjustAsync(const RTCRawAdjust *adjust, RTCCallback callback, void *arg)
{
    u32 enabled;

    ((RTCRawAdjust *)&HW_RTC_RAW_DATA[1])->adjust = adjust->adjust;

    enabled = OS_DisableInterrupts();
    if (G_023c35a0.lock != RTC_LOCK_OFF) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    G_023c35a0.lock = RTC_LOCK_ON;
    OS_RestoreInterrupts(enabled);

    G_023c35a0.sequence = RTC_SEQ_SET_REG_ADJUST;
    G_023c35a0.index = 0;
    G_023c35a0.callback = callback;
    G_023c35a0.callbackArg = arg;

    if (RTCi_WriteRawAdjustAsync()) {
        return RTC_RESULT_SUCCESS;
    }
    G_023c35a0.lock = RTC_LOCK_OFF;
    return RTC_RESULT_SEND_ERROR;
}
#pragma pop

#pragma push
// Synchronous RTCi_SetRegAdjustAsync.

#pragma thumb on

RTCResult RTCi_SetRegAdjust(const RTCRawAdjust *adjust)
{
    G_023c35a0.commonResult = RTCi_SetRegAdjustAsync(adjust, RtcGetResultCallback, NULL);
    if (G_023c35a0.commonResult == RTC_RESULT_SUCCESS) {
        RtcWaitBusy();
    }
    return G_023c35a0.commonResult;
}
#pragma pop

#pragma push
// Starts switching one of the two alarms on or off. Status2 is read first;
// RtcCommonCallback then patches the enable bit and writes it back.

#pragma thumb on

RTCResult RTC_SetAlarmStatusAsync(RTCAlarmChan chan, const RTCAlarmStatus *status, RTCCallback callback, void *arg)
{
    u32 enabled;

    if (chan >= RTC_ALARM_CHAN_MAX) {
        return RTC_RESULT_ILLEGAL_PARAMETER;
    }
    if (*status > RTC_ALARM_STATUS_ON) {
        return RTC_RESULT_ILLEGAL_PARAMETER;
    }

    enabled = OS_DisableInterrupts();
    if (G_023c35a0.lock != RTC_LOCK_OFF) {
        OS_RestoreInterrupts(enabled);
        return RTC_RESULT_BUSY;
    }
    G_023c35a0.lock = RTC_LOCK_ON;
    OS_RestoreInterrupts(enabled);

    switch (chan) {
    case RTC_ALARM_CHAN_1:
        G_023c35a0.sequence = RTC_SEQ_SET_ALARM1_STATUS;
        break;
    case RTC_ALARM_CHAN_2:
        G_023c35a0.sequence = RTC_SEQ_SET_ALARM2_STATUS;
        break;
    }
    G_023c35a0.index = 0;
    G_023c35a0.buffer[0] = (void *)status;
    G_023c35a0.callback = callback;
    G_023c35a0.callbackArg = arg;

    if (RTCi_ReadRawStatus2Async()) {
        return RTC_RESULT_SUCCESS;
    }
    G_023c35a0.lock = RTC_LOCK_OFF;
    return RTC_RESULT_SEND_ERROR;
}
#pragma pop

#pragma push
// Synchronous RTC_SetAlarmStatusAsync.

#pragma thumb on

RTCResult RTC_SetAlarmStatus(RTCAlarmChan chan, const RTCAlarmStatus *status)
{
    G_023c35a0.commonResult = RTC_SetAlarmStatusAsync(chan, status, RtcGetResultCallback, NULL);
    if (G_023c35a0.commonResult == RTC_RESULT_SUCCESS) {
        RtcWaitBusy();
    }
    return G_023c35a0.commonResult;
}
#pragma pop

#pragma push
// PXI receive callback for the RTC: converts the raw registers the ARM7 read
// into the caller's buffers, runs the second step of two-step sequences, and
// finishes the request.

#pragma thumb on

#define RTC_PXI_RESULT_SUCCESS          0
#define RTC_PXI_RESULT_INVALID_COMMAND  1
#define RTC_PXI_RESULT_ILLEGAL_STATUS   2
#define RTC_PXI_RESULT_BUSY             3
#define RTC_PXI_RESULT_FATAL_ERROR      4

#define RTC_INTERRUPT_MODE_NONE   0
#define RTC_INTERRUPT_MODE_ALARM  4

#define RTC_ALARM_ENABLE_NONE    0
#define RTC_ALARM_ENABLE_WEEK    1
#define RTC_ALARM_ENABLE_HOUR    2
#define RTC_ALARM_ENABLE_MINUTE  4

typedef struct RTCRawDate {
    u32 year:8;
    u32 month:5;
    u32 dummy0:3;
    u32 day:6;
    u32 dummy1:2;
    u32 week:3;
    u32 dummy2:5;
} RTCRawDate;

typedef struct RTCRawTime {
    u32 hour:6;
    u32 afternoon:1;
    u32 dummy0:1;
    u32 minute:7;
    u32 dummy1:1;
    u32 second:7;
    u32 dummy2:9;
} RTCRawTime;

typedef struct RTCRawStatus2 {
    u16 intr_mode:4;
    u16 dummy0:2;
    u16 intr2_mode:1;
    u16 test:1;
    u16 dummy1:8;
} RTCRawStatus2;

typedef struct RTCRawAlarm {
    u32 week:3;
    u32 dummy0:4;
    u32 we:1;
    u32 hour:6;
    u32 afternoon:1;
    u32 he:1;
    u32 minute:7;
    u32 me:1;
    u32 dummy2:8;
} RTCRawAlarm;

typedef struct RTCRawData {
    union {
        struct {
            RTCRawDate date;
            RTCRawTime time;
        } t;
        struct {
            u16 status1;
            RTCRawStatus2 status2;
            RTCRawAlarm alarm;
        } a;
    };
} RTCRawData;

typedef struct RTCAlarmParam {
    u32 week;
    u32 hour;
    u32 minute;
    u32 enable;
} RTCAlarmParam;

#define RTC_RAW ((RTCRawData *)HW_RTC_RAW_DATA)

void RtcCommonCallback(int tag, u32 data, BOOL err)
{
    RTCResult retval;
    u8 command;
    u8 result;
    RTCCallback cb;

    if (err) {
        // The ARM7 side is gone: fail whatever was pending.
        if (G_023c35a0.index != 0) {
            G_023c35a0.index = 0;
        }
        if (G_023c35a0.lock != RTC_LOCK_OFF) {
            G_023c35a0.lock = RTC_LOCK_OFF;
        }
        if (G_023c35a0.callback != NULL) {
            cb = G_023c35a0.callback;
            G_023c35a0.callback = NULL;
            cb(RTC_RESULT_FATAL_ERROR, G_023c35a0.callbackArg);
        }
        return;
    }

    command = (u8)((data & RTC_PXI_COMMAND_MASK) >> RTC_PXI_COMMAND_SHIFT);
    result = (u8)(data & RTC_PXI_RESULT_MASK);

    // Alarm interrupt forwarded by the ARM7.
    if (command == RTC_PXI_COMMAND_INTERRUPT) {
        if (G_023c35a0.interrupt != NULL) {
            G_023c35a0.interrupt();
        }
        return;
    }

    if (result == RTC_PXI_RESULT_SUCCESS) {
        retval = RTC_RESULT_SUCCESS;
        switch (G_023c35a0.sequence) {
        case RTC_SEQ_GET_DATE: {
            RTCDate *date = (RTCDate *)G_023c35a0.buffer[0];

            date->year = RtcBCD2HEX(RTC_RAW->t.date.year);
            date->month = RtcBCD2HEX(RTC_RAW->t.date.month);
            date->day = RtcBCD2HEX(RTC_RAW->t.date.day);
            date->week = RtcGetDayOfWeek(date);
            break;
        }
        case RTC_SEQ_GET_TIME: {
            RTCTime *time = (RTCTime *)G_023c35a0.buffer[0];

            time->hour = RtcBCD2HEX(RTC_RAW->t.time.hour);
            time->minute = RtcBCD2HEX(RTC_RAW->t.time.minute);
            time->second = RtcBCD2HEX(RTC_RAW->t.time.second);
            break;
        }
        case RTC_SEQ_GET_DATETIME: {
            RTCDate *date = (RTCDate *)G_023c35a0.buffer[0];
            RTCTime *time;

            date->year = RtcBCD2HEX(RTC_RAW->t.date.year);
            date->month = RtcBCD2HEX(RTC_RAW->t.date.month);
            date->day = RtcBCD2HEX(RTC_RAW->t.date.day);
            date->week = RtcGetDayOfWeek(date);

            time = (RTCTime *)G_023c35a0.buffer[1];
            time->hour = RtcBCD2HEX(RTC_RAW->t.time.hour);
            time->minute = RtcBCD2HEX(RTC_RAW->t.time.minute);
            time->second = RtcBCD2HEX(RTC_RAW->t.time.second);
            break;
        }
        case RTC_SEQ_SET_DATE:
        case RTC_SEQ_SET_TIME:
        case RTC_SEQ_SET_DATETIME:
            break;
        case RTC_SEQ_GET_ALARM1_STATUS: {
            RTCAlarmStatus *status = (RTCAlarmStatus *)G_023c35a0.buffer[0];

            if (RTC_RAW->a.status2.intr_mode == RTC_INTERRUPT_MODE_ALARM) {
                *status = RTC_ALARM_STATUS_ON;
            } else {
                *status = RTC_ALARM_STATUS_OFF;
            }
            break;
        }
        case RTC_SEQ_GET_ALARM2_STATUS: {
            RTCAlarmStatus *status = (RTCAlarmStatus *)G_023c35a0.buffer[0];

            if (RTC_RAW->a.status2.intr2_mode) {
                *status = RTC_ALARM_STATUS_ON;
            } else {
                *status = RTC_ALARM_STATUS_OFF;
            }
            break;
        }
        case RTC_SEQ_GET_ALARM_PARAM: {
            RTCAlarmParam *param = (RTCAlarmParam *)G_023c35a0.buffer[0];

            param->week = RTC_RAW->a.alarm.week;
            param->hour = RtcBCD2HEX(RTC_RAW->a.alarm.hour);
            param->minute = RtcBCD2HEX(RTC_RAW->a.alarm.minute);
            param->enable = RTC_ALARM_ENABLE_NONE;
            if (RTC_RAW->a.alarm.we) {
                param->enable += RTC_ALARM_ENABLE_WEEK;
            }
            if (RTC_RAW->a.alarm.he) {
                param->enable += RTC_ALARM_ENABLE_HOUR;
            }
            if (RTC_RAW->a.alarm.me) {
                param->enable += RTC_ALARM_ENABLE_MINUTE;
            }
            break;
        }
        case RTC_SEQ_SET_ALARM1_STATUS:
            // Step 0 read status2; patch the alarm 1 mode and write it back.
            if (G_023c35a0.index == 0) {
                if (*(RTCAlarmStatus *)G_023c35a0.buffer[0] == RTC_ALARM_STATUS_ON) {
                    if (RTC_RAW->a.status2.intr_mode != RTC_INTERRUPT_MODE_ALARM) {
                        G_023c35a0.index++;
                        RTC_RAW->a.status2.intr_mode = RTC_INTERRUPT_MODE_ALARM;
                        if (!RTCi_WriteRawStatus2Async()) {
                            G_023c35a0.index = 0;
                            retval = RTC_RESULT_SEND_ERROR;
                        }
                    }
                } else {
                    if (RTC_RAW->a.status2.intr_mode != RTC_INTERRUPT_MODE_NONE) {
                        G_023c35a0.index++;
                        RTC_RAW->a.status2.intr_mode = RTC_INTERRUPT_MODE_NONE;
                        if (!RTCi_WriteRawStatus2Async()) {
                            G_023c35a0.index = 0;
                            retval = RTC_RESULT_SEND_ERROR;
                        }
                    }
                }
            } else {
                G_023c35a0.index = 0;
            }
            break;
        case RTC_SEQ_SET_ALARM2_STATUS:
            if (G_023c35a0.index == 0) {
                if (*(RTCAlarmStatus *)G_023c35a0.buffer[0] == RTC_ALARM_STATUS_ON) {
                    if (!RTC_RAW->a.status2.intr2_mode) {
                        G_023c35a0.index++;
                        RTC_RAW->a.status2.intr2_mode = 1;
                        if (!RTCi_WriteRawStatus2Async()) {
                            G_023c35a0.index = 0;
                            retval = RTC_RESULT_SEND_ERROR;
                        }
                    }
                } else {
                    if (RTC_RAW->a.status2.intr2_mode) {
                        G_023c35a0.index++;
                        RTC_RAW->a.status2.intr2_mode = 0;
                        if (!RTCi_WriteRawStatus2Async()) {
                            G_023c35a0.index = 0;
                            retval = RTC_RESULT_SEND_ERROR;
                        }
                    }
                }
            } else {
                G_023c35a0.index = 0;
            }
            break;
        case RTC_SEQ_SET_ALARM1_PARAM:
        case RTC_SEQ_SET_ALARM2_PARAM:
        case RTC_SEQ_SET_HOUR_FORMAT:
        case RTC_SEQ_SET_REG_STATUS2:
        case RTC_SEQ_SET_REG_ADJUST:
            break;
        default:
            retval = RTC_RESULT_INVALID_COMMAND;
            G_023c35a0.index = 0;
            break;
        }
    } else {
        G_023c35a0.index = 0;
        switch (result) {
        case RTC_PXI_RESULT_INVALID_COMMAND:
            retval = RTC_RESULT_INVALID_COMMAND;
            break;
        case RTC_PXI_RESULT_ILLEGAL_STATUS:
            retval = RTC_RESULT_ILLEGAL_STATUS;
            break;
        case RTC_PXI_RESULT_BUSY:
            retval = RTC_RESULT_BUSY;
            break;
        case RTC_PXI_RESULT_FATAL_ERROR:
        default:
            retval = RTC_RESULT_FATAL_ERROR;
            break;
        }
    }

    // A sequence still in progress keeps the lock until its last step.
    if (G_023c35a0.index == 0) {
        if (G_023c35a0.lock != RTC_LOCK_OFF) {
            G_023c35a0.lock = RTC_LOCK_OFF;
        }
        if (G_023c35a0.callback != NULL) {
            cb = G_023c35a0.callback;
            G_023c35a0.callback = NULL;
            cb(retval, G_023c35a0.callbackArg);
        }
    }
}
#pragma pop

#pragma push
// Converts up to eight packed BCD digits to binary. Returns 0 if any digit
// is not 0-9.

#pragma thumb on

u32 RtcBCD2HEX(u32 bcd)
{
    u32 hex = 0;
    s32 i;
    s32 w;

    for (i = 0; i < 8; i++) {
        if (((bcd >> (i * 4)) & 0xf) >= 0xa) {
            return hex;
        }
    }
    for (i = 0, w = 1; i < 8; i++, w *= 10) {
        hex += ((bcd >> (i * 4)) & 0xf) * w;
    }
    return hex;
}
#pragma pop

#pragma push
// Completion callback for the synchronous RTC calls.

#pragma thumb on

void RtcGetResultCallback(RTCResult result, void *arg)
{
    G_023c35a0.commonResult = result;
}
#pragma pop

#pragma push
#pragma thumb off
// Spins until the pending RTC request has finished. Hand-written ARM in the
// SDK (a plain loop on rtcWork.lock).

asm void RtcWaitBusy(void)
{
    ldr r12, =G_023c35a0 + 4
loop:
    ldr r0, [r12]
    cmp r0, #RTC_LOCK_ON
    beq loop
    bx lr
}
#pragma pop

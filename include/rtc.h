#ifndef RTC_H
#define RTC_H

// NitroSDK real-time clock, ARM9 side (rtc/ARM9 api.c and internal.c).
// Requests go to the ARM7 over PXI tag 5; the ARM7 leaves raw register
// values in the system area and RtcCommonCallback converts them.

#include "include/game_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PXI_FIFO_TAG_RTC 5

#define RTC_PXI_COMMAND_MASK            0x00007f00
#define RTC_PXI_COMMAND_SHIFT           8
#define RTC_PXI_RESULT_MASK             0x000000ff

#define RTC_PXI_COMMAND_READ_DATETIME   0x10
#define RTC_PXI_COMMAND_READ_STATUS2    0x17
#define RTC_PXI_COMMAND_WRITE_STATUS2   0x27
#define RTC_PXI_COMMAND_WRITE_ADJUST    0x28
#define RTC_PXI_COMMAND_INTERRUPT       0x30

typedef enum RTCResult {
    RTC_RESULT_SUCCESS = 0,
    RTC_RESULT_BUSY,
    RTC_RESULT_ILLEGAL_PARAMETER,
    RTC_RESULT_SEND_ERROR,
    RTC_RESULT_INVALID_COMMAND,
    RTC_RESULT_ILLEGAL_STATUS,
    RTC_RESULT_FATAL_ERROR,
    RTC_RESULT_MAX
} RTCResult;

// What the pending request is doing; picks the post-processing in
// RtcCommonCallback.
typedef enum RTCSequence {
    RTC_SEQ_GET_DATE = 0,
    RTC_SEQ_GET_TIME,
    RTC_SEQ_GET_DATETIME,
    RTC_SEQ_SET_DATE,
    RTC_SEQ_SET_TIME,
    RTC_SEQ_SET_DATETIME,
    RTC_SEQ_GET_ALARM1_STATUS,
    RTC_SEQ_GET_ALARM2_STATUS,
    RTC_SEQ_GET_ALARM_PARAM,
    RTC_SEQ_SET_ALARM1_STATUS,
    RTC_SEQ_SET_ALARM2_STATUS,
    RTC_SEQ_SET_ALARM1_PARAM,
    RTC_SEQ_SET_ALARM2_PARAM,
    RTC_SEQ_SET_HOUR_FORMAT,
    RTC_SEQ_SET_REG_STATUS2,
    RTC_SEQ_SET_REG_ADJUST,
    RTC_SEQ_MAX
} RTCSequence;

typedef enum RTCAlarmChan {
    RTC_ALARM_CHAN_1 = 0,
    RTC_ALARM_CHAN_2,
    RTC_ALARM_CHAN_MAX
} RTCAlarmChan;

typedef enum RTCAlarmStatus {
    RTC_ALARM_STATUS_OFF = 0,
    RTC_ALARM_STATUS_ON,
    RTC_ALARM_STATUS_MAX
} RTCAlarmStatus;

typedef struct RTCDate {
    u32 year;       // 0..99, years since 2000
    u32 month;      // 1..12
    u32 day;        // 1..31
    u32 week;       // day of week, 0 = Sunday
} RTCDate;

typedef struct RTCTime {
    u32 hour;
    u32 minute;
    u32 second;
} RTCTime;

typedef void (*RTCCallback)(RTCResult result, void *arg);
typedef void (*RTCInterrupt)(void);

#define RTC_LOCK_OFF 0
#define RTC_LOCK_ON  1

// api.c's statics, reached through one base address (0x023c35a0):
// rtcInitialized followed by rtcWork.
typedef struct RTCWork {
    u16 initialized;
    u32 lock;
    RTCCallback callback;
    void *buffer[2];        // where the converted answer goes
    void *callbackArg;
    u32 sequence;           // RTCSequence
    u32 index;              // step within a multi-command sequence
    RTCInterrupt interrupt; // alarm handler
    RTCResult commonResult; // result for the synchronous calls
} RTCWork;

extern RTCWork G_023c35a0;

// Raw register mirror the ARM7 fills in (OS system area real_time_clock).
#define HW_RTC_RAW_DATA ((volatile u32 *)0x02FFFDE8)

// Clock adjust register image, kept in the low byte of the mirror's second word.
typedef struct RTCRawAdjust {
    u32 adjust:8;
    u32 dummy:24;
} RTCRawAdjust;

BOOL RTCi_ReadRawDateTimeAsync(void);
BOOL RTCi_ReadRawStatus2Async(void);
BOOL RTCi_WriteRawStatus2Async(void);
BOOL RTCi_WriteRawAdjustAsync(void);

void FUN_02339ae4(int tag, u32 data, BOOL err);  // RtcCommonCallback
void RtcGetResultCallback(RTCResult result, void *arg);
BOOL RtcSendPxiCommand(u32 command);
u32 RtcBCD2HEX(u32 bcd);
s32 RtcGetDayOfWeek(const RTCDate *date);
RTCResult RTC_GetDateTimeAsync(RTCDate *date, RTCTime *time, RTCCallback callback, void *arg);
RTCResult RTCi_SetRegAdjustAsync(const RTCRawAdjust *adjust, RTCCallback callback, void *arg);
RTCResult RTC_SetAlarmStatusAsync(RTCAlarmChan chan, const RTCAlarmStatus *status, RTCCallback callback, void *arg);
void RtcWaitBusy(void);

#ifdef __cplusplus
}
#endif

#endif // RTC_H

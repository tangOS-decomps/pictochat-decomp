#ifndef PM_H
#define PM_H

// NitroSDK/TwlSDK power management, ARM9 side (pm.c). Every request goes to
// the ARM7 over PXI tag 8 and finishes in PMi_CommonCallback.

#include "include/nds/types.h"
#include "include/os_irq.h"
#include "include/pxi_fifo.h"

#ifdef __cplusplus
extern "C" {
#endif

// Word layout of a PM PXI message.
#define SPI_PXI_START_BIT        0x02000000
#define SPI_PXI_END_BIT          0x01000000
#define SPI_PXI_INDEX_SHIFT      16
#define SPI_PXI_DATA_MASK        0xffff

// PM_GoSleepMode wake-up triggers.
#define PM_TRIGGER_KEY           0x01
#define PM_TRIGGER_RTC_ALARM     0x02
#define PM_TRIGGER_COVER_OPEN    0x04
#define PM_TRIGGER_CARD          0x08
#define PM_TRIGGER_CARTRIDGE     0x10

// Which backlights to switch back on after waking, passed with the trigger.
#define PM_BACKLIGHT_RECOVER_TOP     0x40
#define PM_BACKLIGHT_RECOVER_BOTTOM  0x80

#define PM_LCD_POWER_OFF 0
#define PM_LCD_POWER_ON 1

#define PM_PXI_COMMAND_SYNC          0x60
#define PM_PXI_COMMAND_UTILITY       0x61
#define PM_PXI_COMMAND_SLEEP_START   0x62
#define PM_PXI_COMMAND_SLEEP_END     0x63

// PM_PXI_COMMAND_UTILITY numbers.
#define PM_UTIL_LED_ON                  1
#define PM_UTIL_LED_BLINK_LOW_SPEED     2
#define PM_UTIL_LED_BLINK_HIGH_SPEED    3
#define PM_UTIL_LCD2_BACKLIGHT_ON       4
#define PM_UTIL_LCD2_BACKLIGHT_OFF      5
#define PM_UTIL_LCD1_BACKLIGHT_ON       6
#define PM_UTIL_LCD1_BACKLIGHT_OFF      7
#define PM_UTIL_LCD12_BACKLIGHT_ON      8
#define PM_UTIL_LCD12_BACKLIGHT_OFF     9
#define PM_UTIL_FORCE_POWER_OFF         14
#define PM_UTIL_GET_STATUS              15
#define PM_UTIL_SET_AMP                 16

// What PM_UTIL_GET_STATUS reports in its result halfword.
#define PM_UTIL_PARAM_BACKLIGHT         3
#define PMIC_CTL_BKLT1                  0x04
#define PMIC_CTL_BKLT2                  0x08

#define PM_RESULT_SUCCESS   0
#define PM_RESULT_BUSY      1
#define PM_RESULT_ERROR     2
#define PM_INVALID_COMMAND  0xffff

// ARM7 is still working on the request; PMi_SendPxiDataArray spins on it.
#define PM_RESULT_NONE 0xffff0000

typedef enum {
    PM_LED_NONE = 0,
    PM_LED_ON = 1,
    PM_LED_BLINK_HIGH = 2,
    PM_LED_BLINK_LOW = 3
} PMLEDStatus;

typedef enum {
    PM_LCD_TOP = 0,
    PM_LCD_BOTTOM = 1,
    PM_LCD_ALL = 2
} PMLCDTarget;

typedef enum {
    PM_BACKLIGHT_OFF = 0,
    PM_BACKLIGHT_ON = 1
} PMBackLightSwitch;

typedef void (*PMCallback)(u32 result, void *arg);

// Hook run around sleep; lists are singly linked through next.
typedef void (*PMGenCallback)(void *arg);

typedef struct PMGenCallbackInfo {
    PMGenCallback callback;
    void *arg;
    int priority;
    struct PMGenCallbackInfo *next;
} PMGenCallbackInfo;

// Sleep callback priorities and how equal priorities are ordered.
#define PM_CALLBACK_PRIORITY_MIN  (-255)
#define PM_CALLBACK_PRIORITY_MAX  255
#define PMi_INSERT_AFTER_SAME     0
#define PMi_INSERT_BEFORE_SAME    1

// pm.c's statics, reached through one base address (0x023c3564).
typedef struct PMWork {
    u16 initialized;
    u32 lcdOffCount;           // VBlank count when the LCDs last went off
    u32 lcdOnCount;            // VBlank count when they last came on
    u32 sleepEnd;              // set when the ARM7 reports sleep is over
    PMGenCallbackInfo *preSleepList;
    u32 amp;                   // amp setting restored after LCD power-up
    PMGenCallbackInfo *postSleepList;
    u32 dmaCnt[4];             // DMA control words saved before sleep
    BOOL lock;                 // a request is in flight
    PMCallback callback;
    void *callbackArg;
    u16 *buffer;               // where a utility command's result goes
} PMWork;

extern PMWork G_023c3564;

// How the synchronous calls wait for the ARM7 (normally PMi_WaitBusy).
extern void (*G_0236a180)(void);

BOOL PMi_Lock(void);
void PMi_WaitBusy(void);
void PMi_ForceWaitBusy(void);
void PMi_DummyCallback(u32 result, void *arg);
void PMi_CallCallbackAndUnlock(u32 result);
void PMi_SendPxiData(u32 data);
void PMi_CommonCallback(int tag, u32 data, BOOL err);
BOOL PMi_SetLCDPower(u32 sw, PMLEDStatus led, BOOL skip, BOOL isSync);
void PMi_InsertList(PMGenCallbackInfo **listp, PMGenCallbackInfo *info, int priority, int method);
void PMi_DeleteList(PMGenCallbackInfo **listp, PMGenCallbackInfo *info);
void PMi_ExecuteList(PMGenCallbackInfo *p);
void PMi_PrepareForPowerOff(void);
void PMi_SaveAndStopDma(void);
u32 PMi_SendSleepStart(u16 trigger, u16 keyIntrData);
BOOL PM_GetLCDPower(void);
u32 PM_SetLEDAsync(PMLEDStatus status, PMCallback callback, void *arg);
u32 PM_SetLED(PMLEDStatus status);
u32 PM_SetBackLight(PMLCDTarget target, PMBackLightSwitch sw);
u32 PM_GetBackLight(PMBackLightSwitch *top, PMBackLightSwitch *bottom);
u32 PM_SetAmp(u32 sw);
void PMi_SendPxiDataArray(u32 *data, int num);
u32 PM_SendUtilityCommand(u32 number, u16 parameter, u16 *retValue);

#ifdef __cplusplus
}
#endif

#endif // PM_H

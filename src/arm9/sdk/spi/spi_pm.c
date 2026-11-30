// flags: -O4,p
#include "include/pm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/spi/pm.h"
#include "include/nitro/pxi/fifo.h"
#include "include/nitro/os/system.h"
#include "include/pxi_fifo.h"
#include "include/nitro/os/systemCall.h"
#include "include/nitro/mi/dma.h"
#include "include/nitro/ctrdg/ctrdg.h"
#include "include/nitro/os/tick.h"

#pragma push
// Takes the PM request lock. FALSE if a request is already in flight.

#pragma thumb on

BOOL PMi_Lock(void)
{
    u32 enabled = OS_DisableInterrupts();

    if (G_023c3564.lock) {
        OS_RestoreInterrupts(enabled);
        return FALSE;
    }
    G_023c3564.lock = TRUE;
    OS_RestoreInterrupts(enabled);
    return TRUE;
}
#pragma pop

#pragma push
// Default wait for the synchronous PM calls: spin until the ARM7 answers,
// pumping the PXI FIFO by hand when called from an IRQ handler.

#pragma thumb on

void PMi_WaitBusy(void)
{
    volatile BOOL *p = &G_023c3564.lock;

    if (G_023c3564.lock) {
        do {
            if (ARMProcessorMode() == OS_PROCMODE_IRQ) {
                PXIi_HandlerRecvFifoNotEmpty();
            }
        } while (*p);
    }
}
#pragma pop

#pragma push
// Wait used while forcing power-off: also pumps the PXI FIFO whenever
// interrupts are masked, since the reply could never arrive otherwise.

#pragma thumb on

#define OS_INTRMODE_IRQ_DISABLE 0x80
#define REG_IME (*(volatile u16 *)0x04000208)

void PMi_ForceWaitBusy(void)
{
    volatile BOOL *p = &G_023c3564.lock;

    if (G_023c3564.lock) {
        do {
            if (OS_GetCpsrIrq() == OS_INTRMODE_IRQ_DISABLE || REG_IME == 0) {
                PXIi_HandlerRecvFifoNotEmpty();
            }
        } while (*p);
    }
}
#pragma pop

#pragma push
// Completion callback for the synchronous PM calls: hands the result back
// through the caller's variable.

#pragma thumb on

void PMi_DummyCallback(u32 result, void *arg)
{
    if (arg != NULL) {
        *(u32 *)arg = result;
    }
}
#pragma pop

#pragma push
// Releases the request lock and runs the caller's completion callback once.

#pragma thumb on

void PMi_CallCallbackAndUnlock(u32 result)
{
    PMCallback callback = G_023c3564.callback;
    void *arg = G_023c3564.callbackArg;

    G_023c3564.lock = FALSE;
    if (callback != NULL) {
        G_023c3564.callback = NULL;
        callback(result, arg);
    }
}
#pragma pop

#pragma push
// One-time setup: clear the request lock and hook PXI tag 8 once the ARM7
// side is listening.

#pragma thumb on

void PM_Init(void)
{
    if (G_023c3564.initialized) {
        return;
    }
    G_023c3564.initialized = TRUE;

    G_023c3564.lock = FALSE;
    G_023c3564.callback = NULL;

    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_PM, PXI_PROC_ARM7)) {
        SVC_WaitByLoop(100);
    }
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_PM, (PXIFifoCallback)PMi_CommonCallback);

    G_023c3564.lcdOffCount = G_023c3564.lcdOnCount = HW_VBLANK_COUNT;
}
#pragma pop

#pragma push
// PXI receive callback for PM: decodes the ARM7's reply and finishes the
// request in flight.

#pragma thumb on

void PMi_CommonCallback(int tag, u32 data, BOOL err)
{
    u16 command = (u16)((data & 0x7f00) >> 8);
    u16 result = (u16)(data & 0xff);

    if (err) {
        // The FIFO was full: report busy for the commands the caller may retry.
        switch (command) {
        case PM_PXI_COMMAND_UTILITY:
        case PM_PXI_COMMAND_SLEEP_START:
            result = PM_RESULT_BUSY;
            break;
        default:
            result = PM_RESULT_ERROR;
            break;
        }
        PMi_CallCallbackAndUnlock(result);
        return;
    }

    switch (command) {
    case PM_PXI_COMMAND_UTILITY:
        if (G_023c3564.buffer != NULL) {
            *G_023c3564.buffer = result;
        }
        result = PM_RESULT_SUCCESS;
        break;
    case PM_PXI_COMMAND_SYNC:
        result = PM_RESULT_SUCCESS;
        break;
    case PM_PXI_COMMAND_SLEEP_START:
        break;
    case PM_PXI_COMMAND_SLEEP_END:
        G_023c3564.sleepEnd = TRUE;
        break;
    }
    PMi_CallCallbackAndUnlock(result);
}
#pragma pop

#pragma push
// Sends a multi-word PM message and waits for the ARM7's answer, starting
// over until it reports success.

#pragma thumb on

void PMi_SendPxiDataArray(u32 *data, int num)
{
    volatile u32 result;
    int i;

    do {
        // As shipped this spins while PMi_Lock succeeds, so it only takes
        // the lock and never waits for a holder.
        while (PMi_Lock()) {
        }
        result = PM_RESULT_NONE;
        G_023c3564.callback = PMi_DummyCallback;
        G_023c3564.callbackArg = (void *)&result;

        for (i = 0; i < num; i++) {
            PMi_SendPxiData(data[i]);
        }
        while (result == PM_RESULT_NONE) {
        }
    } while (result != PM_RESULT_SUCCESS);
}
#pragma pop

#pragma push
// Puts the system to sleep: syncs with the ARM7, turns the LCDs off and
// hands it the wake-up trigger and key pattern.

#pragma thumb on

u32 PMi_SendSleepStart(u16 trigger, u16 keyIntrData)
{
    u32 data[2];

    data[0] = SPI_PXI_START_BIT | SPI_PXI_END_BIT | (PM_PXI_COMMAND_SYNC << 8);
    PMi_SendPxiDataArray(data, 1);

    while (PMi_SetLCDPower(0, PM_LED_BLINK_HIGH, FALSE, TRUE) != TRUE) {
    }

    data[0] = SPI_PXI_START_BIT | (PM_PXI_COMMAND_SLEEP_START << 8) | (trigger & 0xff);
    data[1] = SPI_PXI_END_BIT | (1 << SPI_PXI_INDEX_SHIFT) | (keyIntrData & 0xffff);
    PMi_SendPxiDataArray(data, 2);
    return 0;
}
#pragma pop

#pragma push
// Starts a utility command on the ARM7 (LED, backlight, power, amp...).
// The 16-bit answer lands in *retValue when the reply arrives.

#pragma thumb on

u32 PM_SendUtilityCommandAsync(u32 number, u32 parameter, u16 *retValue, PMCallback callback, void *arg)
{
    if (!PMi_Lock()) {
        return PM_RESULT_BUSY;
    }
    G_023c3564.callback = callback;
    G_023c3564.callbackArg = arg;
    G_023c3564.buffer = retValue;

    PMi_SendPxiData(SPI_PXI_START_BIT | (PM_PXI_COMMAND_UTILITY << 8) | (u8)number);
    PMi_SendPxiData(SPI_PXI_END_BIT | (1 << SPI_PXI_INDEX_SHIFT) | (u16)parameter);
    return PM_RESULT_SUCCESS;
}
#pragma pop

#pragma push
// Synchronous PM_SendUtilityCommandAsync.

#pragma thumb on

u32 PM_SendUtilityCommand(u32 number, u16 parameter, u16 *retValue)
{
    u32 commandResult;
    u32 sendResult = PM_SendUtilityCommandAsync(number, parameter, retValue, PMi_DummyCallback, &commandResult);

    if (sendResult == PM_RESULT_SUCCESS) {
        G_0236a180();
        return commandResult;
    }
    return sendResult;
}
#pragma pop

#pragma push
// Switches the power LED (on, slow blink, fast blink).

#pragma thumb on

u32 PM_SetLEDAsync(PMLEDStatus status, PMCallback callback, void *arg)
{
    u32 command;

    switch (status) {
    case PM_LED_ON:
        command = PM_UTIL_LED_ON;
        break;
    case PM_LED_BLINK_LOW:
        command = PM_UTIL_LED_BLINK_LOW_SPEED;
        break;
    case PM_LED_BLINK_HIGH:
        command = PM_UTIL_LED_BLINK_HIGH_SPEED;
        break;
    default:
        command = 0;
        break;
    }

    return command ? PM_SendUtilityCommandAsync(command, 0, NULL, callback, arg) : PM_INVALID_COMMAND;
}
#pragma pop

#pragma push
// Synchronous PM_SetLEDAsync.

#pragma thumb on

u32 PM_SetLED(PMLEDStatus status)
{
    u32 commandResult;
    u32 sendResult = PM_SetLEDAsync(status, PMi_DummyCallback, &commandResult);

    if (sendResult == PM_RESULT_SUCCESS) {
        G_0236a180();
        return commandResult;
    }
    return sendResult;
}
#pragma pop

#pragma push
// Turns the backlight of the top, bottom or both screens on or off.

#pragma thumb on

u32 PM_SetBackLightAsync(PMLCDTarget target, PMBackLightSwitch sw, PMCallback callback, void *arg)
{
    u32 command = 0;

    if (target == PM_LCD_TOP) {
        if (sw == PM_BACKLIGHT_ON) {
            command = PM_UTIL_LCD1_BACKLIGHT_ON;
        }
        if (sw == PM_BACKLIGHT_OFF) {
            command = PM_UTIL_LCD1_BACKLIGHT_OFF;
        }
    } else if (target == PM_LCD_BOTTOM) {
        if (sw == PM_BACKLIGHT_ON) {
            command = PM_UTIL_LCD2_BACKLIGHT_ON;
        }
        if (sw == PM_BACKLIGHT_OFF) {
            command = PM_UTIL_LCD2_BACKLIGHT_OFF;
        }
    } else if (target == PM_LCD_ALL) {
        if (sw == PM_BACKLIGHT_ON) {
            command = PM_UTIL_LCD12_BACKLIGHT_ON;
        }
        if (sw == PM_BACKLIGHT_OFF) {
            command = PM_UTIL_LCD12_BACKLIGHT_OFF;
        }
    }

    return command ? PM_SendUtilityCommandAsync(command, 0, NULL, callback, arg) : PM_INVALID_COMMAND;
}
#pragma pop

#pragma push
// Synchronous PM_SetBackLightAsync.

#pragma thumb on

u32 PM_SetBackLight(PMLCDTarget target, PMBackLightSwitch sw)
{
    u32 commandResult;
    u32 sendResult = PM_SetBackLightAsync(target, sw, PMi_DummyCallback, &commandResult);

    if (sendResult == PM_RESULT_SUCCESS) {
        G_0236a180();
        return commandResult;
    }
    return sendResult;
}
#pragma pop

#pragma push
// Asks the ARM7 to cut power. The LCDs are brought up first so the
// shutdown sequence starts from a known state.

#pragma thumb on

u32 PM_ForceToPowerOffAsync(PMCallback callback, void *arg)
{
    PMi_PrepareForPowerOff();
    return PM_SendUtilityCommandAsync(PM_UTIL_FORCE_POWER_OFF, 0, NULL, callback, arg);
}
#pragma pop

#pragma push
// One synchronous power-off attempt. The wait has to pump the PXI FIFO
// even with interrupts masked, so swap in that wait method for the call.

#pragma thumb on

u32 PMi_ForceToPowerOff(void)
{
    u32 commandResult;
    u32 sendResult = PM_ForceToPowerOffAsync(PMi_DummyCallback, &commandResult);

    if (sendResult == PM_RESULT_SUCCESS) {
        G_0236a180 = PMi_ForceWaitBusy;
        G_0236a180();
        G_0236a180 = PMi_WaitBusy;
        return commandResult;
    }
    return sendResult;
}
#pragma pop

#pragma push
// Keeps trying to power off until the ARM7 accepts.

#pragma thumb on

u32 PM_ForceToPowerOff(void)
{
    while (PMi_ForceToPowerOff() != PM_RESULT_SUCCESS) {
    }
    return PM_RESULT_SUCCESS;
}
#pragma pop

#pragma push
// Switches the speaker amp. Only sent while the LCDs are powered; the
// setting is otherwise applied when they come back on.

#pragma thumb on

u32 PM_SetAmp(u32 sw)
{
    if (PM_GetLCDPower()) {
        return PM_SendUtilityCommand(PM_UTIL_SET_AMP, (u16)sw, NULL);
    }
    return PM_RESULT_SUCCESS;
}
#pragma pop

#pragma push
// Reads which screens have their backlight on. Either pointer may be NULL.

#pragma thumb on

u32 PM_GetBackLight(PMBackLightSwitch *top, PMBackLightSwitch *bottom)
{
    u16 status;
    u32 result = PM_SendUtilityCommand(PM_UTIL_GET_STATUS, PM_UTIL_PARAM_BACKLIGHT, &status);

    if (result == PM_RESULT_SUCCESS) {
        if (top != NULL) {
            *top = (status & PMIC_CTL_BKLT2) ? PM_BACKLIGHT_ON : PM_BACKLIGHT_OFF;
        }
        if (bottom != NULL) {
            *bottom = (status & PMIC_CTL_BKLT1) ? PM_BACKLIGHT_ON : PM_BACKLIGHT_OFF;
        }
    }
    return result;
}
#pragma pop

#pragma push
// Pushes one word to the ARM7 on the PM tag, retrying while the FIFO is full.

#pragma thumb on

void PMi_SendPxiData(u32 data)
{
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_PM, data, FALSE) != PXI_FIFO_SUCCESS) {
    }
}
#pragma pop

#pragma push
// Before sleep: remember each DMA channel's control word, then let every
// channel finish (or stop the repeating ones) so nothing runs while asleep.

#pragma thumb on

#define REG_DMA0CNT_ADDR        0x040000b8
#define REG_CARDCNT             (*(volatile u32 *)0x040001a4)
#define CARD_CNT_BUSY           0x80000000
#define MI_DMA_MAX_NUM          3
#define MI_DMA_TIMING_MASK      0x38000000
#define MI_DMA_TIMING_H_BLANK   0x18000000
#define MI_DMA_TIMING_DISP      0x20000000
#define MI_DMA_TIMING_CARD      0x28000000
#define MI_DMA_CONTINUOUS_ON    0x02000000

void PMi_SaveAndStopDma(void)
{
    u32 *saved = G_023c3564.dmaCnt;
    u32 i;

    for (i = 0; i <= MI_DMA_MAX_NUM; i++) {
        volatile u32 *cnt = (volatile u32 *)(REG_DMA0CNT_ADDR + i * 12);

        saved[i] = *cnt;

        switch (*cnt & MI_DMA_TIMING_MASK) {
        case MI_DMA_TIMING_CARD:
            while (REG_CARDCNT & CARD_CNT_BUSY) {
            }
            break;
        case MI_DMA_TIMING_H_BLANK:
        case MI_DMA_TIMING_DISP:
            MI_WaitDma(i);
            break;
        default:
            if ((*cnt & MI_DMA_CONTINUOUS_ON) == 0) {
                MI_WaitDma(i);
            } else {
                MI_StopDma(i);
            }
            break;
        }
    }
}
#pragma pop

#pragma push
// Puts the system to sleep until one of the wake-up triggers fires, then
// brings the screens, IRQ state and DMA-free display back as they were.
// If the game card was pulled while asleep the system powers off instead.

#pragma thumb on

#define reg_GX_DISPCNT      (*(volatile u32 *)0x04000000)
#define reg_GXS_DB_DISPCNT  (*(volatile u32 *)0x04001000)

#define REG_GX_DISPCNT_MODE_MASK      0x00030000
#define REG_GXS_DB_DISPCNT_MODE_MASK  0x00010000

void PM_GoSleepMode(u32 trigger, u32 logic, u16 keyPattern)
{
    BOOL cardRemoved = FALSE;
    u16 prevIME;
    u32 prevIntr;
    OSIrqMask prevIntrMask;
    u32 dispMode;
    u32 dbDispMode;
    BOOL lcdPowered;
    PMBackLightSwitch top;
    PMBackLightSwitch bottom;
    vu32 vcount;

    PMi_ExecuteList(G_023c3564.preSleepList);

    // Only the PXI FIFO (and the OS tick) may wake the CPU from here on.
    prevIME = OS_DisableIrq();
    prevIntr = OS_DisableInterrupts();
    prevIntrMask = OS_DisableIrqMask(OS_IE_MASK_ALL);
    OS_SetIrqMask(OS_IE_FIFO_RECV | (OS_IsTickAvailable() ? OS_IE_TIMER0 : 0));
    OS_RestoreInterrupts(prevIntr);
    (void)OS_EnableIrq();

    // A card wake-up makes no sense when not booted from a card.
    if (trigger & PM_TRIGGER_CARD) {
        u16 bootType = OS_GetBootType();

        if (bootType == OS_BOOTTYPE_DOWNLOAD_MB || bootType == OS_BOOTTYPE_NAND) {
            trigger &= ~PM_TRIGGER_CARD;
        }
    }
    if (trigger & PM_TRIGGER_CARTRIDGE) {
        if (!CTRDG_IsExisting()) {
            trigger &= ~PM_TRIGGER_CARTRIDGE;
        }
    }

    dispMode = reg_GX_DISPCNT;
    dbDispMode = reg_GXS_DB_DISPCNT;
    lcdPowered = PM_GetLCDPower();

    while (PM_GetBackLight(&top, &bottom) != PM_RESULT_SUCCESS) {
    }
    while (PM_SetBackLight(PM_LCD_ALL, PM_BACKLIGHT_OFF) != PM_RESULT_SUCCESS) {
    }

    // Blank both screens on a frame boundary and give it two frames.
    vcount = OS_GetVBlankCount();
    while (vcount == OS_GetVBlankCount()) {
    }
    vcount = OS_GetVBlankCount();
    reg_GX_DISPCNT &= ~REG_GX_DISPCNT_MODE_MASK;
    reg_GXS_DB_DISPCNT &= ~REG_GXS_DB_DISPCNT_MODE_MASK;
    while (vcount == OS_GetVBlankCount()) {
    }
    vcount = OS_GetVBlankCount();
    while (vcount == OS_GetVBlankCount()) {
    }

    PMi_SaveAndStopDma();

    G_023c3564.sleepEnd = FALSE;
    PMi_SendSleepStart((u16)(trigger | (top ? PM_BACKLIGHT_RECOVER_TOP : 0) | (bottom ? PM_BACKLIGHT_RECOVER_BOTTOM : 0)),
                       (u16)(logic | keyPattern));

    while (!G_023c3564.sleepEnd) {
        OS_Halt();
    }

    if (trigger & PM_TRIGGER_CARD) {
        if (reg_OS_IF & OS_IE_CARD_IREQ) {
            cardRemoved = TRUE;
        }
    }

    if (!cardRemoved) {
        if (lcdPowered == TRUE) {
            while (PMi_SetLCDPower(PM_LCD_POWER_ON, PM_LED_ON, TRUE, TRUE) != TRUE) {
            }
        } else {
            while (PM_SetLED(PM_LED_ON) != PM_RESULT_SUCCESS) {
            }
        }
        reg_GX_DISPCNT = dispMode;
        reg_GXS_DB_DISPCNT = dbDispMode;
    }

    OS_SpinWaitSysCycles(0x360000);

    (void)OS_DisableInterrupts();
    (void)OS_SetIrqMask(prevIntrMask);
    (void)OS_RestoreInterrupts(prevIntr);
    (void)OS_RestoreIrq(prevIME);

    if (cardRemoved) {
        (void)PM_ForceToPowerOff();
    }

    PMi_ExecuteList(G_023c3564.postSleepList);
}
#pragma pop

#pragma push
// Powers both LCDs on or off and sets the power LED to match. The LCDs must
// stay off for a few frames before they may come back (unless skip is set),
// and the amp is muted while they are off.

#pragma thumb on

#define REG_POWCNT          (*(volatile u16 *)0x04000304)
#define GX_POWER_LCD        0x0001

#define PM_LCD_POWER_OFF    0
#define PM_LCD_POWER_ON     1
#define PM_AMP_OFF          0

// Frames the LCDs must stay off, and stay on before going off again.
#define PMi_LCD_OFF_FRAMES  7
#define PMi_LCD_ON_FRAMES   2

BOOL PMi_SetLCDPower(u32 sw, PMLEDStatus led, BOOL skip, BOOL isSync)
{
    switch (sw) {
    case PM_LCD_POWER_ON:
        if (!skip && (u32)(HW_VBLANK_COUNT - G_023c3564.lcdOffCount) <= PMi_LCD_OFF_FRAMES) {
            return FALSE;
        }
        if (led != PM_LED_NONE) {
            if (isSync) {
                while (PM_SetLED(led) != PM_RESULT_SUCCESS) {
                }
            } else {
                while (PM_SetLEDAsync(led, NULL, NULL) != PM_RESULT_SUCCESS) {
                }
            }
        }
        REG_POWCNT = (u16)(REG_POWCNT | GX_POWER_LCD);
        while (PM_SetAmp(G_023c3564.amp) != PM_RESULT_SUCCESS) {
        }
        break;

    case PM_LCD_POWER_OFF: {
        u16 powcnt;

        while (PM_SetAmp(PM_AMP_OFF) != PM_RESULT_SUCCESS) {
        }
        if ((u32)(HW_VBLANK_COUNT - G_023c3564.lcdOnCount) <= PMi_LCD_ON_FRAMES) {
            OS_WaitVBlankIntr();
            OS_WaitVBlankIntr();
        }
        powcnt = REG_POWCNT;
        REG_POWCNT = (u16)(powcnt & ~GX_POWER_LCD);
        G_023c3564.lcdOffCount = HW_VBLANK_COUNT;
        if (led != PM_LED_NONE) {
            if (isSync) {
                PM_SetLED(led);
            } else {
                PM_SetLEDAsync(led, NULL, NULL);
            }
        }
        break;
    }
    }
    return TRUE;
}
#pragma pop

#pragma push
// Public LCD power switch: anything but ON means OFF; leaves the LED alone.

#pragma thumb on

BOOL PM_SetLCDPower(u32 sw)
{
    if (sw != PM_LCD_POWER_ON) {
        sw = PM_LCD_POWER_OFF;
    }
    return PMi_SetLCDPower(sw, PM_LED_NONE, FALSE, TRUE);
}
#pragma pop

#pragma push
// TRUE while the LCDs are powered (POWCNT bit 0).

#pragma thumb on

BOOL PM_GetLCDPower(void)
{
    return (REG_POWCNT & GX_POWER_LCD) ? TRUE : FALSE;
}
#pragma pop

#pragma push
// Links a sleep callback into a list kept sorted by priority. AFTER_SAME
// places it behind entries of equal priority, BEFORE_SAME in front of them.

#pragma thumb on

void PMi_InsertList(PMGenCallbackInfo **listp, PMGenCallbackInfo *info, int priority, int method)
{
    u32 enabled;
    PMGenCallbackInfo *p;
    PMGenCallbackInfo *prev;

    if (listp == NULL) {
        return;
    }
    info->priority = priority;

    enabled = OS_DisableInterrupts();

    p = *listp;
    prev = NULL;
    while (p != NULL) {
        if (method == PMi_INSERT_AFTER_SAME && p->priority > priority) {
            break;
        }
        if (method == PMi_INSERT_BEFORE_SAME && p->priority >= priority) {
            break;
        }
        prev = p;
        p = p->next;
    }

    if (p != NULL) {
        info->next = p;
    } else {
        info->next = NULL;
    }
    if (prev != NULL) {
        prev->next = info;
    } else {
        *listp = info;
    }

    OS_RestoreInterrupts(enabled);
}
#pragma pop

#pragma push
// Unlinks a sleep callback from its list, if it is there.

#pragma thumb on

void PMi_DeleteList(PMGenCallbackInfo **listp, PMGenCallbackInfo *info)
{
    u32 enabled;
    PMGenCallbackInfo *p;
    PMGenCallbackInfo *prev;

    if (listp == NULL) {
        return;
    }

    enabled = OS_DisableInterrupts();

    prev = p = *listp;
    while (p != NULL) {
        if (p == info) {
            if (p == prev) {
                *listp = p->next;
            } else {
                prev->next = p->next;
            }
            break;
        }
        prev = p;
        p = p->next;
    }

    OS_RestoreInterrupts(enabled);
}
#pragma pop

#pragma push
// Runs every callback in a sleep list, in list order.

#pragma thumb on

void PMi_ExecuteList(PMGenCallbackInfo *p)
{
    while (p != NULL) {
        p->callback(p->arg);
        p = p->next;
    }
}
#pragma pop

#pragma push
// Runs info before every other pre-sleep callback.

#pragma thumb on

void PM_PrependPreSleepCallback(PMGenCallbackInfo *info)
{
    PMi_InsertList(&G_023c3564.preSleepList, info, PM_CALLBACK_PRIORITY_MIN, PMi_INSERT_BEFORE_SAME);
}
#pragma pop

#pragma push
// Runs info after every other post-sleep callback.

#pragma thumb on

void PM_AppendPostSleepCallback(PMGenCallbackInfo *info)
{
    PMi_InsertList(&G_023c3564.postSleepList, info, PM_CALLBACK_PRIORITY_MAX, PMi_INSERT_AFTER_SAME);
}
#pragma pop

#pragma push
// Adds a pre-sleep callback at the given priority (lower runs first).

#pragma thumb on

void PM_InsertPreSleepCallback(PMGenCallbackInfo *info, int priority)
{
    PMi_InsertList(&G_023c3564.preSleepList, info, priority, PMi_INSERT_AFTER_SAME);
}
#pragma pop

#pragma push
// Removes a pre-sleep callback.

#pragma thumb on

void PM_DeletePreSleepCallback(PMGenCallbackInfo *info)
{
    PMi_DeleteList(&G_023c3564.preSleepList, info);
}
#pragma pop

#pragma push
// Removes a post-sleep callback.

#pragma thumb on

void PM_DeletePostSleepCallback(PMGenCallbackInfo *info)
{
    PMi_DeleteList(&G_023c3564.postSleepList, info);
}
#pragma pop

#pragma push
// Before forcing power-off, make sure the LCDs are powered (with the
// backlights dark) so the ARM7's shutdown sequence sees a known state.

#pragma thumb on

void PMi_PrepareForPowerOff(void)
{
    OS_SpinWaitSysCycles(0x360000);

    if (PM_GetLCDPower() == TRUE) {
        return;
    }

    while (PM_SetBackLight(PM_LCD_ALL, PM_BACKLIGHT_OFF) != PM_RESULT_SUCCESS) {
    }
    // Powering up can be refused for a few frames after power-down.
    while (!PM_SetLCDPower(PM_LCD_POWER_ON)) {
        OS_SpinWaitSysCycles(5);
    }
}
#pragma pop

#pragma push
// Records the VBlank count at which the LCDs came on; PMi_SetLCDPower uses
// it to keep them on for a couple of frames before switching off again.

#pragma thumb on

void PMi_MarkLCDOn(void)
{
    G_023c3564.lcdOnCount = HW_VBLANK_COUNT;
}
#pragma pop

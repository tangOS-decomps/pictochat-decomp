// decomp: module=unk_autoload_0 addr=0x023394e4 name=PM_GoSleepMode
// Puts the system to sleep until one of the wake-up triggers fires, then
// brings the screens, IRQ state and DMA-free display back as they were.
// If the game card was pulled while asleep the system powers off instead.

#include "include/pm.h"

#pragma thumb on

#define reg_OS_IME          (*(volatile u16 *)0x04000208)
#define reg_OS_IF           (*(volatile u32 *)0x04000214)
#define reg_GX_DISPCNT      (*(volatile u32 *)0x04000000)
#define reg_GXS_DB_DISPCNT  (*(volatile u32 *)0x04001000)

#define REG_GX_DISPCNT_MODE_MASK      0x00030000
#define REG_GXS_DB_DISPCNT_MODE_MASK  0x00010000

#define OS_IE_MASK_ALL      0x003fffff
#define OS_IE_TIMER0        (1 << 3)
#define OS_IE_FIFO_RECV     (1 << 18)
#define OS_IE_CARD_IREQ     (1 << 20)

#define OS_BOOTTYPE_DOWNLOAD_MB  2
#define OS_BOOTTYPE_NAND         3

// Wake-up triggers.
#define PM_TRIGGER_CARD          0x08
#define PM_TRIGGER_CARTRIDGE     0x10

// Which backlights to switch back on after waking, passed with the trigger.
#define PM_BACKLIGHT_RECOVER_TOP     0x40
#define PM_BACKLIGHT_RECOVER_BOTTOM  0x80

#define PM_LCD_POWER_ON 1

typedef u32 OSIrqMask;

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);
OSIrqMask OS_SetIrqMask(OSIrqMask intr);
OSIrqMask OS_DisableIrqMask(OSIrqMask intr);
int OS_IsTickAvailable(void);
u16 OS_GetBootType(void);
BOOL CTRDG_IsExisting(void);
void OS_Halt(void);
void OS_SpinWaitSysCycles(u32 cycles);
void FUN_02339838(PMGenCallbackInfo *list);
void PMi_SaveAndStopDma(void);
u32 PMi_SendSleepStart(u16 trigger, u16 keyIntrData);
BOOL FUN_023396c0(u32 sw, PMLEDStatus led, BOOL skip, BOOL isSync);
BOOL FUN_02339794(void);
u32 PM_GetBackLight(PMBackLightSwitch *top, PMBackLightSwitch *bottom);
u32 PM_SetBackLight(PMLCDTarget target, PMBackLightSwitch sw);
u32 PM_SetLED(PMLEDStatus status);
u32 PM_ForceToPowerOff(void);

static inline u32 OS_GetVBlankCount(void)
{
    return HW_VBLANK_COUNT;
}

static inline u16 OS_DisableIrq(void)
{
    u16 prep = reg_OS_IME;
    reg_OS_IME = 0;
    return prep;
}

static inline u16 OS_EnableIrq(void)
{
    u16 prep = reg_OS_IME;
    reg_OS_IME = 1;
    return prep;
}

static inline u16 OS_RestoreIrq(u16 enable)
{
    u16 prep = reg_OS_IME;
    reg_OS_IME = enable;
    return prep;
}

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

    FUN_02339838(G_023c3564.preSleepList);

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
    lcdPowered = FUN_02339794();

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
            while (FUN_023396c0(PM_LCD_POWER_ON, PM_LED_ON, TRUE, TRUE) != TRUE) {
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

    FUN_02339838(G_023c3564.postSleepList);
}

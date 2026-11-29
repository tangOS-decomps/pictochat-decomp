// decomp: module=unk_autoload_0 addr=0x02320000 name=NitroMain
#include "include/nds/types.h"

/* Touch-screen calibration points from the firmware user settings. */
typedef struct {
    u16 rawX1;
    u16 rawY1;
    u8 dx1;
    u8 dy1;
    u16 rawX2;
    u16 rawY2;
    u8 dx2;
    u8 dy2;
} TouchCalibrationPoints;

#define USER_TOUCH_CALIBRATION ((TouchCalibrationPoints *)0x02FFFCD8)
#define REG_IME (*(vu16 *)0x04000208)

extern void SysSync_Init(void *);
extern void OS_Init(void);
extern void OS_InitTick(void);
extern void OS_InitAlarm(void);
extern void System_InstallExceptionHandler(void);
extern void OS_CreateAlarm(void *alarm);
extern void GX_Init(void);
extern void OS_SetAlarm(void *alarm, u64 ticks, void (*handler)(void *), void *arg);
extern void TP_Init(void);
extern void GX_SetBankForLCDC(u32 banks);
extern void MIi_CpuClearFast(u32 value, void *dest, u32 size);
extern void GX_DisableBankForLCDC(void);
extern void OS_SetIrqFunction(u32 mask, void (*handler)(void));
extern void OS_EnableIrqMask(u32 mask);
extern void OS_EnableInterrupts(void);
extern void GX_VBlankIntr(u32);
extern void RTC_Init(void);
extern void System_InitState(void);
extern void SysSync_WaitAndLoadUserInfo(void);
extern void FUN_02322554(void);
extern void System_CheckBootButtons(void);
extern void SysSync_SetFlags(u32);
extern void OS_CancelAlarm(void *alarm);
extern void Boot_EmptyHookEarly(void);
extern int SysSync_Update(void);
extern void Sleep_Init(void);
extern void Font_InitAll(void);
extern void FUN_02321c70(void);
extern void Sound_Init(void);
extern void FUN_023202b0(int mode);
extern void OS_GetOwnerInfo(void *);
extern void Boot_EmptyHookLate(void);
extern void TP_CalcCalibrateParam(void *param, u16 rawX1, u16 rawY1, u8 dx1, u8 dy1, u16 rawX2, u16 rawY2, u8 dx2, u8 dy2);
extern void TP_SetCalibrateParam(void *param);
extern void Input_EnableTouch(void);
extern void Oam_FinishFrame(void);
extern void TextCanvas_GetMain(void);
extern void TextCanvas_LoadPendingSprites(void);
extern void TextCanvas_GetSub(void);
extern void System_UpdateFrame(void);
extern void SysSync_RequestHandOff(void);
extern void SysSync_RequestFinish(void);
extern void Sound_Main(void);
extern void Boot_VBlankIntr(void);
extern void Boot_WaitAndApplyScreenSettings(void *);

extern u8 G_02339f1c[];
extern u8 G_0236a1a8[];
extern u32 G_0236a1a0[];
extern u8 G_0236a1d4[];

void NitroMain(void)
{
    u8 calibration[8];
    TouchCalibrationPoints *points;
    int pending;
    int nextMode;
    int result;

    SysSync_Init(G_02339f1c);
    OS_Init();
    OS_InitTick();
    OS_InitAlarm();
    System_InstallExceptionHandler();
    OS_CreateAlarm(G_0236a1a8);
    GX_Init();
    OS_SetAlarm(G_0236a1a8, 0x2CBEF, Boot_WaitAndApplyScreenSettings, 0);
    TP_Init();

    GX_SetBankForLCDC(0x1FF);
    MIi_CpuClearFast(0, (void *)0x06800000, 0xA4000);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(0xC0, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);

    OS_SetIrqFunction(1, Boot_VBlankIntr);
    OS_EnableIrqMask(1);
    {
        u16 prev = REG_IME;
        REG_IME = 1;
    }
    OS_EnableInterrupts();

    GX_VBlankIntr(1);
    RTC_Init();
    System_InitState();
    SysSync_WaitAndLoadUserInfo();
    FUN_02322554();
    System_CheckBootButtons();
    SysSync_SetFlags(0x10000);
    OS_CancelAlarm(G_0236a1a8);
    Boot_EmptyHookEarly();
    SysSync_Update();
    Sleep_Init();
    Font_InitAll();
    FUN_02321c70();
    Sound_Init();
    FUN_023202b0(0);
    G_0236a1a0[1] = 0;

    nextMode = 2;
    pending = 1;
    OS_GetOwnerInfo(G_0236a1d4);
    Boot_EmptyHookLate();

    points = USER_TOUCH_CALIBRATION;
    TP_CalcCalibrateParam(calibration, points->rawX1, points->rawY1, points->dx1, points->dy1,
                 points->rawX2, points->rawY2, points->dx2, points->dy2);
    TP_SetCalibrateParam(calibration);
    Input_EnableTouch();

    for (;;) {
        Oam_FinishFrame();
        TextCanvas_GetMain();
        TextCanvas_LoadPendingSprites();
        TextCanvas_GetSub();
        TextCanvas_LoadPendingSprites();
        System_UpdateFrame();

        result = SysSync_Update();
        if (result == 1) {
            break;
        }
        if (result >= 2) {
            FUN_023202b0(result);
            pending = 1;
            nextMode = 0;
        }
        if (pending && nextMode) {
            if (nextMode == 2) {
                SysSync_RequestHandOff();
            }
            pending = 0;
        }
        switch (nextMode) {
        case 1:
        case 2:
        case 3:
            SysSync_RequestFinish();
            break;
        }
        Sound_Main();
    }
}

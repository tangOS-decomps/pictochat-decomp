#ifndef NITRO_SPI_PM_H
#define NITRO_SPI_PM_H

// NitroSDK spi/pm: power management (LCD and backlight power, sleep), requested
// from the ARM7.

#include "include/nds/types.h"
#include "include/pm.h"

#ifdef __cplusplus
extern "C" {
#endif

void PM_AppendPostSleepCallback(PMGenCallbackInfo *info);
void PM_DeletePostSleepCallback(PMGenCallbackInfo *info);
void PM_DeletePreSleepCallback(PMGenCallbackInfo *info);
u32 PM_ForceToPowerOff(void);
u32 PM_ForceToPowerOffAsync(PMCallback callback, void *arg);
void PM_Init(void);
void PM_InsertPreSleepCallback(PMGenCallbackInfo *info, int priority);
void PM_PrependPreSleepCallback(PMGenCallbackInfo *info);
u32 PM_SendUtilityCommandAsync(u32 number, u32 parameter, u16 *retValue, PMCallback callback, void *arg);
u32 PM_SetBackLightAsync(PMLCDTarget target, PMBackLightSwitch sw, PMCallback callback, void *arg);
BOOL PM_SetLCDPower(u32 sw);
u32 PMi_ForceToPowerOff(void);
void PMi_MarkLCDOn(void);
u32 PMi_WriteRegisterAsync(u16 registerAddr, u16 data, PMCallback callback, void *arg);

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

#endif // NITRO_SPI_PM_H

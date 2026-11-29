#ifndef NITRO_SPI_PM_H
#define NITRO_SPI_PM_H

// NitroSDK spi/pm: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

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

#ifdef __cplusplus
}
#endif

#endif // NITRO_SPI_PM_H

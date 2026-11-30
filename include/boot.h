#ifndef BOOT_H
#define BOOT_H

#include "include/nds/types.h"
#include "include/os_alarm.h"

/* Start-up: applying the user's screen settings (backlight, GBA screen) through the PM. */

extern OSAlarm G_0236a1a8;  /* retries a screen-settings step the PM refused */
extern u32 G_0236a1a0[];

void Boot_ApplyScreenSettingsStep(u32 result, void *arg);

#endif

// decomp: module=unk_autoload_0 addr=0x023393f0 name=PM_SetAmp
// Switches the speaker amp. Only sent while the LCDs are powered; the
// setting is otherwise applied when they come back on.

#include "include/pm.h"

#pragma thumb on

BOOL FUN_02339794(void);

u32 PM_SetAmp(u32 sw)
{
    if (FUN_02339794()) {
        return PM_SendUtilityCommand(PM_UTIL_SET_AMP, (u16)sw, NULL);
    }
    return PM_RESULT_SUCCESS;
}

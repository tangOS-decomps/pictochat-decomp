// decomp: module=unk_autoload_0 addr=0x023327b0 name=CTRDG_IsPulledOut
#include "include/ctrdg_common.h"
#include "include/nitro/ctrdg/ctrdg.h"

// TRUE once the Game Pak that was there at boot has been pulled out.
int CTRDG_IsPulledOut(void)
{
    CTRDGModuleInfo *info;

    if (!CTRDGi_IsInsertedAtBoot())
        return 0;
    info = CTRDG_MODULE_INFO;
    if (!info->detectPullOut)
        CTRDG_IsExisting();
    info = CTRDG_MODULE_INFO;
    return info->detectPullOut;
}

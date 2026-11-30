#include "include/ctrdg_common.h"
#include "include/nitro/ctrdg/ctrdg.h"

// TRUE when the launcher found a Game Pak in slot 2 at boot.
int CTRDGi_IsInsertedAtBoot(void)
{
    if (CTRDG_MODULE_INFO->moduleID != 0xffff)
        return 1;
    return 0;
}

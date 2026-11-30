// Boot information the launcher leaves in main RAM (HW_WM_BOOT_BUF).
#include "include/nitro/os/system.h"


extern OSBootInfo G_02fffc40;

const OSBootInfo *OS_GetBootInfo(void)
{
    return &G_02fffc40;
}


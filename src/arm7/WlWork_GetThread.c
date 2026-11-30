// decomp: module=arm7 addr=0x022d6bec name=WlWork_GetThread
#include "include/wl_work_arm7.h"

OSThread *WlWork_GetThread(void) {
    return &WL_WORK->thread;
}

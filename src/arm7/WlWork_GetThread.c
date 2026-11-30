// flags: -noThumb
#include "include/wl_work_arm7.h"

OSThread *WlWork_GetThread(void) {
    return &WL_WORK->thread;
}

// decomp: module=unk_autoload_0 addr=0x0232ca3c name=WM_GetLinkLevel
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"

int WM_GetLinkLevel(void)
{
    WMArm9Buf *p = WMi_GetSystemWork();

    if (WMi_CheckInitialized() != WM_ERRCODE_SUCCESS)
        return 0;
    DC_InvalidateRange(&p->status->state, 2);
    switch (p->status->state) {
    case WM_STATE_MP_PARENT:
        DC_InvalidateRange(&p->status->child_bitmap, 2);
        if (p->status->child_bitmap == 0)
            return 0;
    case WM_STATE_MP_CHILD:
    case WM_STATE_DCF_CHILD:
        DC_InvalidateRange(&p->status->linkLevel, 2);
        return p->status->linkLevel;
    }
    return 0;
}

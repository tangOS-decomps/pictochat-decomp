//cpp
// decomp: module=unk_autoload_0 addr=0x0232ca3c name=WM_GetLinkLevel
#pragma thumb on
#include "include/wm_work.h"

extern "C" int WM_GetLinkLevel(void)
{
    WMArm9Buf *p = FUN_0232c4d0();

    if (FUN_0232c4dc() != WM_ERRCODE_SUCCESS)
        return 0;
    _ZN4CP1519InvalidateDataCacheEjj(&p->status->state, 2);
    switch (p->status->state) {
    case WM_STATE_MP_PARENT:
        _ZN4CP1519InvalidateDataCacheEjj(&p->status->child_bitmap, 2);
        if (p->status->child_bitmap == 0)
            return 0;
    case WM_STATE_MP_CHILD:
    case WM_STATE_DCF_CHILD:
        _ZN4CP1519InvalidateDataCacheEjj(&p->status->linkLevel, 2);
        return p->status->linkLevel;
    }
    return 0;
}

// decomp: module=unk_autoload_0 addr=0x02321fec name=Dialog_IsOpen
#pragma optimize_for_size on
#include "include/dialog.h"

BOOL Dialog_IsOpen(void)
{
    return G_0238e028.stringId != DIALOG_STRING_NONE;
}

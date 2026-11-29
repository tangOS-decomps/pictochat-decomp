// decomp: module=unk_autoload_0 addr=0x023299ac name=Comm_GetLinkLevel
#include "include/comm_state.h"

#pragma thumb on
#pragma optimize_for_size on

int WM_GetLinkLevel(void);

int Comm_GetLinkLevel(void)
{
    if (FUN_0232996c() == 0 || FUN_0232996c() >= 12) {
        return 5;
    }
    if (FUN_0232996c() == 7 || FUN_0232996c() == 6) {
        switch (WM_GetLinkLevel()) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        }
        return 5;
    }
    return 4;
}

// decomp: module=unk_autoload_0 addr=0x02329124 name=Comm_GetFailureKind
#include "include/comm_state.h"

/* 0 no failure, 1 the link failed (states 12, 13), 2 ended for good (14). */
int Comm_GetFailureKind(void)
{
    switch (Comm_GetState()) {
    case COMM_STATE_FAILED:
    case 13:
        return 1;
    case COMM_STATE_ENDED:
        return 2;
    default:
        return 0;
    }
}

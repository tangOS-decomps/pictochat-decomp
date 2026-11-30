// decomp: module=unk_autoload_0 addr=0x02339800 name=PMi_DeleteList
// Unlinks a sleep callback from its list, if it is there.

#include "include/pm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PMi_DeleteList(PMGenCallbackInfo **listp, PMGenCallbackInfo *info)
{
    u32 enabled;
    PMGenCallbackInfo *p;
    PMGenCallbackInfo *prev;

    if (listp == NULL) {
        return;
    }

    enabled = OS_DisableInterrupts();

    prev = p = *listp;
    while (p != NULL) {
        if (p == info) {
            if (p == prev) {
                *listp = p->next;
            } else {
                prev->next = p->next;
            }
            break;
        }
        prev = p;
        p = p->next;
    }

    OS_RestoreInterrupts(enabled);
}

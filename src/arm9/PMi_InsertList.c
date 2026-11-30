// decomp: module=unk_autoload_0 addr=0x023397a8 name=PMi_InsertList
// Links a sleep callback into a list kept sorted by priority. AFTER_SAME
// places it behind entries of equal priority, BEFORE_SAME in front of them.

#include "include/pm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PMi_InsertList(PMGenCallbackInfo **listp, PMGenCallbackInfo *info, int priority, int method)
{
    u32 enabled;
    PMGenCallbackInfo *p;
    PMGenCallbackInfo *prev;

    if (listp == NULL) {
        return;
    }
    info->priority = priority;

    enabled = OS_DisableInterrupts();

    p = *listp;
    prev = NULL;
    while (p != NULL) {
        if (method == PMi_INSERT_AFTER_SAME && p->priority > priority) {
            break;
        }
        if (method == PMi_INSERT_BEFORE_SAME && p->priority >= priority) {
            break;
        }
        prev = p;
        p = p->next;
    }

    if (p != NULL) {
        info->next = p;
    } else {
        info->next = NULL;
    }
    if (prev != NULL) {
        prev->next = info;
    } else {
        *listp = info;
    }

    OS_RestoreInterrupts(enabled);
}

// decomp: module=unk_autoload_0 addr=0x02339838 name=PMi_ExecuteList
// Runs every callback in a sleep list, in list order.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

void PMi_ExecuteList(PMGenCallbackInfo *p)
{
    while (p != NULL) {
        p->callback(p->arg);
        p = p->next;
    }
}

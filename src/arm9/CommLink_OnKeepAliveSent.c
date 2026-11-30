#include "include/comm_link.h"

void CommLink_OnKeepAliveSent(void *arg)
{
    G_023bd698.keepAliveBusy = 0;
}

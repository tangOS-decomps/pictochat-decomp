// decomp: module=unk_autoload_0 addr=0x0232b6a4 name=CommChannel_CancelAlarms
#include "include/nitro/os/alarm.h"

#pragma thumb on
void CommChannel_CancelAlarms(unsigned char* a) { OS_CancelAlarms(a[0] + 0x80); }

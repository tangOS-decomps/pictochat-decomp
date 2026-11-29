// decomp: module=unk_autoload_0 addr=0x02339e48 name=RtcGetResultCallback
// Completion callback for the synchronous RTC calls.

#include "include/rtc.h"

#pragma thumb on

void RtcGetResultCallback(RTCResult result, void *arg)
{
    G_023c35a0.commonResult = result;
}

//cpp
// decomp: module=unk_autoload_0 addr=0x02330e78 name=OS_ExitThread
#include "include/os_thread.h"

extern "C" void OS_ExitThread(void)
{
    (void)OS_DisableInterrupts();
    OSi_ExitThread_ArgSpecified(OSi_ThreadInfo.current, NULL);
}

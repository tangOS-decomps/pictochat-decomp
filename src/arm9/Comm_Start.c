// decomp: module=unk_autoload_0 addr=0x02329804 name=Comm_Start
#include "include/comm_state.h"

void Comm_Start(void)
{
    G_023bd5e0.endMode = 1;
    Comm_InitializeWM();
    Comm_WaitForReady(FALSE);
}

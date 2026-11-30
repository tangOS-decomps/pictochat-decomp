#include "include/comm_state.h"

void Comm_Start(void)
{
    G_023bd5e0.endMode = 1;
    Comm_InitializeWM();
    Comm_WaitForReady(FALSE);
}

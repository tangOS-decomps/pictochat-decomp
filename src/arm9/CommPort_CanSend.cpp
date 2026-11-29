//cpp
// decomp: module=unk_autoload_0 addr=0x0232b95c name=CommPort_CanSend

// True when the mode from Comm_GetState is 6 or 7 and the counter at
// G_023bd814+0x14 is zero. The mode is fetched twice.

#pragma thumb on
extern "C" {
extern int Comm_GetState(void);
extern int G_023bd814[];
int CommPort_CanSend(void)
{
    if ((Comm_GetState() == 6 || Comm_GetState() == 7) && G_023bd814[5] == 0) return 1;
    return 0;
}
}

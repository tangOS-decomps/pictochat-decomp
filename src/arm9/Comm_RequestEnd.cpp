//cpp
// decomp: module=unk_autoload_0 addr=0x02329858 name=Comm_RequestEnd

// Clears the state word at G_023bd5e0+8 and re-arms the Comm_OnBeginRequest callback,
// but only while Comm_GetState reports active.

#pragma thumb on
extern "C" {
extern int Comm_GetState(void);
extern void Comm_BeginRequest(void (*)(void), int);
extern void Comm_OnBeginRequest(void);
extern int G_023bd5e0[];
void Comm_RequestEnd(void)
{
    if (Comm_GetState() != 0) {
        G_023bd5e0[2] = 0;
        Comm_BeginRequest(Comm_OnBeginRequest, 1);
    }
}
}

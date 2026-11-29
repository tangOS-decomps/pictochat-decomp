//cpp
// decomp: module=unk_autoload_0 addr=0x0232987c name=Comm_RequestStop

// The Comm_RequestEnd shape, setting the state word to 0xb instead of clearing it.

#pragma thumb on
extern "C" {
extern int Comm_GetState(void);
extern void Comm_BeginRequest(void (*)(void), int);
extern void Comm_OnBeginRequest(void);
extern int G_023bd5e0[];
void Comm_RequestStop(void)
{
    if (Comm_GetState() != 0) {
        G_023bd5e0[2] = 0xb;
        Comm_BeginRequest(Comm_OnBeginRequest, 1);
    }
}
}

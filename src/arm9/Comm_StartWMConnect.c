// decomp: module=unk_autoload_0 addr=0x0232af28 name=Comm_StartWMConnect
#pragma thumb on

extern int Comm_HasFailed(void);
extern int WM_StartConnectEx(void (*)(void), int, int, int, int);
extern void Comm_SetState(int);
extern void Comm_OnChildEvent(void);

void Comm_StartWMConnect(int a)
{
    if (Comm_HasFailed() == 0 && WM_StartConnectEx(Comm_OnChildEvent, a, 0, 1, 0) != 2)
        Comm_SetState(0xc);
}

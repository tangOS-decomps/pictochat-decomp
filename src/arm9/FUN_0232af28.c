// decomp: module=unk_autoload_0 addr=0x0232af28 name=FUN_0232af28
#pragma thumb on

extern int FUN_02329c00(void);
extern int WM_StartConnectEx(void (*)(void), int, int, int, int);
extern void Comm_SetState(int);
extern void Comm_OnChildEvent(void);

void FUN_0232af28(int a)
{
    if (FUN_02329c00() == 0 && WM_StartConnectEx(Comm_OnChildEvent, a, 0, 1, 0) != 2)
        Comm_SetState(0xc);
}

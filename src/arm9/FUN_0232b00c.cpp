//cpp
// decomp: module=unk_autoload_0 addr=0x0232b00c name=FUN_0232b00c

// Registers Comm_OnDisconnectDone through WM_Disconnect and reports a fault when the
// registration does not return 2. The pool word is the Thumb address of the
// immediately following function.

#pragma thumb on
extern "C" {
extern int FUN_02329c00(void);
extern int WM_Disconnect(void (*)(void), int);
extern void Comm_SetState(int);
extern void Comm_OnDisconnectDone(void);
void FUN_0232b00c(int a)
{
    if (FUN_02329c00() == 0 && WM_Disconnect(Comm_OnDisconnectDone, a) != 2)
        Comm_SetState(0xc);
}
}

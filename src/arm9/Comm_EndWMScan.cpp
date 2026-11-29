//cpp
// decomp: module=unk_autoload_0 addr=0x0232a16c name=Comm_EndWMScan

#pragma thumb on
extern "C" {
extern int Comm_HasFailed(void);
extern int WM_EndScan(void (*)(void));
extern void Comm_SetState(int);
extern void Comm_OnScanEnd(void);
void Comm_EndWMScan(void)
{
    if (Comm_HasFailed() == 0 && WM_EndScan(Comm_OnScanEnd) != 2)
        Comm_SetState(0xc);
}
}

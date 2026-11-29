// decomp: module=unk_autoload_0 addr=0x0232a0b8 name=Comm_StartWMScan
#pragma thumb on
extern int Comm_HasFailed(void);
extern void Comm_SetupScanParam(void);
extern int WM_StartScan(void (*)(void), int);
extern void Comm_SetState(int);
extern void Comm_OnScanEvent(void);
extern int G_023bd60c[];

void Comm_StartWMScan(void)
{
    if (Comm_HasFailed() == 0 && (Comm_SetupScanParam(), WM_StartScan(Comm_OnScanEvent, G_023bd60c[6]) != 2))
        Comm_SetState(0xc);
}

//cpp
// decomp: module=unk_autoload_0 addr=0x0232a16c name=Comm_EndWMScan

// Registers Comm_OnScanEnd as a callback through WM_EndScan and reports a fault
// via Comm_SetState(0xc) if registration does not return 2. Registration is only
// attempted when Comm_HasFailed reports zero.
//
// The pool word is the Thumb address of the immediately following function, so
// the argument is that function itself, not data.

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

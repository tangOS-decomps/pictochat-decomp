//cpp
// decomp: module=unk_autoload_0 addr=0x023298c0 name=FUN_023298c0

// Registers Comm_OnBeginRequest through Comm_BeginRequest when FUN_0232996c reports
// non-zero - the callback-pool-word shape of FUN_0232a16c.

#pragma thumb on
extern "C" {
extern int FUN_0232996c(void);
extern void Comm_BeginRequest(void (*)(void), int);
extern void Comm_OnBeginRequest(void);
void FUN_023298c0(void)
{
    if (FUN_0232996c() != 0) Comm_BeginRequest(Comm_OnBeginRequest, 1);
}
}

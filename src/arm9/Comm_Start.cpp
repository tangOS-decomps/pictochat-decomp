//cpp
// decomp: module=unk_autoload_0 addr=0x02329804 name=Comm_Start

// Sets the state word at G_023bd5e0+8 to 1, then runs Comm_InitializeWM and
// Comm_WaitForReady(0).

#pragma thumb on
extern "C" {
extern void Comm_InitializeWM(void);
extern void Comm_WaitForReady(int);
extern int G_023bd5e0[];
void Comm_Start(void)
{
    G_023bd5e0[2] = 1;
    Comm_InitializeWM();
    Comm_WaitForReady(0);
}
}

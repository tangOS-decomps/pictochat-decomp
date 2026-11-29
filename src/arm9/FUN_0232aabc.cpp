//cpp
// decomp: module=unk_autoload_0 addr=0x0232aabc name=FUN_0232aabc

// Releases the registration at G_023bd698+0x54 through OS_CancelAlarm and clears
// the slot, but only if it is occupied.

#pragma thumb on
extern "C" {
extern void OS_CancelAlarm(int *);
extern int G_023bd698[];
extern int G_023bd6fc[];
void FUN_0232aabc(void)
{
    if (G_023bd698[0x15] != 0) {
        OS_CancelAlarm(G_023bd6fc);
        G_023bd698[0x15] = 0;
    }
}
}

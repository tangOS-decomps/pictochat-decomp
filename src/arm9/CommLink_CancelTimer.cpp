//cpp
// decomp: module=unk_autoload_0 addr=0x0232aabc name=CommLink_CancelTimer

// Releases the registration at G_023bd698+0x54 through OS_CancelAlarm and clears
// the slot, but only if it is occupied.

#pragma thumb on
extern "C" {
extern void OS_CancelAlarm(int *);
extern int G_023bd698[];
extern int G_023bd6fc[];
void CommLink_CancelTimer(void)
{
    if (G_023bd698[0x15] != 0) {
        OS_CancelAlarm(G_023bd6fc);
        G_023bd698[0x15] = 0;
    }
}
}

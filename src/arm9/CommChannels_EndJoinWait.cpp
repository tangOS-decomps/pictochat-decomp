//cpp
// decomp: module=unk_autoload_0 addr=0x02329f90 name=CommChannels_EndJoinWait

// Sets the flag at G_023bd60c+0x10, registers G_023bd640 with OS_CancelAlarm, then
// runs CommChannels_EndScan.

#pragma thumb on
extern "C" {
extern void OS_CancelAlarm(int *);
extern void CommChannels_EndScan(void);
extern int G_023bd60c[];
extern int G_023bd640[];
void CommChannels_EndJoinWait(void)
{
    G_023bd60c[4] = 1;
    OS_CancelAlarm(G_023bd640);
    CommChannels_EndScan();
}
}

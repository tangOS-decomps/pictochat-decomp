//cpp
// decomp: module=unk_autoload_0 addr=0x02329e80 name=CommChannels_EndScan

#pragma thumb on
extern "C" {
extern int G_023bd60c[];
extern int G_023bd66c[];
extern void OS_CancelAlarm(int*);
int CommChannels_EndScan(void) { G_023bd60c[3] = 1; OS_CancelAlarm(G_023bd66c); return 1; }
}

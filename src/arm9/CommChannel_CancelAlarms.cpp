//cpp
// decomp: module=unk_autoload_0 addr=0x0232b6a4 name=CommChannel_CancelAlarms

#pragma thumb on
extern "C" {
extern void OS_CancelAlarms(int);
void CommChannel_CancelAlarms(unsigned char* a) { OS_CancelAlarms(a[0] + 0x80); }
}

//cpp
// decomp: module=unk_autoload_0 addr=0x02337990 name=SNDi_UnlockMutex

#pragma thumb on
extern "C" {
extern void OS_UnlockMutex(int*);
extern int G_023c1934;
void SNDi_UnlockMutex(void) {
    OS_UnlockMutex(&G_023c1934);
}
}

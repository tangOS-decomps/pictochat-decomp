//cpp
// decomp: module=unk_autoload_0 addr=0x02337980 name=SNDi_LockMutex

#pragma thumb on
extern "C" {
extern void OS_LockMutex(int*);
extern int G_023c1934;
void SNDi_LockMutex(void) {
    OS_LockMutex(&G_023c1934);
}
}

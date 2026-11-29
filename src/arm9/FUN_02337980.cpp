//cpp
// decomp: module=unk_autoload_0 addr=0x02337980 name=FUN_02337980

#pragma thumb on
extern "C" {
extern void OS_LockMutex(int*);
extern int G_023c1934;
void FUN_02337980(void) {
    OS_LockMutex(&G_023c1934);
}
}

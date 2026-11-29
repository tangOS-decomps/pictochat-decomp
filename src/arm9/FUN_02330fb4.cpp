//cpp
// decomp: module=unk_autoload_0 addr=0x02330fb4 name=FUN_02330fb4

#pragma thumb on
extern "C" {
extern int OS_DisableInterrupts(int*);
extern void FUN_02330c4c(void);
extern void OS_RestoreInterrupts(int);
void FUN_02330fb4(int* a) { int b = OS_DisableInterrupts(a); a[25] = 1; FUN_02330c4c(); OS_RestoreInterrupts(b); }
}

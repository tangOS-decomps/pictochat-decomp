//cpp
// decomp: module=unk_autoload_0 addr=0x02322b90 name=FUN_02322b90

#pragma thumb on
extern "C" {
extern void FUN_02322968(void);
extern void Sound_Update(void);
extern int* FUN_0232254c(void);
void FUN_02322b90(void) { FUN_02322968(); Sound_Update(); FUN_0232254c()[1]++; }
}

//cpp
// decomp: module=unk_autoload_0 addr=0x02327c54 name=FUN_02327c54

#pragma thumb on
extern "C" {
extern int FUN_02326bac(int);
extern void Sound_PlaySeq(int);
void FUN_02327c54(int* a) { if (FUN_02326bac(a[4]) != 0) { Sound_PlaySeq(5); } else { Sound_PlaySeq(15); } }
}

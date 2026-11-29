//cpp
// decomp: module=unk_autoload_0 addr=0x02327c54 name=FUN_02327c54

#pragma thumb on
extern "C" {
extern int ChatLog_OverlayScrolledImage(int);
extern void Sound_PlaySeq(int);
void FUN_02327c54(int* a) { if (ChatLog_OverlayScrolledImage(a[4]) != 0) { Sound_PlaySeq(5); } else { Sound_PlaySeq(15); } }
}

//cpp
// decomp: module=unk_autoload_0 addr=0x023376fc name=SND_StartPreparedSeq

#pragma thumb on
extern "C" {
extern void PushCommand_impl(int, int, int, int, int);
void SND_StartPreparedSeq(int a) { PushCommand_impl(3, a, 0, 0, 0); }
}

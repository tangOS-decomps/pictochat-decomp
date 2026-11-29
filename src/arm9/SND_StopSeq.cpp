//cpp
// decomp: module=unk_autoload_0 addr=0x023376cc name=SND_StopSeq

#pragma thumb on
extern "C" {
extern void PushCommand_impl(int, int, int, int, int);
void SND_StopSeq(int a) { PushCommand_impl(1, a, 0, 0, 0); }
}

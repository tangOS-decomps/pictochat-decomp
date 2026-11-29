//cpp
// decomp: module=unk_autoload_0 addr=0x0233791c name=SND_SetSurroundDecay

#pragma thumb on
extern "C" {
extern void PushCommand_impl(int, int, int, int, int);
void SND_SetSurroundDecay(int a) { PushCommand_impl(22, a, 0, 0, 0); }
}

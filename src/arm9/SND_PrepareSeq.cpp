//cpp
// decomp: module=unk_autoload_0 addr=0x023376e0 name=SND_PrepareSeq

// Forwards its four arguments to the PushCommand_impl dispatcher under opcode 2.

#pragma thumb on
extern "C" {
extern void PushCommand_impl(int, int, int, int, int);
void SND_PrepareSeq(int a, int b, int c, int d)
{
    PushCommand_impl(2, a, b, c, d);
}
}

//cpp
// decomp: module=unk_autoload_0 addr=0x02337818 name=SND_LockChannel

// Forwards to the PushCommand_impl dispatcher under opcode 0x1a, with the two
// trailing arguments fixed at zero.

#pragma thumb on
extern "C" {
extern void PushCommand_impl(int, int, int, int, int);
void SND_LockChannel(int a, int b)
{
    PushCommand_impl(0x1a, a, b, 0, 0);
}
}

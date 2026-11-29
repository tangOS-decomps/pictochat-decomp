// decomp: module=unk_autoload_0 addr=0x02337750 name=SND_SetTrackAllocatableChannel
extern void PushCommand_impl(int, int, int, int, int);

void SND_SetTrackAllocatableChannel(int a, int b, int c)
{
    PushCommand_impl(9, a, b, c, 0);
}

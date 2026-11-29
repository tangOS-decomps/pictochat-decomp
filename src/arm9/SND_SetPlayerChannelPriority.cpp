//cpp
// decomp: module=unk_autoload_0 addr=0x02337720 name=SND_SetPlayerChannelPriority

#pragma thumb on
extern "C" {
extern void SNDi_SetPlayerParam(int,int,int,int);
void SND_SetPlayerChannelPriority(int a, int b) { SNDi_SetPlayerParam(a, 4, b, 1); }
}

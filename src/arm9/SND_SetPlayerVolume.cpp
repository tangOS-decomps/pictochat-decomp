//cpp
// decomp: module=unk_autoload_0 addr=0x02337710 name=SND_SetPlayerVolume

#pragma thumb on
extern "C" {
extern void SNDi_SetPlayerParam(int,int,int,int);
void SND_SetPlayerVolume(int a, int b) { SNDi_SetPlayerParam(a, 6, b, 2); }
}

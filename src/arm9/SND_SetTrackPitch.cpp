//cpp
// decomp: module=unk_autoload_0 addr=0x02337730 name=SND_SetTrackPitch

#pragma thumb on
extern "C" {
extern void SNDi_SetTrackParam(int, int, int, int, int);
void SND_SetTrackPitch(int a, int b, int c) { SNDi_SetTrackParam(a, b, 0xc, c, 2); }
}

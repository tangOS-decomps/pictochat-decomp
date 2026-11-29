//cpp
// decomp: module=unk_autoload_0 addr=0x02337740 name=SND_SetTrackPan

#pragma thumb on
extern "C" {
extern void SNDi_SetTrackParam(int, int, int, int, int);
void SND_SetTrackPan(int a, int b, int c) { SNDi_SetTrackParam(a, b, 0x1a, c, 1); }
}

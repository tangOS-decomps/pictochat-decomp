//cpp
// decomp: module=unk_autoload_0 addr=0x023278e0 name=PenSound_Stop
extern "C" {
extern void NNS_SndPlayerStopSeq(char *, int);
extern char G_0239fe38[];
void PenSound_Stop(void) {
    NNS_SndPlayerStopSeq(G_0239fe38, 0);
}
}

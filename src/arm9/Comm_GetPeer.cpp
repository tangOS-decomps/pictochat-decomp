//cpp
// decomp: module=unk_autoload_0 addr=0x023292a8 name=Comm_GetPeer

#pragma thumb on
extern "C" {
extern int G_023a0f70[];
void* Comm_GetPeer(int a) { return (char*)G_023a0f70 + (a * 0x58); }
}

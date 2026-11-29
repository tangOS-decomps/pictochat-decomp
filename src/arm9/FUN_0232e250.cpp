//cpp
// decomp: module=unk_autoload_0 addr=0x0232e250 name=FUN_0232e250

#pragma thumb on
extern "C" {
extern int NNSi_FndFindListContainHeap(int);
extern void NNS_FndRemoveListObject(int, int);
void FUN_0232e250(int a) { int b = NNSi_FndFindListContainHeap(a); NNS_FndRemoveListObject(b, a); }
}

// decomp: module=unk_autoload_0 addr=0x0232f780 name=NNS_SndHeapCreate
#include "include/nns_sndheap.h"

void NNS_FndDestroyFrmHeap(NNSiFndHeapHead *heap);

NNSSndHeapHandle NNS_SndHeapCreate(void *startAddress, u32 size)
{
    u8 *end = (u8 *)startAddress + size;
    u8 *start = (u8 *)(((u32)startAddress + 3) & ~3);
    NNSSndHeap *heap;
    NNSiFndHeapHead *frmHeap;

    if (start > end)
        return NULL;
    if (end - start < sizeof(NNSSndHeap))
        return NULL;

    frmHeap = NNS_FndCreateFrmHeapEx(start + sizeof(NNSSndHeap), end - start - sizeof(NNSSndHeap), 0);
    if (frmHeap == NULL)
        return NULL;

    heap = (NNSSndHeap *)start;
    if (!NNSi_SndHeapInit(heap, frmHeap)) {
        NNS_FndDestroyFrmHeap(frmHeap);
        return NULL;
    }

    return heap;
}

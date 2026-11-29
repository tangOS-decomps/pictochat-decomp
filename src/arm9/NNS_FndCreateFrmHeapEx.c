// decomp: module=unk_autoload_0 addr=0x0232e6e8 name=NNS_FndCreateFrmHeapEx
#include "include/nns_fnd.h"

#define MIN_ALIGNMENT 4

NNSiFndHeapHead *NNS_FndCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag)
{
    void *endAddress = NNSi_FndRoundDownPtr(AddU32ToPtr(startAddress, size), MIN_ALIGNMENT);

    startAddress = NNSi_FndRoundUpPtr(startAddress, MIN_ALIGNMENT);
    if ((u32)startAddress > (u32)endAddress
        || GetOffsetFromPtr(startAddress, endAddress) < sizeof(NNSiFndHeapHead) + sizeof(NNSiFndFrmHeapHead))
        return NNS_FND_HEAP_INVALID_HANDLE;

    return NNSi_FndInitFrameHeap(startAddress, endAddress, optFlag);
}

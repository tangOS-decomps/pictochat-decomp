// decomp: module=unk_autoload_0 addr=0x0232e5a0 name=NNS_FndCreateExpHeapEx
#include "include/nns_fnd.h"

#define MIN_ALIGNMENT 4

NNSiFndHeapHead *NNS_FndCreateExpHeapEx(void *startAddress, u32 size, u16 optFlag)
{
    void *endAddress = NNSi_FndRoundDownPtr(AddU32ToPtr(startAddress, size), MIN_ALIGNMENT);

    startAddress = NNSi_FndRoundUpPtr(startAddress, MIN_ALIGNMENT);
    if ((u32)startAddress > (u32)endAddress
        || GetOffsetFromPtr(startAddress, endAddress) < sizeof(NNSiFndHeapHead) + sizeof(NNSiFndExpHeapHead)
                                                            + sizeof(NNSiFndExpHeapMBlockHead) + MIN_ALIGNMENT)
        return NNS_FND_HEAP_INVALID_HANDLE;

    return NNSi_FndInitExpHeap(startAddress, endAddress, optFlag);
}

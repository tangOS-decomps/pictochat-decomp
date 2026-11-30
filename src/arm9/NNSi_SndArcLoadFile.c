// decomp: module=unk_autoload_0 addr=0x0232fa24 name=NNSi_SndArcLoadFile
#include "include/nns_sndarc.h"
#include "include/nitro/os/cache.h"

void *NNSi_SndArcLoadFile(u32 fileId, NNSSndHeapDisposeCallback callback, u32 data1, u32 data2,
                          NNSSndHeapHandle heap)
{
    u32 fileSize = NNS_SndArcGetFileSize(fileId);
    void *buffer;

    if (fileSize == 0)
        return NULL;
    if (heap == NULL)
        return NULL;

    buffer = NNS_SndHeapAlloc(heap, fileSize + 32, callback, data1, data2);
    if (buffer == NULL)
        return NULL;

    if (NNSi_SndArcReadFile(fileId, buffer, fileSize, 0) != fileSize)
        return NULL;

    DC_StoreRange(buffer, fileSize);
    return buffer;
}

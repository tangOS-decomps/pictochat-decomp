#ifndef NNS_SNDHEAP_H
#define NNS_SNDHEAP_H

// NitroSystem sound heap (snd heap.c): a frame heap split into sections, each
// holding a list of blocks with an optional dispose callback, so loaded sound
// data can be thrown away a section at a time.

#include "include/nns_snd.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NNSSndHeapBlock {
    NNSFndLink link;                    // 0x00: in NNSSndHeapSection.blockList
    u32 size;                           // 0x08
    NNSSndHeapDisposeCallback callback; // 0x0c
    u32 data1;                          // 0x10
    u32 data2;                          // 0x14
    u8 padding[8];
    u8 buffer[0];                       // 0x20: what the caller gets
} NNSSndHeapBlock;

typedef struct NNSSndHeapSection {
    NNSFndList blockList;               // 0x00
    NNSFndLink link;                    // 0x0c: in NNSSndHeap.sectionList
} NNSSndHeapSection;

typedef struct NNSSndHeap {
    NNSiFndHeapHead *handle;            // 0x00: the frame heap
    NNSFndList sectionList;             // 0x04
} NNSSndHeap;

void NNS_FndDestroyFrmHeap(NNSiFndHeapHead *frmHeap);       // NNS_FndDestroyFrmHeap (no symbol row)

BOOL NNSi_SndHeapInit(NNSSndHeap *heap, NNSiFndHeapHead *frmHeap);
BOOL NNSi_SndHeapNewSection(NNSSndHeap *heap);
void NNSi_SndHeapInitSection(NNSSndHeapSection *section);
void NNSi_SndHeapFlushCommand(void);

#ifdef __cplusplus
}
#endif

#endif // NNS_SNDHEAP_H

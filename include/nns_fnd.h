#ifndef NNS_FND_H
#define NNS_FND_H

// NitroSystem foundation library (NNS_Fnd): intrusive lists and the heap
// bookkeeping built on them.

#include "include/nds/types.h"

#ifndef NULL
#define NULL 0
#endif
#ifndef NNS_BOOL_DEFINED
#define NNS_BOOL_DEFINED
typedef int BOOL;
#endif
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

// Embedded in each listed object, at list->offset bytes from its start.
typedef struct NNSFndLink {
    void *prevObject;
    void *nextObject;
} NNSFndLink;

typedef struct NNSFndList {
    void *headObject;       // 0x00
    void *tailObject;       // 0x04
    u16 numObjects;         // 0x08
    u16 offset;             // 0x0a: where the NNSFndLink sits in each object
} NNSFndList;

// Bit-field helpers the NitroSystem sources use on attribute words.
#define NNSi_FndGetBitValue(data, st, bits) (((data) >> (st)) & ((1 << (bits)) - 1))
#define NNSi_FndSetBitValue(data, st, bits, val)                            do {                                                                        u32 maskBits = (u32)((1 << (bits)) - 1);                                u32 newVal = (val) & maskBits;                                          (data) &= ~(maskBits << (st));                                          (data) |= newVal << (st);                                           } while (0)

#define NNS_FND_OBJ_TO_LINK(list, obj) ((NNSFndLink *)((u32)(obj) + (list)->offset))

// Common header at the start of every heap.
typedef struct NNSiFndHeapHead {
    u32 signature;          // 0x00
    NNSFndLink link;        // 0x04: in the parent heap's childList
    NNSFndList childList;   // 0x0c: heaps created inside this one
    void *heapStart;        // 0x18
    void *heapEnd;          // 0x1c
    u32 attribute;          // 0x20
} NNSiFndHeapHead;

#define NNSI_HEAP_LINK_OFFSET ((u16)(u32)&((NNSiFndHeapHead *)0)->link)

// Expanded heap: the heap head is followed by this, then the managed region.
// Every block, free or used, starts with an NNSiFndExpHeapMBlockHead.
typedef struct NNSiFndExpHeapMBlockHead NNSiFndExpHeapMBlockHead;

struct NNSiFndExpHeapMBlockHead {
    u16 signature;                          // 0x00: 'FR' free, 'UD' used
    u16 attribute;                          // 0x02: groupID 0-7, alignment 8-14, allocDir 15
    u32 blockSize;                          // 0x04: bytes after this header
    NNSiFndExpHeapMBlockHead *pMBHeadPrev;  // 0x08
    NNSiFndExpHeapMBlockHead *pMBHeadNext;  // 0x0c
};

typedef struct NNSiFndExpMBlockList {
    NNSiFndExpHeapMBlockHead *head;
    NNSiFndExpHeapMBlockHead *tail;
} NNSiFndExpMBlockList;

typedef struct NNSiFndExpHeapHead {
    NNSiFndExpMBlockList mbFreeList;    // 0x00
    NNSiFndExpMBlockList mbUsedList;    // 0x08
    u16 groupID;                        // 0x10
    u16 feature;                        // 0x12: bit 0 = alloc mode
} NNSiFndExpHeapHead;

// Frame heap: allocations grow from both ends; states saved with a tag can be
// restored to free everything allocated since.
typedef struct NNSiFndFrmHeapState NNSiFndFrmHeapState;
struct NNSiFndFrmHeapState {
    u32 tagName;                        // 0x00
    void *headAllocator;                // 0x04
    void *tailAllocator;                // 0x08
    NNSiFndFrmHeapState *pPrevState;    // 0x0c
};

typedef struct NNSiFndFrmHeapHead {
    void *headAllocator;                // 0x00: next free byte from the front
    void *tailAllocator;                // 0x04: end of free space at the back
    NNSiFndFrmHeapState *pState;        // 0x08: most recently saved state
} NNSiFndFrmHeapHead;

typedef struct NNSiMemRegion {
    void *start;
    void *end;
} NNSiMemRegion;

#define NNS_FND_EXPHEAP_ALLOC_MODE_FIRST 0
#define NNS_FND_EXPHEAP_ALLOC_MODE_NEAR 1

#define NNS_FND_HEAP_INVALID_HANDLE NULL
#define NNS_FND_HEAP_OPT_0_CLEAR 1   // zero blocks on allocation

#define NNS_FND_EXPHEAP_ALLOC_DIR_FRONT 0
#define NNS_FND_EXPHEAP_ALLOC_DIR_REAR 1

#ifndef offsetof
#define offsetof(type, member) ((u32)&((type *)0)->member)
#endif

#define NNS_FND_FRMHEAP_FREE_HEAD 1
#define NNS_FND_FRMHEAP_FREE_TAIL 2
#define NNS_FND_FRMHEAP_FREE_ALL (NNS_FND_FRMHEAP_FREE_HEAD | NNS_FND_FRMHEAP_FREE_TAIL)

#define NNSI_FRMHEAP_SIGNATURE 0x46524D48   // 'FRMH'
#define NNSI_EXPHEAP_SIGNATURE 0x45585048   // 'EXPH'
#define NNSI_EXPHEAP_FREE_SIGNATURE 0x4652  // 'FR'
#define NNSI_EXPHEAP_USED_SIGNATURE 0x5544  // 'UD'

void NNS_FndInitList(NNSFndList *list, u16 offset);
void NNS_FndAppendListObject(NNSFndList *list, void *object);
void NNS_FndPrependListObject(NNSFndList *list, void *object);
void NNS_FndInsertListObject(NNSFndList *list, void *target, void *object);
void NNS_FndRemoveListObject(NNSFndList *list, void *object);
void *NNS_FndGetNextListObject(NNSFndList *list, void *object);
void *NNS_FndGetPrevListObject(NNSFndList *list, void *object);

// File-local helpers in the SDK sources, given NNSi_ names here.
void NNSi_FndSetFirstListObject(NNSFndList *list, void *object);
NNSiFndHeapHead *NNSi_FndFindContainHeap(NNSFndList *list, const void *memBlock);
NNSFndList *NNSi_FndFindListContainHeap(const void *memBlock);
void NNSi_FndInitHeapHead(NNSiFndHeapHead *heap, u32 signature, void *heapStart, void *heapEnd, u16 optFlag);
void NNSi_FndFinalizeHeap(NNSiFndHeapHead *heap);

void NNSi_FndGetRegionOfMBlock(NNSiMemRegion *region, NNSiFndExpHeapMBlockHead *block);
NNSiFndExpHeapMBlockHead *NNSi_FndRemoveMBlock(NNSiFndExpMBlockList *list, NNSiFndExpHeapMBlockHead *block);
NNSiFndExpHeapMBlockHead *NNSi_FndInsertMBlock(NNSiFndExpMBlockList *list, NNSiFndExpHeapMBlockHead *target,
                                               NNSiFndExpHeapMBlockHead *prev);
NNSiFndExpHeapMBlockHead *NNSi_FndInitMBlock(const NNSiMemRegion *region, u16 signature);
void *NNSi_FndAllocUsedBlockFromFreeBlock(NNSiFndExpHeapHead *expHeap, NNSiFndExpHeapMBlockHead *freeBlock,
                                          void *mem, u32 size, u16 direction);
void *NNSi_FndAllocFromHead(NNSiFndHeapHead *heap, u32 size, int alignment);
void *NNSi_FndAllocFromTail(NNSiFndHeapHead *heap, u32 size, int alignment);
BOOL NNSi_FndRecycleRegion(NNSiFndExpHeapHead *expHeap, const NNSiMemRegion *region);
NNSiFndHeapHead *NNSi_FndInitFrameHeap(void *startAddress, void *endAddress, u16 optFlag);
void *NNSi_FndFrmAllocFromHead(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment);
void *NNSi_FndFrmAllocFromTail(NNSiFndFrmHeapHead *frmHeap, u32 size, int alignment);
void NNSi_FndFrmFreeHead(NNSiFndHeapHead *heap);
void NNSi_FndFrmFreeTail(NNSiFndHeapHead *heap);
NNSiFndHeapHead *NNSi_FndInitExpHeap(void *startAddress, void *endAddress, u16 optFlag);
NNSiFndHeapHead *NNS_FndCreateExpHeapEx(void *startAddress, u32 size, u16 optFlag);
void NNS_FndFreeToExpHeap(NNSiFndHeapHead *heap, void *memBlock);
NNSiFndHeapHead *NNS_FndCreateFrmHeapEx(void *startAddress, u32 size, u16 optFlag);
void *NNS_FndAllocFromFrmHeapEx(NNSiFndHeapHead *heap, u32 size, int alignment);
void NNS_FndFreeToFrmHeap(NNSiFndHeapHead *heap, int mode);

void MIi_CpuClear32(u32 value, void *dst, u32 size);    // MIi_CpuClear32, not matched yet

// Small helpers the expanded-heap code inlines.
#define NNSI_EXPHEAP_MIN_FREE_BLOCK_SIZE 4
static inline u32 GetOffsetFromPtr(const void *start, const void *end)
{
    return (u32)end - (u32)start;
}

static inline void *AddU32ToPtr(void *ptr, u32 val)
{
    return (void *)(val + (u32)ptr);
}

static inline void *SubU32ToPtr(void *ptr, u32 val)
{
    return (void *)((u32)ptr - val);
}

static inline int ComparePtr(const void *a, const void *b)
{
    return (int)((u32)a - (u32)b);
}

#define NNSi_FndRoundUpPtr(ptr, alignment)     ((void *)((((alignment) - 1) + (u32)(ptr)) & ~((alignment) - 1)))
#define NNSi_FndRoundUp(value, alignment) (((value) + ((alignment) - 1)) & ~((alignment) - 1))
#define NNSi_FndRoundDownPtr(ptr, alignment)     ((void *)((u32)(ptr) & ~((alignment) - 1)))

static inline NNSiFndExpHeapHead *GetExpHeapHeadPtrFromHeapHead(NNSiFndHeapHead *heap)
{
    return (NNSiFndExpHeapHead *)AddU32ToPtr(heap, sizeof(NNSiFndHeapHead));
}

static inline NNSiFndFrmHeapHead *GetFrmHeapHeadPtrFromHeapHead(NNSiFndHeapHead *heap)
{
    return (NNSiFndFrmHeapHead *)AddU32ToPtr(heap, sizeof(NNSiFndHeapHead));
}

static inline NNSiFndHeapHead *GetHeapHeadPtrFromFrmHeapHead(NNSiFndFrmHeapHead *frmHeap)
{
    return (NNSiFndHeapHead *)SubU32ToPtr(frmHeap, sizeof(NNSiFndHeapHead));
}

static inline void *GetMemPtrForMBlock(NNSiFndExpHeapMBlockHead *block)
{
    return block + 1;
}

static inline NNSiFndExpHeapMBlockHead *GetMBlockHeadPtr(void *memBlock)
{
    return (NNSiFndExpHeapMBlockHead *)SubU32ToPtr(memBlock, sizeof(NNSiFndExpHeapMBlockHead));
}

static inline void *GetMBlockEndAddr(NNSiFndExpHeapMBlockHead *block)
{
    return AddU32ToPtr(GetMemPtrForMBlock(block), block->blockSize);
}

static inline u16 GetAllocMode(NNSiFndExpHeapHead *expHeap)
{
    return (u16)NNSi_FndGetBitValue(expHeap->feature, 0, 1);
}

static inline void FillAllocMemory(NNSiFndHeapHead *heap, void *address, u32 size)
{
    if ((u16)NNSi_FndGetBitValue(heap->attribute, 0, 8) & NNS_FND_HEAP_OPT_0_CLEAR)
        MIi_CpuClear32(0, address, size);
}

static inline void SetAllocDirForMBlock(NNSiFndExpHeapMBlockHead *block, u16 direction)
{
    NNSi_FndSetBitValue(block->attribute, 15, 1, direction);
}

static inline void SetAlignmentForMBlock(NNSiFndExpHeapMBlockHead *block, u16 alignment)
{
    NNSi_FndSetBitValue(block->attribute, 8, 7, alignment);
}

static inline void SetGroupIDForMBlock(NNSiFndExpHeapMBlockHead *block, u16 groupID)
{
    NNSi_FndSetBitValue(block->attribute, 0, 8, groupID);
}

// Top-level heaps (the ones not created inside another heap).
extern NNSFndList G_023be524;
#define sRootList G_023be524
extern int G_023be520;
#define sRootListInitialized G_023be520

#ifdef __cplusplus
}
#endif

#endif // NNS_FND_H

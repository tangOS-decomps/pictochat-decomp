#ifndef NNS_FND_H
#define NNS_FND_H

// NitroSystem foundation library (NNS_Fnd): intrusive lists and the heap
// bookkeeping built on them.

#include "include/nds/types.h"

#ifndef NULL
#define NULL 0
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

// Top-level heaps (the ones not created inside another heap).
extern NNSFndList G_023be524;
#define sRootList G_023be524

#ifdef __cplusplus
}
#endif

#endif // NNS_FND_H

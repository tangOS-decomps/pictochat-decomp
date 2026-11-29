// decomp: module=arm7 addr=0x022c5ed8 name=OS_CreateHeap
// flags: -O4,s -noThumb

// Carves a heap out of [start, end) (rounded in to 32 bytes) in the first unused
// slot of the arena's heap table. Returns the handle, or -1 when no slot is free.

typedef struct Cell {
    struct Cell *prev;
    struct Cell *next;
    long size;
} Cell;

typedef struct HeapDesc {
    long size;
    Cell *free;
    Cell *allocated;
} HeapDesc;

typedef struct OSHeapInfo {
    int currentHeap;
    int numHeaps;
    void *arenaStart;
    void *arenaEnd;
    HeapDesc *heapArray;
} OSHeapInfo;

extern OSHeapInfo *G_03805168[];
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);

int OS_CreateHeap(int id, void *start, void *end)
{
    int e = OS_DisableInterrupts();
    OSHeapInfo *info = G_03805168[id];
    int handle;
    HeapDesc *hd;
    Cell *cell;

    start = (void *)(((unsigned int)start + 0x1f) & ~0x1f);
    end = (void *)((unsigned int)end & ~0x1f);
    for (handle = 0; handle < info->numHeaps; handle++) {
        hd = &info->heapArray[handle];
        if (hd->size < 0) {
            hd->size = (char *)end - (char *)start;
            cell = (Cell *)start;
            cell->prev = 0;
            cell->next = 0;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = 0;
            OS_RestoreInterrupts(e);
            return handle;
        }
    }
    OS_RestoreInterrupts(e);
    return -1;
}

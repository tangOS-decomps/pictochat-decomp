// decomp: module=arm7 addr=0x022c5d90 name=OS_FreeToHeap
// flags: -O4,s -noThumb

typedef struct Cell {
    struct Cell *prev;
    struct Cell *next;
    int size;
} Cell;

typedef struct HeapDesc {
    int size;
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

#define HEADERSIZE 0x20

extern OSHeapInfo *G_03805168[];

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern Cell *DLExtract(Cell *list, Cell *cell);
extern Cell *DLInsert(Cell *list, Cell *cell);

void OS_FreeToHeap(int id, int heap, void *ptr)
{
    OSHeapInfo *heapInfo;
    HeapDesc *hd;
    Cell *cell;
    int enabled;

    enabled = OS_DisableInterrupts();
    heapInfo = G_03805168[id];

    if (heap < 0) {
        heap = heapInfo->currentHeap;
    }
    cell = (Cell *)((char *)ptr - HEADERSIZE);
    hd = &heapInfo->heapArray[heap];
    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = DLInsert(hd->free, cell);
    OS_RestoreInterrupts(enabled);
}

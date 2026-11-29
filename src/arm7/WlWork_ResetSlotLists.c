// decomp: module=arm7 addr=0x022d6c00 name=WlWork_ResetSlotLists
// flags: -O4,s -noThumb
//
// Empties the four index lists of the shared wireless work area (0xffff = no
// entry) and gives each of the 24 slots its buffer from the static table.

typedef struct WlTxQueueEntry {
    unsigned short head;            /* +0x0 */
    unsigned short count;           /* +0x2 */
    void *buffer;                   /* +0x4 */
} WlTxQueueEntry;

typedef struct WlWork {
    volatile unsigned short tail[4];    /* +0x00 */
    volatile unsigned short head[4];    /* +0x08 */
    unsigned short unk_10;              /* +0x10 */
    unsigned short unk_12;              /* +0x12 */
    unsigned char pad[0xa8];
    WlTxQueueEntry entry[24];           /* +0xbc */
} WlWork;

extern WlWork *G_0380fff4;
extern void *const G_02316374[24];
extern void FUN_037c5628(int a, int b);

void WlWork_ResetSlotLists(void)
{
    WlWork *work = G_0380fff4;
    unsigned int i;

    work->unk_10 = 0;
    work->unk_12 = 0;
    for (i = 0; i < 4; i++) {
        work->tail[i] = work->head[i] = 0xffff;
    }
    for (i = 0; i < 24; i++) {
        work->entry[i].head = 0xffff;
        work->entry[i].count = 0;
        work->entry[i].buffer = G_02316374[i];
    }
    FUN_037c5628(3, 0xc);
}

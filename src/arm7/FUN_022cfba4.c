// decomp: module=arm7 addr=0x022cfba4 name=FUN_022cfba4
// flags: -O4,s -noThumb

typedef struct WlMsg {
    unsigned char unk00[0xc];
    unsigned short command;     /* +0x0c */
    unsigned short arg;         /* +0x0e */
} WlMsg;

typedef struct WlHeapRef {
    unsigned char unk000[0x544];
    void *heap;                 /* +0x544 */
    void *arena;                /* +0x548 */
} WlHeapRef;

extern WlHeapRef G_023190dc;
extern char G_023180dc[];
extern char G_02318104[];

extern WlMsg *FUN_037ca460(void *heap, void *arena, unsigned int size);
extern int FUN_037c9e90(void *queue, void *msg, int flags);
extern void FUN_022cfa44(void *msg);
extern unsigned short *FUN_037d14bc(void);
extern void FUN_037d1464(unsigned short *ind);

void FUN_022cfba4(void)
{
    char *base = G_023180dc;
    WlMsg *msg = FUN_037ca460(G_023190dc.heap, G_023190dc.arena, 0x40);

    msg->command = 0x185;
    msg->arg = 0;
    if (FUN_037c9e90(G_02318104, msg, 0) == 0) {
        FUN_022cfa44(msg);
        if (*(int *)(base + 0x1000 + 0x54c) != 0) {
            unsigned short *ind = FUN_037d14bc();
            ind[0] = 0x80;
            ind[1] = 8;
            ind[2] = 0x16;
            ind[3] = 0x80;
            FUN_037d1464(ind);
        }
    }
}

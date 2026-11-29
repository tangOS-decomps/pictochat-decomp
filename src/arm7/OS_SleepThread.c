// decomp: module=arm7 addr=0x022c5274 name=OS_SleepThread
// flags: -O4,s -noThumb
typedef struct Sched5274 {
    char pad[0x48];
    int f48;
    char pad2[0x5c - 0x4c];
    void *f5c;
} Sched5274;

typedef struct SchedRoot {
    Sched5274 *cur;
} SchedRoot;

typedef struct Sys03804f68 {
    char pad[8];
    SchedRoot *f8;
} Sys03804f68;

extern Sys03804f68 G_03804f68;

extern int OS_DisableInterrupts(void);
extern void OSi_InsertLinkToQueue(void *a, Sched5274 *b);
extern void OSi_RescheduleThread(void);
extern void OS_RestoreInterrupts(int state);

void OS_SleepThread(void *arg) {
    int state = OS_DisableInterrupts();
    Sched5274 *cur = G_03804f68.f8->cur;
    if (arg != 0) {
        cur->f5c = arg;
        OSi_InsertLinkToQueue(arg, cur);
    }
    cur->f48 = 0;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(state);
}

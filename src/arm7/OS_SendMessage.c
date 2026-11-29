// decomp: module=arm7 addr=0x022c56b0 name=OS_SendMessage
// flags: -O4,s -noThumb

// Posts one message into a ring-buffer queue under an interrupts-off critical
// section.  When the ring is full it either gives up (returning 0) or blocks
// on the scheduler helper, depending on bit 0 of `flags`.  The slot index is
// the signed modulo (head + count) % capacity, which is why r1 (the remainder
// half of the _s32_div_f result) survives the call.

typedef struct Queue {
    char pad[8];
    char sync[8];
    void **buf;
    int cap;
    int head;
    int count;
} Queue;

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void OS_SleepThread(void *q);
extern void OS_WakeupThread(void *sync);

int OS_SendMessage(Queue *q, void *msg, int flags)
{
    int state = OS_DisableInterrupts();
    int blocking = flags & 1;

    while (q->cap <= q->count) {
        if (blocking == 0) {
            OS_RestoreInterrupts(state);
            return 0;
        }
        OS_SleepThread(q);
    }

    q->buf[(q->head + q->count) % q->cap] = msg;
    q->count++;
    OS_WakeupThread(q->sync);
    OS_RestoreInterrupts(state);
    return 1;
}

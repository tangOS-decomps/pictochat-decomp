// decomp: module=arm7 addr=0x022c0d90 name=WlTask_MainLoop
// flags: -O4,s -noThumb

// ARM7 message-dispatch loop: pulls one queued OS message from the state
// block's message queue (+0x308) and forwards it, then walks a ring of
// pending command slots (+0x00, read index +0x10, saved index +0x12,
// active index +0x14) under an IRQ-masked critical section
// (OS_DisableIrqMask / OS_EnableIrqMask), invoking the handler function-pointer
// table at +0xc0 (8-byte stride) for the slot resolved by WlTask_Pop.
// Never returns - infinite dispatch loop, so there is no epilogue.
// NOTE: verify with --size 0xb8, not the nominal 0xac - the stated size
// excludes this function's own trailing 3-word literal pool.

typedef struct HandlerEntry {
    void (*fn)(void);        /* +0x00 */
    unsigned int unused;     /* +0x04 */
} HandlerEntry;

typedef struct Ctx {
    unsigned short slots[8];             /* +0x00 */
    unsigned short readIdx;              /* +0x10 */
    unsigned short savedIdx;             /* +0x12 */
    unsigned short activeIdx;            /* +0x14 */
    unsigned char pad1[0xc0 - 0x16];
    HandlerEntry handlers[1];            /* +0xc0 */
    unsigned char pad2[0x308 - 0xc8];
    void *queue;                         /* +0x308 */
} Ctx;

extern int OS_ReceiveMessage(void *queue, void *out, int flag);
extern void WlTask_QueueRequest(void *msg);
extern unsigned int OS_DisableIrqMask(unsigned int mask);
extern unsigned int OS_EnableIrqMask(unsigned int mask);
extern unsigned short WlTask_Pop(unsigned short idx);

void WlTask_MainLoop(void)
{
    void *msg;
    Ctx *ctx = *(Ctx **)0x0380fff4;

    ctx->readIdx = 0;
    ctx->activeIdx = 0;

    for (;;) {
        unsigned int state;
        unsigned short entry;

        if (OS_ReceiveMessage((*(Ctx **)0x0380fff4)->queue, &msg, 0) != 0) {
            WlTask_QueueRequest(&msg);
        }

        unsigned short idx;

        state = OS_DisableIrqMask(0x01000010);
        idx = ctx->readIdx;
        ctx->savedIdx = idx;
        entry = ctx->slots[idx];
        if (entry == 0xffff) {
            ctx->readIdx = ctx->readIdx + 1;
            OS_EnableIrqMask(state);
        } else {
            OS_EnableIrqMask(state);
            ctx->activeIdx = WlTask_Pop(ctx->savedIdx);
            ctx->handlers[ctx->activeIdx].fn();
            ctx->activeIdx = 0xffff;
        }
    }
}

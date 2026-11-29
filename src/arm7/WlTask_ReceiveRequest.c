// decomp: module=arm7 addr=0x022c0f78 name=WlTask_ReceiveRequest
// flags: -O4,s -noThumb
// Pulls one entry out of the queue hanging off the global context at +0x308
// into a stack temporary, hands it to the handler, then signals completion
// with event 3 / code 0xc.
// NOTE: verify with --size 0x3c, not funcs.json's 0x38 - the stated size
// excludes this function's own trailing pool word.
typedef struct Ctx {
    char pad[0x308];
    void *queue;
} Ctx;

extern Ctx *G_0380fff4;
extern void OS_ReceiveMessage(void *queue, void *out, int flag);
extern void WlTask_QueueRequest(void *msg);
extern void WlTask_Add(int a, int b);

void WlTask_ReceiveRequest(void) {
    void *msg;

    OS_ReceiveMessage(G_0380fff4->queue, &msg, 1);
    WlTask_QueueRequest(&msg);
    WlTask_Add(3, 0xc);
}

// decomp: module=arm7 addr=0x022c1608 name=WlTask_ReturnRequest
// flags: -O4,s -noThumb
// NOTE: verify with --size 0x88, not the nominal 0x84 - the stated size
// excludes this function's own trailing literal pool word.

// Dispatches an incoming request (a0/a1) against the ARM7 state block. If
// the sub-state flag at +0x1fc is already set, forwards straight to
// BufList_Move (passing the +0x1f4 sub-object) and raises event (2, 0x13).
// Otherwise probes readiness via OS_SendMessage on the +0x304 field: if ready,
// hands the request to BufList_Remove; if not, falls back to the same
// BufList_Move forward as the first case.

typedef struct Ctx {
    unsigned char pad[0x1fc];
    unsigned short state;   /* +0x1fc */
    unsigned char pad2[0x304 - 0x1fe];
    int field304;           /* +0x304 */
} Ctx;

extern void BufList_Move(void *a0, void *a1, void *a2);
extern void WlTask_Add(int a, int b);
extern int OS_SendMessage(int a, void *b, int c);
extern void BufList_Remove(void *a0, void *a1);

void WlTask_ReturnRequest(void *a0, void *a1)
{
    Ctx *ctx = *(Ctx **)0x0380fff4;

    if (ctx->state != 0) {
        BufList_Move(a0, (char *)ctx + 0x1f4, a1);
        WlTask_Add(2, 0x13);
    } else if (OS_SendMessage(ctx->field304, a1, 0) != 0) {
        BufList_Remove(a0, a1);
    } else {
        BufList_Move(a0, (char *)*(Ctx **)0x0380fff4 + 0x1f4, a1);
    }
}

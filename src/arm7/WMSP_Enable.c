// decomp: module=arm7 addr=0x022d5e4c name=WMSP_Enable
// flags: -noThumb
#include "include/nitro/wm/wm_sp.h"

// Installs the work area described by the init block: the context and its
// buffer are published into the global manager, wired into each other, then the
// remaining setup is handed to WMSP_InitStatus and a type-3 message is posted to
// the ARM9.

typedef struct Ctx {
    void *f0;
    char pad[4];
    void *f8;
} Ctx;

typedef struct Init {
    char pad[4];
    Ctx *f4;
    void *f8;
    void *fc;
    int f10;
} Init;

typedef struct Mgr {
    char pad[0x54c];
    Ctx *f54c;
    void *f550;
} Mgr;

extern Mgr G_023190dc;
extern unsigned short *FUN_037d14bc(void);
extern void FUN_037d1464(void);

void WMSP_Enable(Init *init) {
    unsigned short *msg;
    void *buf;
    Ctx *ctx = init->f4;
    G_023190dc.f54c = ctx;
    buf = init->f8;
    G_023190dc.f550 = buf;
    ctx->f0 = buf;
    ctx->f8 = init->fc;
    WMSP_InitStatus(init->f10);
    msg = FUN_037d14bc();
    msg[0] = 3;
    msg[1] = 0;
    FUN_037d1464();
}

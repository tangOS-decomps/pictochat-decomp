// decomp: module=arm7 addr=0x022dade0 name=WlMlme_ReAssoc
// flags: -O4,s -noThumb
//
// MLME reassociate request (command 0x60): the same checks as WlMlme_Assoc,
// but the current link is kept and no buffers are reserved.

typedef struct Req {
    char pad0[0x10];
    unsigned short macAdrs[3];      /* +0x10 */
    unsigned short listenInterval;  /* +0x16 */
    unsigned short timeout;         /* +0x18 */
} Req;

typedef struct Rep {
    char pad0[2];
    unsigned short length;          /* +0x02 */
} Rep;

typedef struct Param {
    char pad0[8];
    unsigned short bufAvail;        /* +0x34c */
    char pada[0x70 - 0xa];
    unsigned short listenInterval;  /* +0x3b4 */
    unsigned short listenCount;     /* +0x3b6 */
} Param;

typedef struct Cmd {
    unsigned short cmd;             /* +0x404 */
    char pad2[0x16];
    Req *req;                       /* +0x41c */
    Rep *rep;                       /* +0x420 */
} Cmd;

typedef struct Base {
    char pad000[0x32e];
    unsigned short mode;            /* +0x32e */
    char pad330[0x344 - 0x330];
    Param param;                    /* +0x344 */
    char pad3b8[0x404 - 0x3b8];
    Cmd cmd;                        /* +0x404 */
} Base;

extern void WlMlme_StepReAssoc(void);

int WlMlme_ReAssoc(Req *req, Rep *rep)
{
    Base *g = *(Base **)0x0380fff4;
    Param *param = &g->param;
    Cmd *cmd = &g->cmd;

    rep->length = 3;
    if (g->mode != 3 && g->mode != 2) {
        return 0xb;
    }
    if (param->bufAvail < 0x30) {
        return 1;
    }
    if (req->macAdrs[0] & 1) {
        return 5;
    }
    if (req->listenInterval < 1) {
        return 5;
    }
    if (req->listenInterval > 0xff) {
        return 5;
    }
    if (req->timeout > 2000) {
        return 5;
    }
    if (req->timeout < 10) {
        return 5;
    }

    param->listenInterval = req->listenInterval;
    param->listenCount = req->listenInterval;
    cmd->req = req;
    cmd->rep = rep;
    cmd->cmd = 0x60;
    WlMlme_StepReAssoc();
    return 0x80;
}

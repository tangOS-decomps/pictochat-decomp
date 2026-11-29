// decomp: module=arm7 addr=0x022daea0 name=WlMlme_DisAssoc
// flags: -O4,s -noThumb
//
// MLME disassociate request (command 0x71), the twin of WlMlme_DeAuth: any
// mode but 0, and outside mode 1 the target may not be a group address. It
// needs all 0x40 buffers free. Builds the disassociation frame for the target
// MAC and reason, then broadcasts it or sends it to the one station. Returns
// 0xb wrong state, 1 buffers busy, 5 bad address, 8 no frame, or 0x80.

typedef struct Req {
    char pad0[0x10];
    unsigned short macAdrs[3];      /* +0x10 */
    unsigned short reasonCode;      /* +0x16 */
} Req;

typedef struct Rep {
    char pad0[2];
    unsigned short length;          /* +0x02 */
} Rep;

typedef struct Frame {
    char pad0[4];
    unsigned short tick;            /* +0x04 */
} Frame;

typedef struct Cmd {
    unsigned short cmd;             /* +0x404 */
    char pad2[2];
    Frame *frame;                   /* +0x408 */
    char pad8[0x10];
    Req *req;                       /* +0x41c */
    Rep *rep;                       /* +0x420 */
} Cmd;

typedef struct Base {
    char pad000[0x188];
    char heap[0x32e - 0x188];       /* +0x188 */
    unsigned short mode;            /* +0x32e */
    char pad330[0x34c - 0x330];
    unsigned short bufAvail;        /* +0x34c */
    char pad34e[0x3ec - 0x34e];
    unsigned int tickCount;         /* +0x3ec */
    char pad3f0[0x404 - 0x3f0];
    Cmd cmd;                        /* +0x404 */
    char pad424[0x52e - 0x424];
    unsigned short stationMask52e;      /* +0x52e */
    char pad530[2];
    unsigned short stationMask532;   /* +0x532 */
} Base;

extern Frame *FUN_022df6c0(unsigned short *mac, unsigned short reason);
extern void FUN_022d9b04(void *heap, void *frame);
extern void FUN_022ddf10(int queue);
extern void FUN_022dee74(unsigned short *mac);
extern void FUN_022df098(Frame *frame);

int WlMlme_DisAssoc(Req *req, Rep *rep)
{
    Base *g = *(Base **)0x0380fff4;
    Cmd *cmd = &g->cmd;
    Frame *frame;
    unsigned short mode;

    rep->length = 1;
    mode = (*(Base **)0x0380fff4)->mode;
    if (mode == 0) {
        return 0xb;
    }
    if (mode != 1) {
        if (req->macAdrs[0] & 1) {
            return 5;
        }
    }
    if ((*(Base **)0x0380fff4)->bufAvail != 0x40) {
        return 1;
    }

    frame = FUN_022df6c0(req->macAdrs, req->reasonCode);
    if (frame == 0) {
        return 8;
    }
    cmd->req = req;
    cmd->rep = rep;
    cmd->frame = frame;
    cmd->cmd = 0x71;

    if (req->macAdrs[0] & 1) {
        frame->tick = (*(Base **)0x0380fff4)->tickCount;
        FUN_022d9b04((*(Base **)0x0380fff4)->heap, (char *)frame - 0x10);
        if (((*(Base **)0x0380fff4)->stationMask52e & ~(*(Base **)0x0380fff4)->stationMask532) == 0) {
            FUN_022ddf10(2);
        }
    } else {
        FUN_022dee74(req->macAdrs);
        FUN_022df098(frame);
    }
    return 0x80;
}

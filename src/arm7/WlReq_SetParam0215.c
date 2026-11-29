// decomp: module=arm7 addr=0x022d06e0 name=WlReq_SetParam0215
// flags: -O4,s -noThumb
//
// Sibling of WlReq_SetParam0212 - same command-block prologue, opcode 0x215.

typedef struct CmdBlock {
    unsigned short f00;
    unsigned short f02;
    unsigned short f04;
    unsigned short f06;
    unsigned short f08;
    unsigned short f0a;
    unsigned short op;
    unsigned short count;
    unsigned short data[2];
} CmdBlock;

extern void WlReq_Send(CmdBlock *p);

unsigned short *WlReq_SetParam0215(CmdBlock *p, unsigned short a)
{
    CmdBlock *tail;

    p->f00 = 0;
    p->f02 = 0;
    p->f04 = 0;
    p->f06 = 0;
    p->f08 = 0;
    p->f0a = 0;
    p->op = 0x215;
    p->count = 1;
    p->data[0] = a;

    tail = (CmdBlock *)((unsigned short *)p + p->count);
    tail->data[0] = p->op;
    tail->data[1] = 1;

    WlReq_Send(p);
    return tail->data;
}

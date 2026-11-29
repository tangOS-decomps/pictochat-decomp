// decomp: module=arm7 addr=0x022db14c name=WlMlme_MeasureChannel
// flags: -O4,s -noThumb
//
// MLME measure-channel request (command 0x80). Needs all 0x20 buffers free,
// a method of 0..3, a CCA threshold of 0..0x3f, a measuring time of 1..1000
// and a zero-terminated list of up to 16 channels that are all enabled. On
// success the request is parked in the pending-command slot and the first
// measuring step runs.

typedef struct Req {
    char pad0[0x12];
    unsigned short method;          /* +0x12 */
    unsigned short ccaLevel;        /* +0x14 */
    unsigned short measureTime;     /* +0x16 */
    unsigned char channelList[16];  /* +0x18 */
} Req;

typedef struct Rep {
    char pad0[2];
    unsigned short length;          /* +0x02 */
    unsigned short resultCode;      /* +0x04 */
} Rep;

typedef struct Cmd {
    unsigned short cmd;             /* +0x404 */
    char pad2[0x16];
    Req *req;                       /* +0x41c */
    Rep *rep;                       /* +0x420 */
} Cmd;

typedef struct Base {
    char pad000[0x34c];
    unsigned short bufAvail;        /* +0x34c */
    char pad34e[0x404 - 0x34e];
    Cmd cmd;                        /* +0x404 */
} Base;

extern unsigned short WlMem_ReadByte(unsigned char *src);
extern unsigned int WlParam_IsChannelEnabled(unsigned int channel);
extern void WlMlme_StepMeasureChannel(void);

int WlMlme_MeasureChannel(Req *req, Rep *rep)
{
    Base *g = *(Base **)0x0380fff4;
    Cmd *cmd = &g->cmd;
    unsigned int i;

    rep->length = 0x12;
    if ((*(Base **)0x0380fff4)->bufAvail != 0x20) {
        return 1;
    }
    if (req->method > 3) {
        return 5;
    }
    if (req->ccaLevel > 0x3f) {
        return 5;
    }
    if (req->measureTime == 0) {
        return 5;
    }
    if (req->measureTime > 1000) {
        return 5;
    }
    for (i = 0; i < 16; i++) {
        unsigned short channel = WlMem_ReadByte(&req->channelList[i]);

        if (channel == 0) {
            break;
        }
        if (!WlParam_IsChannelEnabled(channel)) {
            return 5;
        }
    }
    if (i == 0) {
        return 5;
    }

    cmd->req = req;
    cmd->rep = rep;
    cmd->cmd = 0x80;
    rep->resultCode = 0x80;
    WlMlme_StepMeasureChannel();
    return 0x80;
}

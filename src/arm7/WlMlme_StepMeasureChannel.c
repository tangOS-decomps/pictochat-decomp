// decomp: module=arm7 addr=0x022db874 name=WlMlme_StepMeasureChannel
// flags: -O4,s -noThumb
//
// Worker for a measure-channel request (task (2,5), started by
// WlMlme_MeasureChannel). 0x80 saves BB registers 0x13/0x35, applies the CCA
// mode and threshold and switches to measuring mode (4); 0x81 tunes to the
// next listed channel, forces the radio on and arms the measuring alarm;
// 0x82 samples the CCA busy bit (W_RF 0x0480819c bit 0) on each wake-up;
// 0x83 (set by the alarm) stores channel | busy percent << 8 in the reply;
// 0x84 restores the registers and mode and completes the request.

typedef struct Req {
    char pad0[0x12];
    unsigned short method;          /* +0x12 */
    unsigned short ccaLevel;        /* +0x14 */
    unsigned short measureTime;     /* +0x16 */
    unsigned char channelList[16];  /* +0x18 */
} Req;

typedef struct Rep {
    char pad0[4];
    unsigned short resultCode;      /* +0x04 */
    char pad6[2];
    unsigned short ccaBusy[16];     /* +0x08 */
} Rep;

typedef struct Job {
    unsigned short state;           /* +0x404 */
    char pad2[2];
    unsigned int samples;           /* +0x408 */
    unsigned int busy;              /* +0x40c */
    unsigned short powerForce;      /* +0x410 */
    unsigned short bb13;            /* +0x412 */
    unsigned short bb35;            /* +0x414 */
    char pad12[2];
    unsigned short channelIndex;    /* +0x418 */
    unsigned short resultCode;      /* +0x41a */
    Req *req;                       /* +0x41c */
    Rep *rep;                       /* +0x420 */
} Job;

typedef struct Param {
    char pad0[0xc];
    unsigned short mode;            /* +0x350 */
} Param;

typedef struct Base {
    char pad000[0x32e];
    unsigned short mode;            /* +0x32e */
    char pad330[0x344 - 0x330];
    Param param;                    /* +0x344 */
    char pad352[0x404 - 0x352];
    Job job;                        /* +0x404 */
} Base;

extern unsigned short WlHw_ReadBb(unsigned short reg);
extern unsigned int WlHw_WriteBb(unsigned short reg, unsigned short data);
extern int WlParam_SetCcaModeEdTh(unsigned int mode, unsigned int value);
extern unsigned short WlMem_ReadByte(unsigned char *src);
extern int WlWork_CheckConfigCrc(int arg);
extern int WlHw_SetChannel(unsigned short channel, int fromCache);
extern void WlHw_SetPowerForce(unsigned short value);
extern void WlWork_SetAlarm(unsigned int ms, void *handler);
extern void WlTask_CompleteRequest(void);
extern unsigned int FUN_037c8a00(unsigned int a, unsigned int b);
extern void FUN_037c5e70(void);
extern void FUN_037c6220(void);
extern void FUN_037c5628(int cls, int id);
extern void FUN_0230ed94(void);

void WlMlme_StepMeasureChannel(void)
{
    Base *g = *(Base **)0x0380fff4;
    Param *param = &g->param;
    Job *job = &g->job;
    unsigned int channel;
    unsigned int ratio;
    unsigned int i;

    switch (job->state) {
    case 0x80:
        job->channelIndex = 0;
        job->bb13 = WlHw_ReadBb(0x13);
        job->bb35 = WlHw_ReadBb(0x35);
        WlParam_SetCcaModeEdTh(job->req->method, job->req->ccaLevel);
        param->mode = 4;
        job->resultCode = 0;
        /* fall through */
    case 0x81:
        job->samples = 0;
        job->busy = 0;
        channel = WlMem_ReadByte(job->req->channelList + job->channelIndex);
        if (channel == 0 || job->channelIndex >= 16) {
            job->state = 0x84;
            break;
        }
        if (WlWork_CheckConfigCrc(0) != 0) {
            job->resultCode = 0xe;
            job->state = 0x84;
            break;
        }
        if (job->state == 0x80) {
            WlHw_SetChannel(channel, 0);
            FUN_037c5e70();
            job->powerForce = *(volatile unsigned short *)0x04808040;
            WlHw_SetPowerForce(0x8000);
        } else {
            WlHw_SetChannel(channel, 0);
        }
        job->state = 0x82;
        WlWork_SetAlarm(job->req->measureTime, FUN_0230ed94);
        /* fall through */
    case 0x82:
        job->samples++;
        if (*(volatile unsigned short *)0x0480819c & 1) {
            job->busy += 100;
        }
        break;
    case 0x83:
        channel = WlMem_ReadByte(job->req->channelList + job->channelIndex);
        ratio = 0;
        if (job->samples != 0 && job->busy != 0) {
            ratio = FUN_037c8a00(job->busy, job->samples) + 1;
            if (ratio > 100) {
                ratio = 100;
            }
        }
        job->rep->ccaBusy[job->channelIndex] = channel | (ratio << 8);
        job->channelIndex++;
        job->state = 0x81;
        break;
    case 0x84:
        FUN_037c6220();
        param->mode = (*(Base **)0x0380fff4)->mode;
        WlHw_WriteBb(0x13, job->bb13);
        WlHw_WriteBb(0x35, job->bb35);
        WlHw_SetPowerForce(job->powerForce);
        job->rep->resultCode = job->resultCode;
        job->state = 0;
        for (i = job->channelIndex; i < 16; i++) {
            job->rep->ccaBusy[i] = 0;
        }
        WlTask_CompleteRequest();
        break;
    }

    if (job->state != 0) {
        FUN_037c5628(2, 5);
    }
}

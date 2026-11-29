// decomp: module=arm7 addr=0x022db230 name=WlMlme_StepScan
// flags: -O4,s -noThumb
//
// Worker for a scan request (task (2,0), started by WlMlme_Scan). States:
// 0x10 set up (station mode, clear the counters, dwell time per channel:
// a quarter of the maximum for an active scan, at least 10 ms), 0x11 tune to
// the next channel in the list, 0x12/0x13 send a probe request (active scan
// only) and wait out the dwell time on the alarm, 0x15 finish and restore the
// mode. When a step ends the scan it re-posts the task to reach state 0x15.

typedef struct Req {
    char pad0[0x10];
    unsigned short bssid[3];        /* +0x10 */
    unsigned short ssidLength;      /* +0x16 */
    unsigned char ssid[0x20];       /* +0x18 */
    unsigned short scanType;        /* +0x38, 0 = active */
    unsigned char channelList[16];  /* +0x3a */
    unsigned short maxChannelTime;  /* +0x4a */
} Req;

typedef struct Rep {
    char pad0[4];
    unsigned short resultCode;      /* +0x04 */
    unsigned short bssDescCount;    /* +0x06 */
    unsigned short pad8;            /* +0x08 */
} Rep;

typedef struct Job {
    unsigned short state;           /* +0x404 */
    char pad2[4];
    unsigned short channelIndex;    /* +0x40a */
    unsigned short f408;            /* +0x40c */
    unsigned short f40a;            /* +0x40e */
    unsigned short dwellTime;       /* +0x410 */
    char pade[0x18 - 0xe];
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

extern void func_037c62c0(int n);
extern void FUN_037c6220(void);
extern void FUN_037c5e70(void);
extern void FUN_037c5628(int cls, int id);
extern unsigned short WlMem_ReadByte(unsigned char *src);
extern int WlWork_CheckConfigCrc(int arg);
extern int WlHw_SetChannel(unsigned short channel, int fromCache);
extern void *FUN_022dfb6c(unsigned short *bssid);
extern void FUN_022df098(void *frame);
extern void WlWork_SetAlarm(unsigned int ms, void *handler);
extern void WlTask_CompleteRequest(void);
extern void FUN_0230e6d0(void);

void WlMlme_StepScan(void)
{
    Base *g = *(Base **)0x0380fff4;
    Job *job = &g->job;
    Param *param = &g->param;
    int repost = 0;
    unsigned short channel;
    void *frame;

    switch (job->state) {
    case 0x10:
        func_037c62c0(0x20);
        param->mode = 2;
        job->rep->pad8 = 0;
        job->rep->bssDescCount = 0;
        job->channelIndex = 0;
        job->f408 = 0;
        if (job->req->scanType == 0) {
            job->dwellTime = (job->req->maxChannelTime + 3) / 4;
            if (job->dwellTime < 10) {
                job->dwellTime = 10;
            }
        } else {
            job->dwellTime = job->req->maxChannelTime;
        }
        job->rep->resultCode = 0;
        /* fall through */
    case 0x11:
        channel = WlMem_ReadByte(job->req->channelList + job->channelIndex);
        if (channel == 0) {
            job->state = 0x15;
            repost = 1;
            break;
        }
        job->channelIndex++;
        job->f40a = 0;
        if (WlWork_CheckConfigCrc(0) != 0) {
            job->rep->resultCode = 0xe;
            job->state = 0x15;
            repost = 1;
            break;
        }
        if (job->state == 0x10) {
            WlHw_SetChannel(channel, 0);
            FUN_037c5e70();
        } else {
            WlHw_SetChannel(channel, 0);
        }
        job->state = 0x12;
        /* fall through */
    case 0x12:
    case 0x13:
        job->state = 0x13;
        if (job->req->scanType == 0) {
            frame = FUN_022dfb6c(job->req->bssid);
            if (frame == 0) {
                job->rep->resultCode = 8;
                job->state = 0x15;
                repost = 1;
                break;
            }
            FUN_022df098(frame);
        }
        WlWork_SetAlarm(job->dwellTime, FUN_0230e6d0);
        break;
    case 0x15:
        job->state = 0;
        FUN_037c6220();
        param->mode = (*(Base **)0x0380fff4)->mode;
        WlTask_CompleteRequest();
        break;
    }

    if (repost) {
        FUN_037c5628(2, 0);
    }
}

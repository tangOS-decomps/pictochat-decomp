// decomp: module=arm7 addr=0x022db420 name=WlMlme_ScanAlarm
// flags: -O4,s -noThumb
//
// Alarm handler of WlMlme_StepScan: adds the dwell time to the time spent on
// this channel; once that reaches the request's maximum the scan moves to the
// next channel (0x11) or, after 16 channels, finishes (0x15). Either way the
// scan task (2,0) runs again.

typedef struct Req {
    char pad0[0x4a];
    unsigned short maxChannelTime;  /* +0x4a */
} Req;

typedef struct Job {
    unsigned short state;           /* +0x404 */
    char pad2[4];
    unsigned short channelIndex;    /* +0x40a */
    unsigned short f408;            /* +0x40c */
    unsigned short elapsed;         /* +0x40e */
    unsigned short dwellTime;       /* +0x410 */
    char pade[0x18 - 0xe];
    Req *req;                       /* +0x41c */
} Job;

typedef struct Base {
    char pad000[0x404];
    Job job;                        /* +0x404 */
} Base;

extern void FUN_037f88d8(int cls, int id);

void WlMlme_ScanAlarm(void)
{
    Job *job = &(*(Base **)0x0380fff4)->job;

    job->elapsed += job->dwellTime;
    if (job->elapsed >= job->req->maxChannelTime) {
        if (job->channelIndex < 16) {
            job->state = 0x11;
        } else {
            job->state = 0x15;
        }
    }
    FUN_037f88d8(2, 0);
}

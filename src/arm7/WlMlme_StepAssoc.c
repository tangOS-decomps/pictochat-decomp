// decomp: module=arm7 addr=0x022db684 name=WlMlme_StepAssoc
// flags: -O4,s -noThumb
//
// Worker for an associate request (task (2,3), started by WlMlme_Assoc).
// State 0x50 sends the association request frame and waits for the answer
// on the alarm (0x51); state 0x53 finishes and completes the request.

typedef struct Req {
    char pad0[0x10];
    unsigned short macAdrs[3];      /* +0x10 */
    unsigned short listenInterval;  /* +0x16 */
    unsigned short timeout;         /* +0x18 */
} Req;

typedef struct Rep {
    char pad0[4];
    unsigned short resultCode;      /* +0x04 */
} Rep;

typedef struct Job {
    unsigned short state;           /* +0x404 */
    char pad2[0x18 - 0x2];
    Req *req;                       /* +0x41c */
    Rep *rep;                       /* +0x420 */
} Job;

typedef struct Base {
    char pad000[0x404];
    Job job;                        /* +0x404 */
} Base;

extern void *FUN_022df73c(unsigned short *macAdrs);
extern void FUN_022df098(void *frame);
extern void FUN_037c5628(int cls, int id);
extern void WlWork_SetAlarm(unsigned int ms, void *handler);
extern void WlTask_CompleteRequest(void);
extern void FUN_022dec8c(int a);
extern void WlTx_FlushList(unsigned int queue, int unlink);
extern void FUN_0230e9f4(void);
extern void WlTx_ResetQueue(unsigned int queue);

void WlMlme_StepAssoc(void)
{
    Job *job = &(*(Base **)0x0380fff4)->job;
    void *frame;

    switch (job->state) {
    case 0x50:
        frame = FUN_022df73c(job->req->macAdrs);
        if (frame == 0) {
            job->rep->resultCode = 8;
            job->state = 0x53;
            FUN_037c5628(2, 3);
            break;
        }
        job->state = 0x51;
        FUN_022df098(frame);
        WlWork_SetAlarm(job->req->timeout, FUN_0230e9f4);
        break;
    case 0x53:
        WlTx_ResetQueue(1);
        FUN_022dec8c(1);
        WlTx_FlushList(1, 0);
        job->state = 0;
        WlTask_CompleteRequest();
        break;
    }
}

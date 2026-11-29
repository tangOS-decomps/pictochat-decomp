// decomp: module=arm7 addr=0x022db484 name=WlMlme_StepJoin
// flags: -O4,s -noThumb
//
// Worker for a join request (task (2,1), started by WlMlme_Join). State 0x20
// clears the result and status and waits for the BSS on the alarm for the
// request's timeout (state 0x21); state 0x25 copies the result and status
// into the reply and completes the request.

typedef struct Req {
    char pad0[0x10];
    unsigned short timeout;         /* +0x10 */
} Req;

typedef struct Rep {
    char pad0[4];
    unsigned short resultCode;      /* +0x04 */
    unsigned short statusCode;      /* +0x06 */
} Rep;

typedef struct Job {
    unsigned short state;           /* +0x404 */
    char pad2[2];
    unsigned short resultCode;      /* +0x408 */
    unsigned short statusCode;      /* +0x40a */
    char pad8[0x18 - 0x8];
    Req *req;                       /* +0x41c */
    Rep *rep;                       /* +0x420 */
} Job;

typedef struct Base {
    char pad000[0x404];
    Job job;                        /* +0x404 */
} Base;

extern void FUN_037c5e70(void);
extern void FUN_037c6220(void);
extern void WlWork_SetAlarm(unsigned int ms, void *handler);
extern void WlTask_CompleteRequest(void);
extern void FUN_0230e7d4(void);

void WlMlme_StepJoin(void)
{
    Job *job = &(*(Base **)0x0380fff4)->job;

    switch (job->state) {
    case 0x20:
        FUN_037c5e70();
        job->resultCode = 0;
        job->statusCode = 0;
        job->state = 0x21;
        WlWork_SetAlarm(job->req->timeout, FUN_0230e7d4);
        break;
    case 0x25:
        job->rep->resultCode = job->resultCode;
        job->rep->statusCode = job->statusCode;
        if (job->resultCode != 0) {
            FUN_037c6220();
        }
        job->state = 0;
        WlTask_CompleteRequest();
        break;
    }
}

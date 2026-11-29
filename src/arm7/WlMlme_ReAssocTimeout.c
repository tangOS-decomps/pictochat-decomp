// decomp: module=arm7 addr=0x022db838 name=WlMlme_ReAssocTimeout
// flags: -O4,s -noThumb
//
// Alarm handler of WlMlme_StepReAssoc: no answer in time, so the reply gets
// result 7, the job goes to state 0x63 and the reassoc task (2,4) runs again.

typedef struct Rep {
    char pad0[4];
    unsigned short resultCode;      /* +0x04 */
} Rep;

typedef struct Job {
    unsigned short state;           /* +0x404 */
    char pad2[0x1c - 0x2];
    Rep *rep;                       /* +0x420 */
} Job;

typedef struct Base {
    char pad000[0x404];
    Job job;                        /* +0x404 */
} Base;

extern void FUN_037f88d8(int cls, int id);

// The ROM reads the reply through the job pointer (g+4, then +0x41c) and
// writes the state through g+0x400 directly; without this the job pointer
// is folded away.
#pragma opt_propagation off

void WlMlme_ReAssocTimeout(void)
{
    Base *g = *(Base **)0x0380fff4;
    Job *job = &g->job;

    job->rep->resultCode = 7;
    g->job.state = 0x63;
    FUN_037f88d8(2, 4);
}

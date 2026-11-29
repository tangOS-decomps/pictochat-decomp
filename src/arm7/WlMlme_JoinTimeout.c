// decomp: module=arm7 addr=0x022db524 name=WlMlme_JoinTimeout
// flags: -O4,s -noThumb
//
// Alarm handler of WlMlme_StepJoin: no beacon arrived in time, so the join
// ends with result 7 (state 0x25) and the join task (2,1) runs again.

typedef struct Job {
    unsigned short state;           /* +0x404 */
    char pad2[2];
    unsigned short resultCode;      /* +0x408 */
} Job;

typedef struct Base {
    char pad000[0x404];
    Job job;                        /* +0x404 */
} Base;

extern void FUN_037f88d8(int cls, int id);

// The ROM writes the result through the job pointer (g+4+0x400) and the state
// through g+0x400 directly; without this the job pointer is folded away.
#pragma opt_propagation off

void WlMlme_JoinTimeout(void)
{
    Base *g = *(Base **)0x0380fff4;
    Job *job = &g->job;

    job->resultCode = 7;
    g->job.state = 0x25;
    FUN_037f88d8(2, 1);
}

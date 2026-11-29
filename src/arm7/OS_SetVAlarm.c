// decomp: module=arm7 addr=0x022c68d8 name=OS_SetVAlarm
// flags: -O4,s -noThumb

// Arms an alarm block: samples VCOUNT, converts it to a wrap count via
// OSi_UpdateVFrame (bumping by one when the requested scanline has already gone
// past this frame), records the period/handler/argument and hands the block to
// the scheduler at OSi_InsertVAlarm.  Runs with interrupts masked throughout, and
// traps through OS_Terminate if the block is null or still linked.

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void OS_Terminate(void);
extern int OSi_UpdateVFrame(int v);
extern void OSi_InsertVAlarm(void *alarm, int mode);

typedef struct Alarm {
    void *next;              /* 0x00 */
    void *arg;               /* 0x04 */
    char pad8[4];            /* 0x08 */
    int frame;               /* 0x0c */
    unsigned short line;     /* 0x10 */
    unsigned short period;   /* 0x12 */
    char pad14[8];           /* 0x14 */
    int f1c;                 /* 0x1c */
    char pad20[4];           /* 0x20 */
    int f24;                 /* 0x24 */
} Alarm;

void OS_SetVAlarm(Alarm *a, unsigned short line, unsigned short period,
                  void *handler, void *arg)
{
    int state = OS_DisableInterrupts();
    int vcount;
    int frame;

    if (a == 0 || a->next != 0) {
        OS_Terminate();
    }

    vcount = *(volatile unsigned short *)0x04000006;
    frame = OSi_UpdateVFrame(vcount);
    a->f1c = 0;
    a->line = line;
    if (line <= vcount) {
        frame = frame + 1;
    }
    a->frame = frame;
    a->period = period;
    a->next = handler;
    a->arg = arg;
    a->f24 = 0;
    OSi_InsertVAlarm(a, 0);
    OS_RestoreInterrupts(state);
}

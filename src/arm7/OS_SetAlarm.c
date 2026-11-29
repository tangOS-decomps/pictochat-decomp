// decomp: module=arm7 addr=0x022c651c name=OS_SetAlarm
// flags: -O4,s -noThumb
//
// Arms an alarm block: rejects a null or already-armed block, then under the
// usual interrupt-off critical section publishes the handler/user argument and
// links the block in at `tick` ticks past the current tick count.
// The 64-bit `tick` rides in r1:r2 (APCS does not even-align long long), and
// OS_GetTick hands its 64-bit result back in r0:r1.
//
// NOTE: FUN_022c6e94 is called here with no argument set up; src/arm7/
// FUN_022c4914.c declares it as taking an unsigned short.  This call site only
// reproduces with a (void) declaration.

typedef struct Alarm651c {
    void (*handler)(void *);
    void *arg;
    char pad[0x14];
    int f1c;
    int f20;
} Alarm651c;

extern void FUN_022c6e94(void);
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern long long OS_GetTick(void);
extern void OSi_InsertAlarm(Alarm651c *alarm, long long when);

void OS_SetAlarm(Alarm651c *alarm, long long tick, void (*handler)(void *),
                  void *arg) {
    int state;

    if (alarm == 0 || alarm->handler != 0) {
        FUN_022c6e94();
    }

    state = OS_DisableInterrupts();
    alarm->f1c = 0;
    alarm->f20 = 0;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, tick + OS_GetTick());
    OS_RestoreInterrupts(state);
}

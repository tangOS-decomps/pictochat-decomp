// decomp: module=arm7 addr=0x022d89f8 name=WlWork_SetPeriodicAlarm
// flags: -O4,s -noThumb

// Restarts the periodic alarm at +0x608: cancels it, then fires `handler`
// every `ms` milliseconds starting one period from now.

typedef struct Alarm {
    char pad[0x2c];
} Alarm;

typedef struct State {
    char pad[0x608];
    Alarm periodic;             /* +0x608 */
} State;

extern void FUN_037cade0(Alarm *alarm);
extern unsigned long long FUN_037caa3c(void);
extern void FUN_037cad6c(Alarm *alarm, unsigned long long start, unsigned long long period,
                         void *handler, void *arg);

// Milliseconds to timer ticks: the DS system clock divided by the /64
// prescaler is 0x82ea/64 ticks per millisecond.
#define TICKS_PER_MSEC_NUM 0x82ea

#pragma opt_propagation off

void WlWork_SetPeriodicAlarm(unsigned int ms, void *handler)
{
    unsigned int mul;
    unsigned int period;
    unsigned long long start;

    FUN_037cade0(&(*(State **)0x0380fff4)->periodic);
    mul = TICKS_PER_MSEC_NUM;
    period = ((unsigned long long)ms * mul) >> 6;
    start = FUN_037caa3c() + period;
    FUN_037cad6c(&(*(State **)0x0380fff4)->periodic, start, period, handler, 0);
}

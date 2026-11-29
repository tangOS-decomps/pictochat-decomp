// decomp: module=arm7 addr=0x022d8a7c name=WlWork_StopPeriodicAlarm
// flags: -O4,s -noThumb

// Hands the periodic alarm at +0x608 (see WlWork_SetPeriodicAlarm) to the
// routine at 0x037fe090, outside this module, to stop it.

typedef struct Alarm {
    char pad[0x2c];
} Alarm;

typedef struct State {
    char pad[0x608];
    Alarm periodic;             /* +0x608 */
} State;

extern void FUN_037fe090(Alarm *alarm);

void WlWork_StopPeriodicAlarm(void)
{
    FUN_037fe090(&(*(State **)0x0380fff4)->periodic);
}

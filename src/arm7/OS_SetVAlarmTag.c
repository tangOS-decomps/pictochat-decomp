// decomp: module=arm7 addr=0x022c6a54 name=OS_SetVAlarmTag
// flags: -O4,s -noThumb

typedef struct OSVAlarm {
    void (*handler)(void *);
    void *arg;
    unsigned int tag;
} OSVAlarm;

extern void OS_Terminate(void);

void OS_SetVAlarmTag(OSVAlarm *alarm, unsigned int tag)
{
    if (tag == 0)
        OS_Terminate();
    if (alarm != 0)
        alarm->tag = tag;
}

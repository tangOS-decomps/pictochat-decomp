// decomp: module=arm7 addr=0x022c68c4 name=OS_CreateVAlarm
// flags: -O4,s -noThumb

typedef struct OSVAlarm {
    void (*handler)(void *);           /* +0x00 */
    void *arg;                         /* +0x04 */
    unsigned int tag;                  /* +0x08 */
    unsigned char unk0c[0x20 - 0x0c];
    int finish;                        /* +0x20 */
} OSVAlarm;

void OS_CreateVAlarm(OSVAlarm *alarm)
{
    alarm->handler = 0;
    alarm->tag = 0;
    alarm->finish = 0;
}

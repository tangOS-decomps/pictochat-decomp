// decomp: module=arm7 addr=0x022c7bcc name=SNDi_AlarmCallback
// flags: -O4,s

// Interval alarm handler: posts the periodic message to the sound thread.

#pragma thumb on

extern unsigned char G_03805324[];
extern int FUN_037fd140(void *mq, void *msg, int flags);  /* OS_SendMessage (WRAM) */

void SNDi_AlarmCallback(void *arg)
{
    (void)FUN_037fd140(G_03805324, (void *)1, 0);
}

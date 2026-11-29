// decomp: module=arm7 addr=0x022c7bb0 name=SND_SendWakeupMessage
// flags: -O4,s

#pragma thumb on

extern unsigned char G_03805324[];
extern int FUN_037fd140(void *mq, void *msg, int flags);  /* OS_SendMessage (WRAM) */

void SND_SendWakeupMessage(void)
{
    (void)FUN_037fd140(G_03805324, (void *)2, 0);
}

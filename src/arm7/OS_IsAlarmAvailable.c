// decomp: module=arm7 addr=0x022c63d0 name=OS_IsAlarmAvailable
// flags: -O4,s -noThumb

extern unsigned short G_03805200;

int OS_IsAlarmAvailable(void)
{
    return G_03805200;
}

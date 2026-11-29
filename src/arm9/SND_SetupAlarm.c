// decomp: module=unk_autoload_0 addr=0x023377f4 name=SND_SetupAlarm
#pragma thumb on

extern int FUN_02337e68(int a, int b, int c, int d);
extern void PushCommand_impl(int op, int a, int b, int c, int d);

void SND_SetupAlarm(int a, int b, int c, int d, int e)
{
    int t = FUN_02337e68(a, d, e, d);
    PushCommand_impl(0x12, a, b, c, t);
}

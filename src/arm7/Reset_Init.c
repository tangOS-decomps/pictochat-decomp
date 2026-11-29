// decomp: module=arm7 addr=0x022c02f0 name=Reset_Init
// flags: -O4,s

// Stores the reset callback, forces the boot type to 1 unless it is a
// download-play boot, and registers Reset_OnNotify (WRAM 0x0380f65c).

#pragma thumb on
extern void FUN_022af9c4(void);
extern void FUN_022afa7c(int a, void *cb);
extern void FUN_0380f65c(void);
void Reset_Init(void *arg)
{
    FUN_022af9c4();
    *(void **)0x0380f6d8 = arg;
    if (*(unsigned short *)0x02fffc40 != 2)
        *(unsigned short *)0x02fffc40 = 1;
    FUN_022afa7c(1, FUN_0380f65c);
}

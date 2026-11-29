// decomp: module=arm7 addr=0x022c5a14 name=OS_InitArena
// flags: -O4,s -noThumb

// One-shot init guarded by the flag word at 0x03805164: brings up channels
// 1, 7 and 8 the first time it is called and does nothing afterwards.

extern void OSi_InitArenaRange(int channel);

extern int G_03805164;

void OS_InitArena(void)
{
    if (G_03805164 == 0) {
        G_03805164 = 1;
        OSi_InitArenaRange(1);
        OSi_InitArenaRange(7);
        OSi_InitArenaRange(8);
    }
}

//cpp
// decomp: module=unk_autoload_0 addr=0x02321db4 name=FUN_02321db4

// Reprograms sub BG3CNT (0x0400100e) keeping only bits 0, 1 and 6, then clears
// and re-registers a 0x600-byte tile buffer.

#pragma thumb on
extern "C" {
extern int BgScreenBuffer_Get(void);
extern void FUN_0233746c(int, int, int);
extern void FUN_023314e8(int, int);
extern void BgScreenBuffer_Load(int);
void FUN_02321db4(void)
{
    int v;
    *(unsigned short *)0x0400100e = (*(unsigned short *)0x0400100e & 0x43) | 0x810;
    v = BgScreenBuffer_Get();
    FUN_0233746c(0x8e008e, v, 0x600);
    v = BgScreenBuffer_Get();
    FUN_023314e8(v, 0x600);
    BgScreenBuffer_Load(8);
}
}

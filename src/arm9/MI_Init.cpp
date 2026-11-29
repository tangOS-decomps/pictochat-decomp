//cpp
// decomp: module=unk_autoload_0 addr=0x023376bc name=MI_Init
// Gives all shared WRAM to the ARM7 and stops DMA channel 0.

#pragma thumb on
extern "C" {
extern void MI_SetWramBank(int mode);
extern void MI_StopDma(int dmaNo);
void MI_Init(void) { MI_SetWramBank(3); MI_StopDma(0); }
}

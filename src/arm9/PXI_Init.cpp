//cpp
// decomp: module=unk_autoload_0 addr=0x023381f8 name=PXI_Init

#pragma thumb on

extern "C" {

void PXI_InitFifo(void);

void PXI_Init(void)
{
    PXI_InitFifo();
}

}

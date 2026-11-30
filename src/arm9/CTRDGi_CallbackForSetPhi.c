// decomp: module=unk_autoload_0 addr=0x02332bf8 name=CTRDGi_CallbackForSetPhi
#include "include/ctrdg_pxi.h"
#include "include/nitro/ctrdg/ctrdg.h"

// PXI handler: the ARM7 has set the PHI clock output.
void CTRDGi_CallbackForSetPhi(PXIFifoTag tag, u32 data, BOOL err)
{
    CTRDGi_Statics.phiWait = FALSE;
}

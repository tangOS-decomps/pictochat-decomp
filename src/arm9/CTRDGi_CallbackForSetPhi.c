#include "include/ctrdg_pxi.h"
#include "include/nitro/ctrdg/ctrdg.h"

// PXI handler: the ARM7 has set the PHI clock output.
void CTRDGi_CallbackForSetPhi(PXIFifoTag tag, u32 data, BOOL err)
{
    CTRDGi_Statics.phiWait = FALSE;
}

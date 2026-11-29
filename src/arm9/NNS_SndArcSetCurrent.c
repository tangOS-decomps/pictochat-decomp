// decomp: module=unk_autoload_0 addr=0x0232f53c name=NNS_SndArcSetCurrent
#include "include/nns_sndarc.h"

NNSSndArc *NNS_SndArcSetCurrent(NNSSndArc *arc)
{
    NNSSndArc *prev = sCurrent;
    sCurrent = arc;
    return prev;
}

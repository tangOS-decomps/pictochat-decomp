#include "include/nns_sndarc.h"

NNSSndArc *NNS_SndArcSetCurrent(NNSSndArc *arc)
{
    NNSSndArc *prev = sCurrent;
    sCurrent = arc;
    return prev;
}

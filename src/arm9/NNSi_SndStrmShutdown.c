// decomp: module=unk_autoload_0 addr=0x0232efcc name=NNSi_SndStrmShutdown
#include "include/nns_snd.h"

void NNSi_SndStrmShutdown(NNSSndStrm *stream)
{
    NNSi_SndFreeAlarm(stream->alarmNo);
    NNS_FndRemoveListObject(&sStrmList, stream);
    stream->activeFlag = FALSE;
}

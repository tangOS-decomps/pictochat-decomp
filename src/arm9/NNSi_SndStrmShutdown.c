#include "include/nns_snd.h"

void NNSi_SndStrmShutdown(NNSSndStrm *stream)
{
    NNSi_SndFreeAlarm(stream->alarmNo);
    NNS_FndRemoveListObject(&sStrmList, stream);
    stream->activeFlag = FALSE;
}

// decomp: module=unk_autoload_0 addr=0x023202a4 name=Boot_RetryScreenSettingsStep
#include "include/nds/types.h"

extern void Boot_ApplyScreenSettingsStep(u32 result, void *arg);

void Boot_RetryScreenSettingsStep(void *arg)
{
    Boot_ApplyScreenSettingsStep(0, arg);
}

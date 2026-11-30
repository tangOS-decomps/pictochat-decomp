#include "include/nds/types.h"
#include "include/boot.h"

void Boot_RetryScreenSettingsStep(void *arg)
{
    Boot_ApplyScreenSettingsStep(0, arg);
}

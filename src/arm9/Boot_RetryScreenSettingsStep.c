// decomp: module=unk_autoload_0 addr=0x023202a4 name=Boot_RetryScreenSettingsStep
extern void Boot_ApplyScreenSettingsStep(int result, int step);

void Boot_RetryScreenSettingsStep(void *arg)
{
    Boot_ApplyScreenSettingsStep(0, (int)arg);
}

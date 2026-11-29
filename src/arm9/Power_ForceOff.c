// decomp: module=unk_autoload_0 addr=0x02322cd0 name=Power_ForceOff
extern int Power_TryForceOff(void);

int Power_ForceOff(void)
{
    return Power_TryForceOff();
}

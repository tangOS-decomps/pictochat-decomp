// flags: -O4,p

extern int Power_TryForceOff(void);

int Power_ForceOff(void)
{
    return Power_TryForceOff();
}

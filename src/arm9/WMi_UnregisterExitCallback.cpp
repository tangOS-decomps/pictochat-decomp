//cpp
// decomp: module=unk_autoload_0 addr=0x0232c8a8 name=WMi_UnregisterExitCallback
extern "C" {
extern void PM_DeletePreSleepCallback(char *);
extern char G_023bd8a8[];
void WMi_UnregisterExitCallback(void) {
    PM_DeletePreSleepCallback(G_023bd8a8);
}
}

//cpp
// decomp: module=unk_autoload_0 addr=0x0232c0dc name=CommSendQueue_IsIdle

// True when CommRing_IsEmpty accepts G_023bd878 and the flag at G_023bd874 is clear.

#pragma thumb on
extern "C" {
extern int CommRing_IsEmpty(void *);
extern int G_023bd878[];
extern int G_023bd874[];
int CommSendQueue_IsIdle(void)
{
    if (CommRing_IsEmpty(G_023bd878) != 0 && G_023bd874[0] == 0) return 1;
    return 0;
}
}

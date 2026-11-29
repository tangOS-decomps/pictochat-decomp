//cpp
// decomp: module=unk_autoload_0 addr=0x0232efcc name=FUN_0232efcc

// Releases an object: hands its +0x48 handle to NNSi_SndFreeAlarm, unlinks it through
// NNS_FndRemoveListObject, then clears bit 0 of its flags at +0x2c.

#pragma thumb on
extern "C" {
extern void NNSi_SndFreeAlarm(int);
extern void NNS_FndRemoveListObject(int *, void *);
extern int G_023bee48[];
void FUN_0232efcc(void *p)
{
    NNSi_SndFreeAlarm(*(int *)((char *)p + 0x48));
    NNS_FndRemoveListObject(G_023bee48, p);
    *(unsigned int *)((char *)p + 0x2c) &= ~1;
}
}

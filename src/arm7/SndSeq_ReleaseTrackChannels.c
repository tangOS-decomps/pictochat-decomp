// decomp: module=arm7 addr=0x022c8d88 name=SndSeq_ReleaseTrackChannels
// flags: -O4,s

// Walks the child list hanging off +0x3c of `obj`, and for every child that is
// still active applies `value` (when non-negative), marks it dirty at +0x22 and
// kicks it.

#pragma thumb on

extern void SndSeq_UpdateTrackChannels(void *obj, int arg, int flag);
extern int SND_IsExChannelActive(void *node);
extern void SND_SetExChannelRelease(void *node, unsigned char value);
extern void SND_ReleaseExChannel(void *node);

void SndSeq_ReleaseTrackChannels(void *obj, int arg, int value)
{
    char *node;

    SndSeq_UpdateTrackChannels(obj, arg, 0);
    for (node = *(char **)((char *)obj + 0x3c); node != 0;
         node = *(char **)(node + 0x50)) {
        if (SND_IsExChannelActive(node) != 0) {
            if (value >= 0) {
                SND_SetExChannelRelease(node, (unsigned char)value);
            }
            *(unsigned char *)(node + 0x22) = 1;
            SND_ReleaseExChannel(node);
        }
    }
}

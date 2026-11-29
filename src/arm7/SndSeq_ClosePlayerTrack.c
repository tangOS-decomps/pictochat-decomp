// decomp: module=arm7 addr=0x022c8e0c name=SndSeq_ClosePlayerTrack
// flags: -O4,s

// Tears down slot `i` of `p`: looks the slot up through SndSeq_GetPlayerTrack, and when
// it exists flushes it (SndSeq_ReleaseTrackChannels with value -1 = "leave alone"), releases
// its child list, clears the enable bit of the matching 0x40-byte record in
// G_03805fbc, and finally writes the 0xff free sentinel back into the index
// byte at +8+i.

#pragma thumb on

extern unsigned char G_03805fbc[];
extern void *SndSeq_GetPlayerTrack(int p, int i);
extern void SndSeq_ReleaseTrackChannels(void *obj, int arg, int value);
extern void SndSeq_FreeTrackChannels(int p);

void SndSeq_ClosePlayerTrack(int p, int i)
{
    unsigned char *tbl;
    unsigned int v;
    void *slot = SndSeq_GetPlayerTrack(p, i);

    if (slot == 0) {
        return;
    }
    SndSeq_ReleaseTrackChannels(slot, p, -1);
    SndSeq_FreeTrackChannels((int)slot);

    tbl = (unsigned char *)(p + 8);
    v = tbl[i];
    G_03805fbc[v * 0x40] &= ~1;
    tbl[i] = 0xff;
}

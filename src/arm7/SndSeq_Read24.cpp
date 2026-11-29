//cpp
extern "C" {
// decomp: module=arm7 addr=0x022c8c14 name=SndSeq_Read24
// Packs three SndSeq_FetchByte(p) results into a 24-bit little-endian-ish value
// (call1 | call2<<8 | call3<<16) - likely reading three color channels
// (R,G,B) from a shared cursor/stream that SndSeq_FetchByte advances.
extern int SndSeq_FetchByte(void *p);

int SndSeq_Read24(void *p)
{
    int acc = SndSeq_FetchByte(p);
    acc |= SndSeq_FetchByte(p) << 8;
    acc |= SndSeq_FetchByte(p) << 16;
    return acc;
}

}

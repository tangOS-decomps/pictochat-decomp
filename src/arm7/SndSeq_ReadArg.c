// decomp: module=arm7 addr=0x022c8c38 name=SndSeq_ReadArg
// flags: -O4,s
//
// Pulls one operand out of a byte stream according to a five-way tag:
//   0 - a single byte
//   1 - a little-endian halfword
//   2 - a 7-bit-per-byte varint, high bit continues
//   4 - a byte used as a key into the table argument, yielding a signed word
//   3 - a signed halfword range [a,b], resolved to a random value inside it
// An unrecognised tag falls straight through to the shared epilogue, returning
// the still-uninitialised accumulator - that is the ROM's behaviour, not a
// transcription artefact. The case bodies sit in the order 0,1,2,4,3, which is
// the order the jump table's block offsets require.
//
// Stated size 0xae stops inside the case-3 block; the function really runs to
// 0x022c8cf0, i.e. 0xb8 bytes including the two-halfword-aligned jump table.
#include "include/nitro/snd/snd.h"

#pragma thumb on

typedef struct Stream Stream;

extern unsigned char SndSeq_FetchByte(Stream *s);
extern short *SndSeq_GetVariablePtr(void *tbl, int key);

int SndSeq_ReadArg(Stream *s, void *tbl, int tag)
{
    int v;
    int lo;
    int c;
    int a;
    int r;
    unsigned short b;
    short *p;

    switch (tag) {
    case 0:
        v = SndSeq_FetchByte(s);
        break;

    case 1:
        lo = SndSeq_FetchByte(s);
        v = (unsigned short)((SndSeq_FetchByte(s) << 8) | lo);
        break;

    case 2:
        v = 0;
        do {
            c = SndSeq_FetchByte(s);
            v = (v << 7) | (c & 0x7f);
        } while (c & 0x80);
        break;

    case 4:
        p = SndSeq_GetVariablePtr(tbl, SndSeq_FetchByte(s));
        if (p != 0)
            v = *p;
        break;

    case 3:
        lo = SndSeq_FetchByte(s);
        a = (short)(unsigned short)((SndSeq_FetchByte(s) << 8) | lo);
        lo = SndSeq_FetchByte(s);
        b = (unsigned short)((SndSeq_FetchByte(s) << 8) | lo);
        r = SND_CalcRandom();
        r = (((short)b - a + 1) * r) >> 16;
        v = r + a;
        break;
    }

    return v;
}

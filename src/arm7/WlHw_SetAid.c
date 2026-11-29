// decomp: module=arm7 addr=0x022d803c name=WlHw_SetAid
// flags: -O4,s -noThumb

// Records the association ID at +0x3ae and loads it into W_AID_FULL
// (0x0480802a); W_AID_LOW (0x04808028) follows only while bit 7 of the
// mode flags at +0x33a is set. WlHw_RestoreAid reloads W_AID_LOW later.

typedef struct WlAidFlags {
    unsigned short b0_6 : 7;
    unsigned short aidLow : 1;      /* bit 7 */
    unsigned short b8_15 : 8;
} WlAidFlags;

typedef struct WlAidWork {
    unsigned char pad000[0x33a];
    WlAidFlags flags;               /* +0x33a */
    unsigned char pad33c[0x3ae - 0x33c];
    unsigned short aid;             /* +0x3ae */
} WlAidWork;

void WlHw_SetAid(unsigned short aid)
{
    (*(WlAidWork **)0x0380fff4)->aid = aid;
    *(volatile unsigned short *)0x0480802a = aid;
    if ((*(WlAidWork **)0x0380fff4)->flags.aidLow) {
        *(volatile unsigned short *)0x04808028 = aid;
    }
}

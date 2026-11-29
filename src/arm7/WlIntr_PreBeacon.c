// decomp: module=arm7 addr=0x022c1c58 name=WlIntr_PreBeacon
// flags: -O4,s -noThumb
typedef struct WlMacStatus {
    unsigned char pad0[0x8];
    unsigned short state;        /* +0x08 */
    unsigned char pad1[0x10 - 0xa];
    unsigned short f10;          /* +0x10 */
    unsigned char pad2[0x70 - 0x12];
    unsigned short f70;          /* +0x70 */
    unsigned short f72;          /* +0x72 */
    unsigned char pad3[0x7e - 0x74];
    unsigned short f7e;          /* +0x7e */
    unsigned short f80;          /* +0x80 */
} WlMacStatus;

extern void WlTask_Add(int prio, int id);

void WlIntr_PreBeacon(void)
{
    WlMacStatus *st = (WlMacStatus *)(*(unsigned char **)0x0380fff4 + 0x344);

    *(volatile unsigned short *)0x04808010 = 0x8000;
    if (st->state == 0x40 && st->f7e != 0 && st->f72 == st->f70) {
        st->f80++;
        if (st->f80 > st->f7e) {
            st->f80 = 0;
            WlTask_Add(1, 0xd);
        }
    }
    st->f10 = 1;
}

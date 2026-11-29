// decomp: module=arm7 addr=0x022da0bc name=WlWork_GetStationTxRate
// flags: -O4,s -noThumb

// Picks the transmit rate for peer table entry idx: 0x14 (2 Mbps) when its rate set has bit 1, else 0xa (1 Mbps).

typedef struct WlStation {
    unsigned short state;           /* +0x00 */
    unsigned short aid;             /* +0x02 */
    unsigned char macAdrs[6];       /* +0x04 */
    unsigned short f0a;             /* +0x0a */
    unsigned short f0c;             /* +0x0c */
    unsigned short f0e;             /* +0x0e */
    unsigned short rateSet;         /* +0x10 */
    unsigned short f12;             /* +0x12 */
    unsigned short f14;             /* +0x14 */
    unsigned short f16;             /* +0x16 */
    unsigned short timeout;         /* +0x18 */
    unsigned short timeoutReload;   /* +0x1a */
} WlStation;

typedef struct WlStationWork {
    unsigned char pad[0x31c];
    WlStation *stations;            /* +0x31c */
} WlStationWork;

int WlWork_GetStationTxRate(int idx)
{
    return ((*(WlStationWork **)0x0380fff4)->stations[idx].rateSet & 2) ? 0x14 : 0xa;
}

// decomp: module=arm7 addr=0x022d9e48 name=WlWork_SetStationRateSet
// flags: -O4,s -noThumb

// Stores the rate set (+0x10) of peer table entry idx; bit 1 means the peer
// can do 2 Mbps (see WlWork_GetStationTxRate).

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

void WlWork_SetStationRateSet(int idx, unsigned short value)
{
    (*(WlStationWork **)0x0380fff4)->stations[idx].rateSet = value;
}

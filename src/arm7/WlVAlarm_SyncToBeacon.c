// decomp: module=arm7 addr=0x022d3c98 name=WlVAlarm_SyncToBeacon
// flags: -O4,s -noThumb
//
// Called when the shared stamp at 0x0380fff0 may have changed. On a new stamp
// it converts it to microseconds (<< 6), reads the wireless microsecond counter
// (lo/hi/lo re-read so a carry between the halves is caught), corrects it for
// the lines left in this frame, and steps the stamp forward by 0x414b us up to
// 29 times until it passes "now"; the gap (0 if none or over 0x400e) goes into
// +0xd8. Then it re-arms the alarm at 0x03807230: a wide gap waits 0xd0, a
// small one uses the per-connection delay at +0x42.

typedef struct WlSyncConn {
    unsigned char pad0[0x1c];
    unsigned int unk_1c;        /* +0x1c */
    unsigned char pad1[0x22];
    short unk_42;               /* +0x42 */
    unsigned char pad2[0x8c];
    unsigned int beaconTime;    /* +0xd0 */
    unsigned int lastStamp;     /* +0xd4 */
    unsigned int offset;        /* +0xd8 */
} WlSyncConn;

typedef struct WlManagerSync {
    unsigned char pad[0x550];
    WlSyncConn *conn;           /* +0x550 */
} WlManagerSync;

typedef struct WlAlarm {
    void *handler;
} WlAlarm;

extern WlManagerSync G_023190dc;
extern WlAlarm G_03807230;
extern void FUN_023070ac(void);
extern void FUN_0230716c(void);
extern void FUN_037cb0b8(WlAlarm *alarm, int a, int b, void (*handler)(void), int arg);

#define WL_SHARED_STAMP (*(volatile unsigned short *)0x0380fff0)
#define REG_VCOUNT   (*(volatile unsigned short *)0x04000006)
#define REG_W_US_LO  (*(volatile unsigned short *)0x048080f8)
#define REG_W_US_HI  (*(volatile unsigned short *)0x048080fa)

void WlVAlarm_SyncToBeacon(void)
{
    WlSyncConn *conn = G_023190dc.conn;
    unsigned int stamp = WL_SHARED_STAMP;

    conn->beaconTime = stamp;
    if (conn->lastStamp != stamp) {
        WlSyncConn *c;
        int i;
        unsigned short hi;
        unsigned short lo;
        unsigned int now;
        unsigned short lo2;

        conn->lastStamp = stamp;
        c = G_023190dc.conn;
        c->beaconTime <<= 6;

        lo = REG_W_US_LO;
        hi = REG_W_US_HI;
        lo2 = REG_W_US_LO;
        if (lo > lo2) {
            hi = REG_W_US_HI;
        }
        now = ((((unsigned int)(lo2 | (hi << 16)) & 0x3fffc0) << 1) + (0x107 - REG_VCOUNT) * 127) >> 1 & 0x3fffc0;

        if (c->beaconTime > now) {
            c->offset = 0;
        } else {
            for (i = 1; i < 30; i++) {
                c->beaconTime += 0x414b;
                if (c->beaconTime > now) {
                    c->offset = c->beaconTime - now;
                    if (c->offset > 0x400e) {
                        c->offset = 0;
                    }
                    goto done;
                }
            }
            c->offset = 0;
        }
    }
done:
    if (conn->offset > 0x7f) {
        FUN_037cb0b8(&G_03807230, 0xd0, 0x107, FUN_023070ac, 2);
    } else {
        conn->unk_1c = 1;
        FUN_037cb0b8(&G_03807230, conn->unk_42, 0x107, FUN_0230716c, 4);
    }
}

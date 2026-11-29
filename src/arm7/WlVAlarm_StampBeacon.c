// decomp: module=arm7 addr=0x022d3fd4 name=WlVAlarm_StampBeacon
// flags: -O4,s -noThumb
//
// Parent-side V-alarm handler. Once a second (60 calls, counted at +0xdc) it
// writes REG_VCOUNT back to itself while the line is inside 0xcb-0xd1. Every
// call it publishes the wireless microsecond counter, corrected for the lines
// already drawn, into the shared stamp at 0x0380fff0 (in 64 us units) for
// WlVAlarm_SyncToBeacon, then re-arms the alarm at 0x03807230 on line +0x40.

typedef struct WlStampConn {
    unsigned char pad0[0x40];
    short alarmLine;            /* +0x40 */
    unsigned char pad42[0xdc - 0x42];
    unsigned short frameCount;  /* +0xdc */
} WlStampConn;

typedef struct WlManagerStamp {
    unsigned char pad[0x550];
    WlStampConn *conn;          /* +0x550 */
} WlManagerStamp;

typedef struct WlAlarm {
    void *handler;
} WlAlarm;

extern WlManagerStamp G_023190dc;
extern WlAlarm G_03807230;
extern void FUN_0230733c(void);
extern void FUN_037cb0b8(WlAlarm *alarm, int a, int b, void (*handler)(void), int arg);

#define WL_SHARED_STAMP (*(volatile unsigned short *)0x0380fff0)
#define REG_VCOUNT   (*(volatile unsigned short *)0x04000006)
#define REG_W_US_LO  (*(volatile unsigned short *)0x048080f8)
#define REG_W_US_HI  (*(volatile unsigned short *)0x048080fa)

void WlVAlarm_StampBeacon(void)
{
    WlStampConn *conn = G_023190dc.conn;
    int vcount;
    unsigned short lo;
    unsigned short hi;
    unsigned short lo2;

    if (conn->frameCount >= 60) {
        vcount = REG_VCOUNT;
        if (vcount >= 0xcb && vcount < 0xd2) {
            REG_VCOUNT = vcount;
            conn->frameCount = 0;
        }
    } else {
        conn->frameCount++;
    }

    vcount = REG_VCOUNT;
    lo = REG_W_US_LO;
    hi = REG_W_US_HI;
    lo2 = REG_W_US_LO;
    if (lo > lo2) {
        hi = REG_W_US_HI;
    }
    WL_SHARED_STAMP = ((((unsigned int)(lo2 | (hi << 16))) << 1) - vcount * 127) >> 7;

    FUN_037cb0b8(&G_03807230, conn->alarmLine, 0x107, FUN_0230733c, 5);
}

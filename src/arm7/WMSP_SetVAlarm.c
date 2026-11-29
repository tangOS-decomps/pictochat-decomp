// decomp: module=arm7 addr=0x022d3be8 name=WMSP_SetVAlarm
// flags: -O4,s -noThumb
//
// Re-arms the wireless alarm at 0x03807230 for the current mode (+0xe6):
// mode 1 and mode 2 (set by WMSP_MeasureChannel) each cancel a pending alarm
// and start it again with their own handler. The handlers live outside arm7.

typedef struct WlTimerConn {
    unsigned char pad0[0x1c];
    unsigned int unk_1c;        /* +0x1c */
    unsigned char pad1[0xb8];
    unsigned int unk_d8;        /* +0xd8 */
    unsigned char pad2[0x0a];
    unsigned short mode;        /* +0xe6 */
} WlTimerConn;

typedef struct WlManagerTimer {
    unsigned char pad[0x550];
    WlTimerConn *conn;          /* +0x550 */
} WlManagerTimer;

typedef struct WlAlarm {
    void *handler;              /* +0x00, non-NULL while armed */
} WlAlarm;

extern WlManagerTimer G_023190dc;
extern WlAlarm G_03807230;
extern void FUN_02307284(void);
extern void FUN_02306f48(void);

extern void FUN_037cb258(WlAlarm *alarm);
extern void FUN_037cb0b8(WlAlarm *alarm, int a, int b, void (*handler)(void), int arg);

void WMSP_SetVAlarm(void)
{
    WlTimerConn *conn = G_023190dc.conn;
    WlAlarm *alarm = &G_03807230;

    if (conn->mode == 1) {
        if (alarm->handler != 0) {
            FUN_037cb258(alarm);
        }
        FUN_037cb0b8(&G_03807230, 0xcb, 0x107, FUN_02307284, 3);
    } else if (conn->mode == 2) {
        conn->unk_1c = 0;
        if (alarm->handler != 0) {
            FUN_037cb258(alarm);
        }
        FUN_037cb0b8(&G_03807230, 0xc8, 0x107, FUN_02306f48, 1);
        conn->unk_d8 = 0;
    }
}

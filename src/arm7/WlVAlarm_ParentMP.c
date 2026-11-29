// decomp: module=arm7 addr=0x022d408c name=WlVAlarm_ParentMP
// flags: -O4,s -noThumb
//
// Parent-mode V-alarm handler armed by WMSP_SetVAlarm: while the flag at +0xc
// is 1 it re-arms the alarm at 0x03807230 for line 0xcb and queues the next
// MP exchange through WMSP_PostVAlarmMP.

typedef struct WlParentConn {
    unsigned char pad0[0xc];
    int mpActive;               /* +0xc */
} WlParentConn;

typedef struct WlManagerParent {
    unsigned char pad[0x550];
    WlParentConn *conn;         /* +0x550 */
} WlManagerParent;

typedef struct WlAlarm {
    void *handler;
} WlAlarm;

extern WlManagerParent G_023190dc;
extern WlAlarm G_03807230;
extern void FUN_02307284(void);
extern void FUN_037cb0b8(WlAlarm *alarm, int a, int b, void (*handler)(void), int arg);
extern void WMSP_PostVAlarmMP(void);

void WlVAlarm_ParentMP(void)
{
    if (G_023190dc.conn->mpActive == 1) {
        FUN_037cb0b8(&G_03807230, 0xcb, 0x107, FUN_02307284, 3);
        WMSP_PostVAlarmMP();
    }
}

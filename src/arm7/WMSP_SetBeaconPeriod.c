// decomp: module=arm7 addr=0x022d677c name=WMSP_SetBeaconPeriod
// flags: -O4,s -noThumb
#include "include/wl_request_arm7.h"

typedef struct WMSetBeaconPeriodMsg {
    unsigned short apiid;
    unsigned short pad;
    unsigned int beaconPeriod;      /* +0x4 */
} WMSetBeaconPeriodMsg;

extern unsigned short *FUN_037d14bc(void);
extern void FUN_037d1464(unsigned short *reply);
extern WlConfirm *WlReq_SetBeaconPeriod(WlRequest *req, unsigned short period);

void WMSP_SetBeaconPeriod(WMSetBeaconPeriodMsg *msg)
{
    unsigned short buf[0x100];
    unsigned short *reply;
    unsigned short result;

    result = WlReq_SetBeaconPeriod((WlRequest *)buf, (unsigned short)msg->beaconPeriod)->resultCode;
    if (result != 0) {
        reply = FUN_037d14bc();
        reply[0] = 0x24;
        reply[1] = 1;
        reply[2] = 0x242;
        reply[3] = result;
        FUN_037d1464(reply);
        return;
    }

    reply = FUN_037d14bc();
    reply[0] = 0x24;
    reply[1] = 0;
    FUN_037d1464(reply);
}

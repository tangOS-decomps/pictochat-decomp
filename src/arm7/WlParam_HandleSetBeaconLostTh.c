// decomp: module=arm7 addr=0x022dc380 name=WlParam_HandleSetBeaconLostTh
// flags: -O4,s -noThumb

// Parameter request handler: stamps 1 into the reply's length halfword and
// hands the request's value to WlParam_SetBeaconLostTh. The ROM reaches it through
// 0x0230a464, the copy of that routine 0x332b0 bytes higher.

typedef struct Req {
    char pad0[0x10];
    unsigned short value;           /* +0x10 */
} Req;

extern int FUN_0230a464(unsigned int value); /* WlParam_SetBeaconLostTh */

int WlParam_HandleSetBeaconLostTh(Req *req, unsigned short *status)
{
    status[1] = 1;
    return FUN_0230a464(req->value);
}

// decomp: module=arm7 addr=0x022dc3b4 name=WlParam_HandleSetSsidMask
// flags: -O4,s -noThumb

// Parameter request handler: stamps 1 into the reply's length halfword and
// hands the request's value to WlParam_SetSsidMask. The ROM reaches it through
// 0x0230a54c, the copy of that routine 0x332b0 bytes higher.

typedef struct Req {
    char pad0[0x10];
    unsigned char data[1];          /* +0x10 */
} Req;

extern int FUN_0230a54c(void *data); /* WlParam_SetSsidMask */

int WlParam_HandleSetSsidMask(Req *req, unsigned short *status)
{
    status[1] = 1;
    return FUN_0230a54c(req->data);
}

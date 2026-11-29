// decomp: module=arm7 addr=0x022dc310 name=WlParam_HandleSetWepKey
// flags: -O4,s -noThumb

// Parameter request handler: stamps 1 into the reply's length halfword and
// hands the request's value to WlParam_SetWepKey. The ROM reaches it through
// 0x0230a394, the copy of that routine 0x332b0 bytes higher.

typedef struct Req {
    char pad0[0x10];
    unsigned char data[1];          /* +0x10 */
} Req;

extern int FUN_0230a394(void *data); /* WlParam_SetWepKey */

int WlParam_HandleSetWepKey(Req *req, unsigned short *status)
{
    status[1] = 1;
    return FUN_0230a394(req->data);
}

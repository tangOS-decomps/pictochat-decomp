// decomp: module=arm7 addr=0x022dc398 name=WlParam_HandleSetActiveZone
// flags: -O4,s -noThumb

// Parameter request handler: stamps 1 into the reply's length halfword and
// hands the request's value to WlParam_SetActiveZone. The ROM reaches it through
// 0x0230a49c, the copy of that routine 0x332b0 bytes higher.

typedef struct Req {
    char pad0[0x10];
    unsigned short value;           /* +0x10 */
} Req;

extern int FUN_0230a49c(unsigned int value, int b); /* WlParam_SetActiveZone */

int WlParam_HandleSetActiveZone(Req *req, unsigned short *status)
{
    status[1] = 1;
    return FUN_0230a49c(req->value, 0);
}

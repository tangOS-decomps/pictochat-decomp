// decomp: module=arm7 addr=0x022d7f4c name=WlParam_SetGameInfo
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Copies up to 0x80 bytes of game info (plus the length byte) into the beacon
// game info buffer at +0x3e0 and records the length. Longer data is rejected
// with code 4. Used when a parent starts; WlParam_UpdateGameInfo changes it
// while running.

typedef struct WlGameInfoParam {
    unsigned char pad[0x9c];
    unsigned char *buf;         /* +0x3e0 */
    unsigned short length;      /* +0x3e4 */
} WlGameInfoParam;

int WlParam_SetGameInfo(unsigned short length, const void *data)
{
    WlGameInfoParam *p = (WlGameInfoParam *)(*(unsigned char **)0x0380fff4 + 0x344);

    if (length > 0x80) {
        return 4;
    }
    FUN_037cb78c(data, p->buf, length + 1);
    p->length = length;
    return 0;
}

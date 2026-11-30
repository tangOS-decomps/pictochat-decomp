// decomp: module=arm7 addr=0x022ce2c4 name=FUN_022ce2c4
// flags: -noThumb
#include "include/wm_sp_arm7.h"

// TRUE when addr is this console's own MAC address.
int FUN_022ce2c4(u8 *addr)
{
    WMStatus *status = wmspW.status;

    return addr[0] == status->MacAddress[0] && addr[1] == status->MacAddress[1] &&
           addr[2] == status->MacAddress[2] && addr[3] == status->MacAddress[3] &&
           addr[4] == status->MacAddress[4] && addr[5] == status->MacAddress[5];
}

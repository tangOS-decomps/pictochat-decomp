// decomp: module=unk_autoload_0 addr=0x0232a028 name=Comm_AcceptHost
#include "include/comm_state.h"

#pragma thumb on

typedef struct {
    u8 unk_0[4];
    u8 room;
    u8 unk_5;
    u16 version;
} CommGameInfo;

#define COMM_GAME_INFO_VERSION 4

u8 FUN_02329dac(void);

BOOL Comm_AcceptHost(void *bss, const CommGameInfo *info)
{
    if (((u32 *)G_023bd60c.scanBuf)[0x44 / 4] == 0 && info->room == FUN_02329dac()
        && info->version == COMM_GAME_INFO_VERSION) {
        if (G_023bd60c.hostFilter != NULL) {
            return G_023bd60c.hostFilter(bss);
        }
        return TRUE;
    }
    return FALSE;
}

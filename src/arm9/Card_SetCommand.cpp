//cpp
// decomp: module=unk_autoload_0 addr=0x0232d4fc name=Card_SetCommand
#pragma thumb on
#include "include/sys_sync.h"

#define REG_CARD_MASTER_CNT (*(vu8 *)0x040001a1)
#define REG_CARD_CMD ((vu8 *)0x040001a8)

// Loads an 8-byte game card command into the command registers, most
// significant byte first. command[1] holds the first four bytes.
extern "C" void Card_SetCommand(const u32 *command)
{
    int i;
    vu8 *cmd;

    REG_CARD_MASTER_CNT = 0x80;
    for (i = 0, cmd = REG_CARD_CMD; i < 2; i++, cmd += 4) {
        u32 word = command[1 - i];
        cmd[0] = (u8)(word >> 24);
        cmd[1] = (u8)(word >> 16);
        cmd[2] = (u8)(word >> 8);
        cmd[3] = (u8)word;
    }
}

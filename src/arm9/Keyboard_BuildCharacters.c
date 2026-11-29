// decomp: module=unk_autoload_0 addr=0x023234d0 name=Keyboard_BuildCharacters
#include "include/game_common.h"

#pragma optimize_for_size on

#define KEYBOARD_COLUMNS 25
#define KEYBOARD_ROWS 11
#define TILE_BYTES 32

extern void MIi_CpuCopy32(const void *src, void *dest, u32 size);
extern void MIi_CpuClear32(u32 value, void *dest, u32 size);

void Keyboard_BuildCharacters(u8 *dest, const u8 *tiles, const u8 *map)
{
    u16 row;
    u16 col;

    for (row = 0; row < KEYBOARD_ROWS; row++) {
        for (col = 0; col < KEYBOARD_COLUMNS; col++) {
            MIi_CpuCopy32(tiles + *map * TILE_BYTES, dest, TILE_BYTES);
            dest += TILE_BYTES;
            map++;
        }
    }
    MIi_CpuClear32(0, dest, TILE_BYTES);
}

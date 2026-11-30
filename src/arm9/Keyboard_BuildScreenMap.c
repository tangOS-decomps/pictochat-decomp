// decomp: module=unk_autoload_0 addr=0x02323464 name=Keyboard_BuildScreenMap
#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/keyboard.h"

#define KEYBOARD_COLUMNS 25
#define KEYBOARD_ROWS 11
#define SCREEN_WIDTH_TILES 32
#define KEYBOARD_BLANK_TILE 0x113

void Keyboard_BuildScreenMap(u16 *screen, int palette, int firstTile)
{
    int col;
    int row;

    MIi_CpuClear16(KEYBOARD_BLANK_TILE, screen, 0x800);
    for (row = 0; row < KEYBOARD_ROWS; row++) {
        for (col = 0; col < KEYBOARD_COLUMNS; col++)
            screen[row * SCREEN_WIDTH_TILES + col] = (palette << 12) | (firstTile + row * KEYBOARD_COLUMNS + col);
    }
    DC_StoreRange(screen, 0x800);
}

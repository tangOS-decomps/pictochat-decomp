// flags: -O4,p
#include "include/keyboard.h"
#include "include/game_common.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"
#include "include/owner_info.h"
#include "include/draw_canvas.h"
#include "include/kana.h"
#include "include/msl_string.h"

#pragma push
#pragma optimize_for_size on

const KeyRect *Keyboard_FindKeyAt(KeyboardPanel *panel, int x, int y)
{
    const KeyRect *keys = panel->layout->keys;
    int count = panel->layout->count;
    int originY = G_0238ef0c.y;
    int originX = G_0238ef0c.x;
    int i;

    for (i = 0; i < count; i++) {
        const KeyRect *key = &keys[i];

        if (originY + key->y > y)
            continue;
        if (y >= originY + (key->y + key->height))
            continue;
        if (originX + key->x > x)
            continue;
        if (x >= originX + (key->x + key->width))
            continue;
        if (!panel->unk_34 || key->type != 2)
            return key;
    }

    if (panel->unk_34) {
        u32 j;

        for (j = 0; j < 2; j++) {
            const KeyRect *key = &G_0233af1c[j];

            if (originY + key->y > y)
                continue;
            if (y >= originY + (key->y + key->height))
                continue;
            if (originX + key->x > x)
                continue;
            if (x >= originX + (key->x + key->width))
                continue;
            return key;
        }
    }
    return NULL;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Keyboard_SetCallback(KeyboardCallback callback, void *arg)
{
    G_0238ef0c.panel.callback = callback;
    G_0238ef0c.panel.callbackArg = arg;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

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
#pragma pop

#pragma push
#pragma optimize_for_size on

u16 Keyboard_GetDragChar(void)
{
    return G_0238ef0c.panel.unk_24;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Keyboard_CancelPress(void)
{
    G_0238ef0c.panel.unk_24 = 0;
    G_0238ef0c.panel.unk_0 = 0;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define TILE_BYTES 32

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
#pragma pop

#pragma push
#pragma optimize_for_size on

void Keyboard_LoadPage(s32 page)
{
    Keyboard *keyboard = &G_0238ef0c;

    keyboard->panel.page = page;
    keyboard->panel.unk_0 = 0;
    keyboard->panel.unk_4 = 0;
    keyboard->panel.action = 0;
    keyboard->panel.unk_22 = 0;
    keyboard->panel.unk_26 = 0;
    keyboard->panel.unk_24 = 0;
    RepeatTimer_Init(&G_0238ef0c.panel.repeat, 40, 5);

    /* keyChars skips the count word at the start of each table. */
    switch (page) {
    case KEYBOARD_PAGE_0:
        G_0238ef0c.panel.layout = &G_0233af2c[0];
        G_0238ef0c.panel.keyChars = (const u16 *)&G_0233fc8c + 1;
        break;
    case KEYBOARD_PAGE_1:
        G_0238ef0c.panel.layout = &G_0233af2c[1];
        G_0238ef0c.panel.keyChars = (const u16 *)&G_0233fdb4 + 1;
        G_0238ef0c.panel.unk_26 = 4;
        break;
    case KEYBOARD_PAGE_2:
        G_0238ef0c.panel.layout = &G_0233af2c[2];
        G_0238ef0c.panel.keyChars = (const u16 *)&G_0233fd44 + 1;
        break;
    case KEYBOARD_PAGE_3:
        G_0238ef0c.panel.layout = &G_0233af2c[3];
        G_0238ef0c.panel.keyChars = (const u16 *)&G_0233fef4 + 1;
        break;
    case KEYBOARD_PAGE_4:
        G_0238ef0c.panel.layout = &G_0233af2c[4];
        G_0238ef0c.panel.keyChars = (const u16 *)&G_0233fe84 + 1;
        break;
    }
    FUN_023231f4(&G_0238ef0c.panel);
    FUN_023232e8(&G_0238ef0c.panel);
    FUN_023240f4(&G_0238ef0c.panel);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Keyboard_SelectPage(int index)
{
    s32 pages[5] = { KEYBOARD_PAGE_0, KEYBOARD_PAGE_2, KEYBOARD_PAGE_1, KEYBOARD_PAGE_3, KEYBOARD_PAGE_4 };

    if (USER_INFO_FLAGS->language == LANGUAGE_JAPANESE) {
        pages[0] = KEYBOARD_PAGE_1;
        pages[1] = KEYBOARD_PAGE_0;
        pages[2] = KEYBOARD_PAGE_2;
    }
    Keyboard_LoadPage(pages[index]);
    Sound_PlaySeq(0x14);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Keyboard_NextPage(void)
{
    s32 nextPage[2][5] = {
        { KEYBOARD_PAGE_2, KEYBOARD_PAGE_0, KEYBOARD_PAGE_3, KEYBOARD_PAGE_4, KEYBOARD_PAGE_1 },
        { KEYBOARD_PAGE_2, KEYBOARD_PAGE_3, KEYBOARD_PAGE_1, KEYBOARD_PAGE_4, KEYBOARD_PAGE_0 },
    };

    if (USER_INFO_FLAGS->language == LANGUAGE_JAPANESE)
        Keyboard_LoadPage(nextPage[0][G_0238ef0c.panel.page]);
    else
        Keyboard_LoadPage(nextPage[1][G_0238ef0c.panel.page]);
    Sound_PlaySeq(0x14);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

s32 Keyboard_GetPage(void)
{
    return G_0238ef0c.panel.page;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

u16 Keyboard_GetEnteredKey(void)
{
    return G_0238ef0c.panel.unk_22;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define CHAR_BACKSPACE 8
#define CHAR_NEWLINE 10
#define CHAR_SPACE 0x20
#define CHAR_WIDE_SPACE 0x3000

u16 Keyboard_GetKeyChar(KeyboardPanel *panel, u16 key)
{
    u16 numSpecial;
    u16 ch;

    if (key == 0)
        return 0;

    numSpecial = panel->layout->unk_c;
    if (key <= numSpecial) {
        switch (key) {
        case 1:
            return CHAR_BACKSPACE;
        case 2:
            return CHAR_NEWLINE;
        case 3:
            if (panel->page == KEYBOARD_PAGE_1)
                return CHAR_WIDE_SPACE;
            return CHAR_SPACE;
        case 6:
            if (panel->page == KEYBOARD_PAGE_1)
                return 7;
            break;
        case 7:
            if (panel->page == KEYBOARD_PAGE_1)
                return 9;
            break;
        case 8:
            if (panel->page == KEYBOARD_PAGE_1)
                return 11;
            break;
        default:
            return 0;
        }
    } else {
        ch = panel->keyChars[key - numSpecial - 1];
        if (ch <= CHAR_SPACE)
            return 0;
        return ch;
    }
    return 0;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

BOOL Keyboard_IsKeyPressed(void)
{
    return G_0238ef0c.panel.unk_0 != 0;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define KEYBOARD_OBJ_DATA_SIZE 0x2280

extern u8 G_02393450[KEYBOARD_OBJ_DATA_SIZE];

u8 *Keyboard_GetObjCharData(void)
{
    DC_StoreRange(G_02393450, KEYBOARD_OBJ_DATA_SIZE);
    return G_02393450;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

u32 Keyboard_GetObjCharDataSize(void)
{
    return KEYBOARD_OBJ_DATA_SIZE;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

/* Writes the four corners of the touched key as (x, y) pairs:
   top left, top right, bottom left, bottom right. */
void Keyboard_GetTouchedKeyCorners(s16 *corners)
{
    Keyboard *keyboard = &G_0238ef0c;

    corners[0] = keyboard->x + keyboard->panel.touchedKey->x;
    corners[1] = keyboard->y + keyboard->panel.touchedKey->y;
    corners[2] = keyboard->x + (keyboard->panel.touchedKey->x + keyboard->panel.touchedKey->width);
    corners[3] = keyboard->y + keyboard->panel.touchedKey->y;
    corners[4] = keyboard->x + keyboard->panel.touchedKey->x;
    corners[5] = keyboard->y + (keyboard->panel.touchedKey->y + keyboard->panel.touchedKey->height);
    corners[6] = keyboard->x + (keyboard->panel.touchedKey->x + keyboard->panel.touchedKey->width);
    corners[7] = keyboard->y + (keyboard->panel.touchedKey->y + keyboard->panel.touchedKey->height);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

static inline BOOL Kana_Contains(const u16 *string, u16 ch)
{
    return wcschr(string, ch) != NULL ? TRUE : FALSE;
}

u16 Kana_ToggleSmall(u16 ch)
{
    u16 base;
    u16 result;

    if (ch == KANA_NONE)
        return ch;

    if (Kana_Contains(G_0233aef4.dakuten[1], ch)) {
        base = FUN_02323e60(ch);
        result = Kana_SwapInPair(G_0233aef4.small, base);
        if (result != base)
            return result;
        return ch;
    }
    if (Kana_Contains(G_0233aef4.handakuten[1], ch)) {
        base = Kana_ToggleHandakuten(ch);
        result = Kana_SwapInPair(G_0233aef4.small, base);
        if (result != base)
            return result;
        return ch;
    }
    return Kana_SwapInPair(G_0233aef4.small, ch);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

u16 Kana_ToggleHandakuten(u16 ch)
{
    u16 base;
    u16 result;

    if (ch == KANA_NONE)
        return ch;

    if (Kana_Contains(G_0233aef4.small[1], ch)) {
        base = Kana_ToggleSmall(ch);
        result = Kana_SwapInPair(G_0233aef4.handakuten, base);
        if (result != base)
            return result;
        return ch;
    }
    return Kana_SwapInPair(G_0233aef4.handakuten, ch);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define KANA_VARIANT_TABLES 4

u16 Kana_CycleVariant(u16 ch)
{
    int table;
    int index;
    int step;

    if (ch == KANA_NONE)
        return ch;

    for (table = 0; table < KANA_VARIANT_TABLES; table++) {
        const u16 *found = wcschr(G_0233af0c[table], ch);

        if (found != NULL) {
            index = found - G_0233af0c[table];
            break;
        }
    }
    if (table < KANA_VARIANT_TABLES) {
        for (step = 1; step < KANA_VARIANT_TABLES; step++) {
            const u16 *variants = G_0233af0c[(table + step) % KANA_VARIANT_TABLES];

            if (variants[index] != KANA_NONE)
                return variants[index];
        }
    } else {
        return ch;
    }
    return ch;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Keyboard_SetKeyTouched(void)
{
    G_0238ef0c.panel.keyTouched = TRUE;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

extern const KeyCharTable G_0233fe1c;

void Keyboard_ApplyModeKeyPage1(KeyboardPanel *panel)
{
    if (panel->action >= 4 && panel->action <= 5) {
        switch (panel->action) {
        case 4:
            panel->keyChars = (const u16 *)&G_0233fdb4 + 1;
            panel->unk_26 = 4;
            break;
        case 5:
            panel->keyChars = (const u16 *)&G_0233fe1c + 1;
            panel->unk_26 = 5;
            break;
        }
        FUN_023231f4(panel);
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

/* The three character sets of the first page: plain, after mode key 4, after mode key 5. */
typedef struct {
    const KeyCharTable *sets[3];
} KeyCharSets;

extern const KeyCharSets G_0233a044;

void Keyboard_ApplyModeKeyPage0(KeyboardPanel *panel)
{
    KeyCharSets charSets = G_0233a044;

    switch (panel->unk_26) {
    case 0:
        if (panel->action == 4) {
            panel->unk_26 = 4;
        } else if (panel->action == 5) {
            panel->unk_26 = 5;
        }
        break;
    case 4:
        if (panel->action == 4) {
            panel->unk_26 = 0;
        } else if (panel->action == 5) {
            panel->unk_26 = 5;
        } else {
            panel->unk_26 = 0;
        }
        break;
    case 5:
        if (panel->action == 4) {
            panel->unk_26 = 4;
        } else if (panel->action == 5) {
            panel->unk_26 = 0;
        }
        break;
    }

    switch (panel->unk_26) {
    case 0:
        panel->keyChars = charSets.sets[0]->chars;
        break;
    case 4:
        panel->keyChars = charSets.sets[1]->chars;
        break;
    case 5:
        panel->keyChars = charSets.sets[2]->chars;
        break;
    }
    FUN_023231f4(panel);
}
#pragma pop

void Keyboard_ApplyModeKeyPage2(KeyboardPanel *panel)
{
}

void Keyboard_ApplyModeKeyNone(KeyboardPanel *panel)
{
}

#pragma push
#pragma optimize_for_size on

u16 Kana_SwapInPair(KanaPair pair, u16 ch)
{
    int i;

    for (i = 0; i < 2; i++) {
        const u16 *found = wcschr(pair[i], ch);

        if (found != NULL) {
            u16 other = pair[1 - i][found - pair[i]];

            if (other != KANA_NONE)
                return other;
            return ch;
        }
    }
    return ch;
}
#pragma pop

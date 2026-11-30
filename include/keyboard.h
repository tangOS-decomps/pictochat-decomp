#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "include/game_common.h"
#include "include/repeat_timer.h"

typedef enum {
    KEYBOARD_PAGE_0,
    KEYBOARD_PAGE_1,
    KEYBOARD_PAGE_2,
    KEYBOARD_PAGE_3,
    KEYBOARD_PAGE_4,
    KEYBOARD_PAGE_COUNT
} KeyboardPage;

/* One key on the touch keyboard, in pixels relative to the keyboard origin. */
typedef struct {
    u16 x : 8;
    u16 y : 8;
    u16 width : 8;
    u16 height : 8;
    u16 unk_4;
    u16 type;
} KeyRect;

/* Called with callbackArg when a key is entered; the exact arguments are not known yet. */
typedef void (*KeyboardCallback)();

typedef struct {
    const KeyRect *keys;
    u8 unk_4[8];
    u16 unk_c;
    u16 count;
} KeyLayout;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    const KeyLayout *layout;
    KeyboardCallback callback;
    void *callbackArg;
    const u16 *keyChars;
    RepeatTimer repeat;
    u16 action;
    u16 unk_22;
    u16 unk_24;
    u16 unk_26;
    s32 page;
    const KeyRect *touchedKey;
    BOOL keyTouched;
    BOOL unk_34;
} KeyboardPanel;

/* A key character table: a count followed by the characters. */
typedef struct {
    u16 count;
    u16 chars[1];
} KeyCharTable;

typedef struct {
    u32 unk_0;
    s32 x;
    s32 y;
    KeyboardPanel panel;
} Keyboard;

extern Keyboard G_0238ef0c;
extern const KeyRect G_0233af1c[2];
extern KeyLayout G_0233af2c[KEYBOARD_PAGE_COUNT];
extern const KeyCharTable G_0233fc8c;
extern const KeyCharTable G_0233fdb4;
extern const KeyCharTable G_0233fd44;
extern const KeyCharTable G_0233fef4;
extern const KeyCharTable G_0233fe84;

#ifdef __cplusplus
extern "C" {
#endif
const KeyRect *Keyboard_FindKeyAt(KeyboardPanel *panel, int x, int y);
void Keyboard_LoadPage(s32 page);
void FUN_023231f4(KeyboardPanel *panel);
void FUN_023232e8(KeyboardPanel *panel);
void FUN_023240f4(KeyboardPanel *panel);

void Keyboard_CancelPress(void);
u16 Keyboard_GetDragChar(void);
u16 Keyboard_GetEnteredKey(void);
BOOL Keyboard_IsKeyPressed(void);
void Keyboard_GetTouchedKeyCorners(s16 *corners);
u8 *Keyboard_GetObjCharData(void);
u32 Keyboard_GetObjCharDataSize(void);
void Keyboard_SetCallback(KeyboardCallback callback, void *arg);
void Keyboard_BuildScreenMap(u16 *screen, int palette, int firstTile);

#ifdef __cplusplus
}
#endif

#endif

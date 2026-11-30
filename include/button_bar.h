#ifndef BUTTON_BAR_H
#define BUTTON_BAR_H

#include "include/text_sprite.h"
#include "include/touch_button.h"

#define BUTTON_BAR_ITEM_COUNT 2
#define BUTTON_BAR_HIDDEN_OFFSET 0x18
#define BUTTON_BAR_SLIDE_STEP 2
#define BUTTON_BAR_STRING_NONE (-1)

/* ButtonBar.flags */
#define BUTTON_BAR_SHOWN 0x1
#define BUTTON_BAR_ITEM0 0x2
#define BUTTON_BAR_ITEM1 0x4

/* Fixed per-button data in ROM. */
typedef struct ButtonBarItemDef {
    u16 frame;              /* sprite frame of the button */
    u16 stringId;           /* initial label */
    u16 buttonId;           /* TouchButton id */
    u16 keyMask;            /* pad key that also presses it */
} ButtonBarItemDef;

typedef struct ButtonBarItem {
    int stringId;           /* 0x00: label shown now */
    int pendingStringId;    /* 0x04: label to show after the slide, or BUTTON_BAR_STRING_NONE */
    int slideOffset;        /* 0x08: 0 shown .. BUTTON_BAR_HIDDEN_OFFSET hidden */
    BOOL enabled;           /* 0x0c */
    BOOL changing;          /* 0x10: sliding out to change label or state */
    TextSprite label;       /* 0x14 */
} ButtonBarItem;

/* The row of buttons along the top of the touch screen. */
typedef struct ButtonBar {
    u32 flags;              /* 0x00 */
    int slideOffset;        /* 0x04 */
    BOOL buttonsActive;     /* 0x08 */
    TouchButton button;     /* 0x0c */
    ButtonBarItem items[BUTTON_BAR_ITEM_COUNT]; /* 0x18 */
} ButtonBar;

extern ButtonBar G_0238e11c;
/* The same items as G_0238e11c.items; the loops in ROM address them through their own symbol. */
extern ButtonBarItem G_0238e134[BUTTON_BAR_ITEM_COUNT];
extern const u32 G_0233a004[BUTTON_BAR_ITEM_COUNT];            /* item flag bits */
extern const ButtonBarItemDef G_0233a00c[BUTTON_BAR_ITEM_COUNT];
extern u8 G_0233b80c[];     /* the button bar's message table */

void ButtonBar_Update(void);
void ButtonBar_Deactivate(void);

#endif

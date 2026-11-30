#ifndef DIALOG_H
#define DIALOG_H

#include "include/text_sprite.h"
#include "include/touch_button.h"

#define DIALOG_STRING_NONE (-1)

typedef enum DialogType {
    DIALOG_TYPE_TIMED,      /* closes by itself after a while */
    DIALOG_TYPE_WAIT,       /* stays until a close is requested */
    DIALOG_TYPE_YES_NO
} DialogType;

typedef enum DialogPhase {
    DIALOG_PHASE_OPENING,
    DIALOG_PHASE_SHOWN,
    DIALOG_PHASE_CLOSING
} DialogPhase;

/* The pop-up message box on the touch screen, with optional yes/no buttons. */
typedef struct Dialog {
    int y;                  /* 0x00: top edge, slides into view */
    int messageOffsetY;     /* 0x04 */
    int buttonOffsetY;      /* 0x08 */
    int x;                  /* 0x0c */
    int timer;              /* 0x10: frames in the current phase */
    int stringId;           /* 0x14: DIALOG_STRING_NONE when closed */
    DialogType type;        /* 0x18 */
    DialogPhase phase;      /* 0x1c */
    int targetXIndex;       /* 0x20: index into the target x table */
    BOOL closeRequested;    /* 0x24 */
    TouchButton button;     /* 0x28 */
    TextSprite message;     /* 0x34 */
    TextSprite yesLabel;    /* 0x74 */
    TextSprite noLabel;     /* 0xb4 */
} Dialog;

extern Dialog G_0238e028;
extern u8 G_0233b8c4[];     /* the dialog's message table */

void Dialog_Reset(void);
void Dialog_Open(int stringId, DialogType type);
void Dialog_ShowText(int stringId, DialogType type, const u16 *text);
void Dialog_RequestClose(void);
void Dialog_Update(void);
void Dialog_ShowString(int stringId, DialogType type);
BOOL Dialog_IsOpen(void);
BOOL Dialog_IsCloseRequested(void);

#endif

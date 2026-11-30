// flags: -O4,p
#include "include/dialog.h"
#include "include/name_tag_cache.h"
#include "include/text_sprite.h"
#include "include/oam_buffer.h"
#include "include/sprite_anim.h"
#include "include/button_bar.h"
#include "include/draw_canvas.h"
#include "include/repeat_timer.h"

#pragma push
#pragma optimize_for_size on

void Dialog_Reset(void)
{
    Dialog *dialog = &G_0238e028;

    dialog->y = 0x90;
    dialog->stringId = DIALOG_STRING_NONE;
    dialog->messageOffsetY = 0;
    dialog->buttonOffsetY = 0;
    dialog->x = 0;
    dialog->timer = 0;
    dialog->type = DIALOG_TYPE_TIMED;
    dialog->phase = DIALOG_PHASE_OPENING;
    dialog->targetXIndex = 0;
    dialog->closeRequested = FALSE;
    TouchButton_Reset(&dialog->button);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define STRING_DIALOG_MESSAGE 0x50
#define STRING_YES 0x2d
#define STRING_NO 0x2e
#define MESSAGE_YES_LABEL 1
#define MESSAGE_NO_LABEL 2

void Dialog_InitSprites(TextCanvas *canvas)
{
    TextSprite_CreateFromString(canvas, &G_0238e028.message, G_0233b8c4, STRING_DIALOG_MESSAGE);
    TextSprite_Create(canvas, &G_0238e028.yesLabel, G_0233b8c4, MESSAGE_YES_LABEL);
    TextSprite_Create(canvas, &G_0238e028.noLabel, G_0233b8c4, MESSAGE_NO_LABEL);
    TextSprite_SetString(&G_0238e028.yesLabel, G_0233b8c4, STRING_YES);
    TextSprite_SetString(&G_0238e028.noLabel, G_0233b8c4, STRING_NO);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define DIALOG_LABELS_VISIBLE_Y 0x4c

enum DialogFrame {
    DIALOG_FRAME_BOX,
    DIALOG_FRAME_BOX_BOTTOM,
    DIALOG_FRAME_YES,
    DIALOG_FRAME_NO,
    DIALOG_FRAME_BUTTONS
};

extern u8 G_02349a1c[];
extern SpriteAnim G_0233b59c;

void Dialog_Draw(void)
{
    int palette;

    if (G_0238e028.stringId < 0) {
        return;
    }
    if (G_0238e028.type == DIALOG_TYPE_YES_NO) {
        OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_02349a1c, &G_0233b59c, DIALOG_FRAME_BUTTONS,
                              G_0238e028.x, G_0238e028.y);
        if (G_0238e028.y <= DIALOG_LABELS_VISIBLE_Y) {
            FUN_023210c8(&G_0238e028.yesLabel, 0, G_0238e028.y, 0, 0);
        }
        if (G_0238e028.y <= DIALOG_LABELS_VISIBLE_Y) {
            FUN_023210c8(&G_0238e028.noLabel, 0, G_0238e028.y, 0, 0);
        }
        palette = TouchButton_GetPalette(&G_0238e028.button, 1);
        OamBuffer_AddSpriteAtWithPalette(Oam_GetSubBuffer(), G_02349a1c, &G_0233b59c, DIALOG_FRAME_YES,
                                         0, G_0238e028.y, palette);
        palette = TouchButton_GetPalette(&G_0238e028.button, 0);
        OamBuffer_AddSpriteAtWithPalette(Oam_GetSubBuffer(), G_02349a1c, &G_0233b59c, DIALOG_FRAME_NO,
                                         0, G_0238e028.y, palette);
    }
    FUN_023210c8(&G_0238e028.message, 0, G_0238e028.y + G_0238e028.messageOffsetY, 0, 0);
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_02349a1c, &G_0233b59c, DIALOG_FRAME_BOX_BOTTOM,
                          0, G_0238e028.y + G_0238e028.buttonOffsetY);
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_02349a1c, &G_0233b59c, DIALOG_FRAME_BOX,
                          0, G_0238e028.y + G_0238e028.messageOffsetY);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Dialog_Open(int stringId, DialogType type)
{
    ButtonBar_Deactivate();
    Dialog_Reset();
    G_0238e028.stringId = stringId;
    G_0238e028.type = type;
    if (type == DIALOG_TYPE_YES_NO) {
        G_0238e028.messageOffsetY = -14;
        G_0238e028.buttonOffsetY = 8;
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Dialog_ShowString(int stringId, DialogType type)
{
    Dialog_Open(stringId, type);
    TextSprite_SetString(&G_0238e028.message, G_0233b8c4, G_0238e028.stringId);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Dialog_ShowText(int stringId, DialogType type, const u16 *text)
{
    Dialog_Open(stringId, type);
    TextSprite_SetText(&G_0238e028.message, text);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Dialog_RequestClose(void)
{
    G_0238e028.closeRequested = TRUE;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

BOOL Dialog_IsCloseRequested(void)
{
    return G_0238e028.closeRequested;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

BOOL Dialog_IsOpen(void)
{
    return G_0238e028.stringId != DIALOG_STRING_NONE;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define DIALOG_SLIDE_FRAMES 15
#define DIALOG_X_STEP 16
#define DIALOG_HEIGHT 0x78
#define DIALOG_HEIGHT_YES_NO 0x90
#define DIALOG_TIMED_FRAMES 180
#define DIALOG_MIN_SHOWN_FRAMES 30

extern const u16 G_0233a000[];

extern void ButtonBar_Activate(void);

void Dialog_Update(void)
{
    int height;

    if (G_0238e028.x < G_0233a000[G_0238e028.targetXIndex]) {
        G_0238e028.x += DIALOG_X_STEP;
    } else if (G_0238e028.x > G_0233a000[G_0238e028.targetXIndex]) {
        G_0238e028.x -= DIALOG_X_STEP;
    }

    if (G_0238e028.stringId < 0) {
        return;
    }
    if (G_0238e028.type == DIALOG_TYPE_YES_NO) {
        height = DIALOG_HEIGHT_YES_NO;
    } else {
        height = DIALOG_HEIGHT;
    }

    switch (G_0238e028.phase) {
    case DIALOG_PHASE_OPENING:
        if (++G_0238e028.timer <= DIALOG_SLIDE_FRAMES) {
            G_0238e028.y = height * (DIALOG_SLIDE_FRAMES - G_0238e028.timer) / DIALOG_SLIDE_FRAMES;
        } else {
            if (G_0238e028.type == DIALOG_TYPE_WAIT) {
                ButtonBar_Activate();
            }
            G_0238e028.timer = 0;
            G_0238e028.phase = DIALOG_PHASE_SHOWN;
        }
        break;
    case DIALOG_PHASE_SHOWN:
        if (G_0238e028.type == DIALOG_TYPE_TIMED) {
            if (++G_0238e028.timer > DIALOG_TIMED_FRAMES) {
                G_0238e028.timer = 0;
                G_0238e028.phase = DIALOG_PHASE_CLOSING;
            }
        } else if (G_0238e028.type == DIALOG_TYPE_WAIT) {
            G_0238e028.timer++;
            if (G_0238e028.closeRequested) {
                ButtonBar_Deactivate();
                if (G_0238e028.timer > DIALOG_MIN_SHOWN_FRAMES) {
                    G_0238e028.timer = 0;
                    G_0238e028.phase = DIALOG_PHASE_CLOSING;
                }
            }
        } else if (G_0238e028.type == DIALOG_TYPE_YES_NO) {
            if (++G_0238e028.timer > DIALOG_MIN_SHOWN_FRAMES && G_0238e028.closeRequested) {
                G_0238e028.timer = 0;
                G_0238e028.phase = DIALOG_PHASE_CLOSING;
            }
        }
        break;
    case DIALOG_PHASE_CLOSING:
        if (++G_0238e028.timer <= DIALOG_SLIDE_FRAMES) {
            G_0238e028.y = height - height * (DIALOG_SLIDE_FRAMES - G_0238e028.timer) / DIALOG_SLIDE_FRAMES;
        } else {
            ButtonBar_Activate();
            Dialog_Reset();
        }
        break;
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

#define PAD_BUTTON_A 0x0001
#define PAD_BUTTON_B 0x0002
#define PAD_KEY_RIGHT 0x0010
#define PAD_KEY_LEFT 0x0020

#define DIALOG_ANSWER_NONE (-1)
#define DIALOG_CHOICE_NO 0
#define DIALOG_CHOICE_YES 1
#define SEQ_CURSOR_MOVE 0x1d

extern const HitBoxTable G_0233b4c4;

int Dialog_HandleYesNoInput(void)
{
    int answer = DIALOG_ANSWER_NONE;

    if (G_0238e028.type == DIALOG_TYPE_YES_NO && G_0238e028.phase == DIALOG_PHASE_SHOWN) {
        BOOL tappedYes = FALSE;
        BOOL tappedNo = FALSE;

        TouchButton_Update(&G_0238e028.button, &G_0233b4c4);
        if (TouchButton_WasTapped(&G_0238e028.button, DIALOG_CHOICE_YES)) {
            tappedYes = TRUE;
            G_0238e028.targetXIndex = DIALOG_CHOICE_YES;
        } else if (TouchButton_WasTapped(&G_0238e028.button, DIALOG_CHOICE_NO)) {
            G_0238e028.targetXIndex = DIALOG_CHOICE_NO;
            tappedNo = TRUE;
        }

        if (Input_GetTrigger(PAD_KEY_LEFT)) {
            G_0238e028.targetXIndex = DIALOG_CHOICE_NO;
            Sound_PlaySeq(SEQ_CURSOR_MOVE);
        } else if (Input_GetTrigger(PAD_KEY_RIGHT)) {
            G_0238e028.targetXIndex = DIALOG_CHOICE_YES;
            Sound_PlaySeq(SEQ_CURSOR_MOVE);
        } else if (Input_GetTrigger(PAD_BUTTON_A) || tappedYes) {
            answer = G_0238e028.targetXIndex;
        } else if (Input_GetTrigger(PAD_BUTTON_B) || tappedNo) {
            answer = DIALOG_CHOICE_NO;
        }
    }
    return answer;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void Dialog_RefreshLabels(void)
{
    TextSprite_SetString(&G_0238e028.yesLabel, G_0233b8c4, STRING_YES);
    TextSprite_SetString(&G_0238e028.noLabel, G_0233b8c4, STRING_NO);
}
#pragma pop

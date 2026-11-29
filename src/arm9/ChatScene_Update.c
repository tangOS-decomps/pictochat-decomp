// decomp: module=unk_autoload_0 addr=0x02327e80 name=ChatScene_Update
#include "include/chat_scene.h"
#include "include/chat_log.h"
#include "include/name_tag_cache.h"
#include "include/oam_buffer.h"
#include "include/TextLayoutEngine.h"
#include "include/nitro/gx/g2.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on
#pragma optimize_for_size on

/* Where the two profile text lines are drawn into the canvas's text layer. */
struct TextPlace {
    FontAlign y;
    FontAlign x;
};

struct View {
    struct TextPlace line[2];
    u16 dragText[2];        /* the character dragged off the keyboard, as a string */
    s16 corners[8];         /* x, y of the four corner marks of the touched key */
};

/* The user's language setting, read for the keyboard tab layout. */
struct LanguageBits {
    u16 language : 3;
    u16 rest : 13;
};

/* Low nibble of the firmware's favourite-colour byte. */
struct ColorNibbles {
    u8 color : 4;
    u8 rest : 4;
};

/* x positions of the three keyboard page tabs that move with the language. */
struct TabPositions {
    int a;
    int b;
    int c;
};

/* What FUN_023277ec returns for a touched row: a user's name, comment and colour. */
typedef struct {
    u16 name[NAME_TAG_NAME_LENGTH + 1];
    u16 comment[27];        /* 0x16 */
    u16 color;              /* 0x4c */
} TouchedProfile;

/* G_023a0098 from displayPixels on, and from 0x560 on: the code reaches the pen and
   the rainbow mode through these two symbols. */
struct CanvasPenView {
    u8 pad_0[8];
    DrawPen pen;            /* 0x08 = G_023a0098.pen */
};

struct CanvasRainbowView {
    u8 pad_0[0x10];
    u8 rainbowMode;         /* 0x10 = G_023a0098.rainbowMode */
};

extern struct CanvasPenView G_023a00d8;
extern struct CanvasRainbowView G_023a05f8;
extern struct TabPositions G_0233a0f0;
extern u16 G_0239fe98[];        /* text buffer after G_0239fe68 */
extern u8 G_0233b5cc[];
extern u8 G_0235ed70[];
extern u8 G_02348944[];
extern u8 G_02348ac4[];
extern u8 G_02348d44[];
extern u8 G_023490e4[];

extern OamBuffer *Oam_GetSubBuffer(void);
extern void OamBuffer_AddSpriteAt(OamBuffer *buf, void *sprite, void *anim, int frameNo, int x, int y);
extern void OamBuffer_AddSpriteWithPalette(OamBuffer *buf, void *sprite, void *anim, int frameNo, int palette);
extern void OamBuffer_AddSpriteAtWithPalette(OamBuffer *buf, void *sprite, void *anim, int frameNo, int x, int y, int palette);
extern void OamBuffer_AddSpriteWithObjMode(OamBuffer *buf, void *sprite, void *anim, int frameNo, int objMode);
extern void OamBuffer_AddSpriteWithPaletteAndPriority(OamBuffer *buf, void *sprite, void *anim, int frameNo, int palette, int priority);
extern void FUN_023210c8(TextSprite *sprite, int x, int y, int priority, int objMode);
extern const u16 *StringTable_GetString(int id);
extern void Dialog_ShowText(int stringId, int type, const u16 *text);
extern void Dialog_RequestClose(void);
extern int Dialog_IsCloseRequested(void);
extern int Dialog_IsOpen(void);
extern int Dialog_HandleYesNoInput(void);
extern void Dialog_RefreshLabels(void);
extern u16 *Owner_LoadNickname(void);
extern u16 *Owner_LoadComment(void);
extern int Owner_GetFavoriteColor(void);
extern void ColorCycle_Step(void);
extern void ColorCycle_Apply(void);
extern void ColorCycle_ShowColor(int paletteNumber);
extern void ColorCycle_Init(int color);
extern int Keyboard_GetDragChar(void);
extern void Keyboard_CancelPress(void);
extern void Keyboard_SelectPage(int index);
extern void Keyboard_NextPage(void);
extern void FUN_02323840(void);
extern int Keyboard_GetEnteredKey(void);
extern int Keyboard_IsKeyPressed(void);
extern void Keyboard_GetTouchedKeyCorners(s16 *corners);
extern void Keyboard_SetKeyTouched(void);
extern void DrawCanvas_UpdatePen(DrawCanvas *canvas, int unused);
extern void DrawCanvas_CycleLastKana(DrawCanvas *canvas);
extern void DrawCanvas_HandleKey(DrawCanvas *canvas, int key);
extern void DrawCanvas_UpdateOutsideTimer(DrawCanvas *canvas);
extern void App_ClearVramUploaded(void);
extern int App_IsVramUploaded(void);
extern int App_IsScreenActive(void);
extern void SubTextSlot_DrawAll(void);
extern TouchedProfile *FUN_023277ec(int x);
extern int NameTag_GetExtraWidth(int width, int scale);
extern void DrawCanvas_Send(DrawCanvas *canvas);
extern void DrawCanvas_CopyFromLog(DrawCanvas *canvas);
extern void DrawCanvas_ClearWithSound(DrawCanvas *canvas);
extern void NameTag_DrawFrame(void);
extern int ButtonPanel_GetButtonFrame(int button, BOOL selected);
extern void SubScreen_SetDimmed(int dim);
extern void SubScreen_LoadColorPalette(int color);
extern void Comm_ResetPeers(int leave);
extern int Comm_GetFailureKind(void);
extern int Comm_CanSend(void);
extern int Comm_GetState(void);
extern void wcscpy(u16 *dest, const u16 *src);
extern void wcsncpy(u16 *dest, const u16 *src, int length);
extern void Mem_ZeroBytes(void *p, int n);

void ChatScene_Update(void)
{
    u16 line0[14];
    u16 names[27];
    struct TabPositions tbl1;
    struct TabPositions tbl0;
    struct View view;
    u16 line1[256];
    DrawCanvas *app;
    const u16 *src;
    u16 *dst;
    TouchedProfile *entry;
    struct TabPositions *tbl;
    int id;
    int sel;
    int limit;
    int frame;
    int keys;
    int held;
    int value;

    app = &G_023a0098;
    if (G_0239fe68.state != 2) {
        switch (G_0239fe68.state - 4) {
        case 0:
            Sound_PlaySeq(0x28);
            SubScreen_LoadColorPalette(G_0239fe68.profileColor);
            view.line[0].x.anchor = view.line[0].y.anchor = view.line[0].x.justify = view.line[0].y.justify = 0;
            MIi_CpuClearFast(0, G_023a0098.layers[2].pixels, G_023a0098.bufferSize);
            line0[13] = 0;
            MIi_CpuClearFast(0, names, 0x1b);
            src = G_0239fe68.profileComment;
            dst = names;
            MIi_CpuClearFast(0, names, 0x36);
            while (*src != 0 && src < G_0239fe68.profileComment + 26) {
                *dst = *src;
                src++;
                dst++;
            }
            view.line[0].x.pos = 0x1a;
            view.line[0].y.pos = 0x12;
            wcsncpy(line0, names, 0xd);
            Font_DrawString(Font_GetCanvasFont(), &G_023a00c0.canvas, view.line[0].x, view.line[0].y, 1, 3, line0, 1);
            view.line[0].y.pos += 0x10;
            wcsncpy(line0, &names[13], 0xd);
            Font_DrawString(Font_GetCanvasFont(), &G_023a00c0.canvas, view.line[0].x, view.line[0].y, 1, 3, line0, 1);
            TextSprite_SetText(&G_023a060c, G_0239fe68.profileName);
            G_0239fe68.heldButton = -1;
            SubScreen_SetDimmed(1);
            G_0239fe68.state = 5;
            break;
        case 2:
            Sound_PlaySeq(0x28);
            SubScreen_LoadColorPalette(Owner_GetFavoriteColor());
            TextSprite_SetText(&G_023a060c, Owner_LoadNickname());
            MIi_CpuClearFast(0, G_023a0098.layers[2].pixels, G_023a0098.bufferSize);
            G_0239fe68.heldButton = -1;
            G2S_SetWndOutsidePlane(0x1f, 1);
            G2S_SetWndOBJInsidePlane(0x1f, 1);
            *(u16 *)0x04001050 = 0;
            App_ClearVramUploaded();
            G_0239fe68.state = 7;
            break;
        case 3:
            if (App_IsVramUploaded() != 0) {
                G_0239fe68.state = 0;
            }
            break;
        case 4:
            view.line[1].x.anchor = view.line[1].y.anchor = view.line[1].x.justify = view.line[1].y.justify = 0;
            MIi_CpuClearFast(0, app->layers[2].pixels, app->bufferSize);
            view.line[1].x.pos = 0x1a;
            view.line[1].y.pos = 2;
            switch (Comm_GetState()) {
            case 0xc:
                wcscpy(line1, StringTable_GetString(0x33));
                break;
            case 0xd:
                TextLayout_SetSpacing(line1, *FUN_023260bc());
                break;
            case 0xe:
                wcscpy(line1, StringTable_GetString(0x35));
                break;
            default:
                wcscpy(line1, StringTable_GetString(0x33));
                break;
            }
            Font_DrawString(Font_GetCanvasFont(), &G_023a00c0.canvas, view.line[1].x, view.line[1].y, 1, 4, line1, 1);
            G_0239fe68.heldButton = -1;
            Sound_PlaySeq(0x23);
            SubScreen_SetDimmed(1);
            G_0239fe68.state = 9;
            break;
        case 6:
            G_0239fe68.heldButton = -1;
            MIi_CpuClearFast(0, app->layers[2].pixels, app->bufferSize);
            G2S_SetWndOutsidePlane(0x1f, 1);
            G2S_SetWndOBJInsidePlane(0x1f, 1);
            *(u16 *)0x04001050 = 0;
            G_0239fe68.state = 1;
            break;
        }
    }

    if (App_IsScreenActive() != 0 && G_0239fe68.state == 0 && Comm_GetFailureKind() != 0) {
        G_0239fe68.state = 8;
    }

    switch (G_0239fe68.state) {
    case 0:
        DrawCanvas_UpdateOutsideTimer(app);
        sel = HitBoxTable_FindAt(&G_0233b4d8, Input_GetTouchX(), Input_GetTouchY());
        if (Input_GetTouchState() == TOUCH_STATE_PRESSED) {
            switch (sel) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
                G_0239fe68.heldButton = sel;
                break;
            case 15:
                limit = NameTag_GetExtraWidth(G_023a060c.width, 2) + 0x37;
                if (Input_GetTouchX() <= limit + 0x17) {
                    G_0239fe68.heldButton = sel;
                }
                break;
            }
            switch (sel) {
            case 5:
                if (app->pen.tool == 2) {
                    frame = app->rainbowMode + 1;
                    if (frame >= 2) {
                        frame = 0;
                    } else {
                        ColorCycle_ShowColor(DrawCanvas_GetCycleColor(app));
                    }
                    app->rainbowMode = (u8)frame;
                }
                app->pen.tool = 2;
                Sound_PlaySeq(0x10);
                break;
            case 6:
                app->pen.tool = 3;
                Sound_PlaySeq(0x11);
                break;
            case 8:
                app->pen.shape = 0;
                Sound_PlaySeq(0x12);
                break;
            case 7:
                app->pen.shape = 1;
                Sound_PlaySeq(0x13);
                break;
            case 3:
                ChatLog_CursorUp();
                break;
            case 4:
                ChatLog_CursorDown();
                break;
            case 18:
                entry = FUN_023277ec(Input_GetTouchX());
                if (entry != 0) {
                    G_0239fe68.profileName = entry->name;
                    G_0239fe68.profileComment = entry->comment;
                    G_0239fe68.profileColor = entry->color;
                    G_0239fe68.state = 4;
                }
                break;
            }
        } else if (RepeatTimer_IsDue(&G_0239fe80) != 0 && sel == G_0239fe68.heldButton) {
            switch (sel) {
            case 3:
                ChatLog_CursorUp();
                break;
            case 4:
                ChatLog_CursorDown();
                break;
            }
            RepeatTimer_Step(&G_0239fe80);
        } else if (Input_IsTouching() != 0 && sel != G_0239fe68.heldButton) {
            RepeatTimer_Reset(&G_0239fe80);
        } else if (Input_IsTouching() != 0 && sel == G_0239fe68.heldButton) {
            RepeatTimer_Step(&G_0239fe80);
        } else if (Input_GetTouchState() == TOUCH_STATE_RELEASED && sel == G_0239fe68.heldButton) {
            switch (sel) {
            case 0:
                DrawCanvas_Send(app);
                break;
            case 1:
                DrawCanvas_CopyFromLog(app);
                break;
            case 2:
                DrawCanvas_ClearWithSound(app);
                break;
            case 9:
                Keyboard_SelectPage(0);
                break;
            case 10:
                Keyboard_SelectPage(1);
                break;
            case 11:
                Keyboard_SelectPage(2);
                break;
            case 12:
                Keyboard_SelectPage(3);
                break;
            case 13:
                Keyboard_SelectPage(4);
                break;
            case 14:
                G_0239fe68.state = 1;
                break;
            case 15:
                G_0239fe68.profileName = Owner_LoadNickname();
                G_0239fe68.profileComment = Owner_LoadComment();
                G_0239fe68.profileColor = Owner_GetFavoriteColor();
                G_0239fe68.state = 4;
                break;
            }
        }
        if (Input_GetTouchState() == TOUCH_STATE_RELEASED) {
            G_0239fe68.heldButton = -1;
            RepeatTimer_Reset(&G_0239fe80);
        }
        keys = Input_GetPressedOrRepeated();
        held = (u16)Input_GetHeld(0x300);
        if (keys & 1) {
            Keyboard_SetKeyTouched();
        } else if (!(KeyRepeat_GetRepeated() & 2) && Input_GetTrigger(2) != 0 && app->currentLine == 0 &&
                   app->lines[app->currentLine].length == 0 &&
                   Input_IsTouching() == 0) {
            Keyboard_CancelPress();
            Dialog_RefreshLabels();
            TextLayout_SetLineHeight(G_0239fe98, *FUN_023260bc());
            Dialog_ShowText(0x39, 2, G_0239fe98);
            GXS_LoadOBJPltt(G_02348d44, 0x60, 0x20);
            GXS_LoadOBJPltt(&G_023490e4[((struct ColorNibbles *)0x02FFFC82)->color * 0x20], 0x1e0, 0x20);
            G_0239fe68.state = 2;
            Sound_PlaySeq(0x1a);
        } else if (keys & 0x400) {
            if (Keyboard_GetPage() == 1) {
                DrawCanvas_CycleLastKana(&G_023a0098);
            }
        } else if (keys & 0x800) {
            Keyboard_NextPage();
        } else if (held != 0) {
            if (G_0239fe68.shoulderScroll == 0) {
                if ((held & 0x200) && !(held & 0x100)) {
                    G_0239fe68.shoulderScroll = 1;
                } else if ((held & 0x100) && !(held & 0x200)) {
                    G_0239fe68.shoulderScroll = 2;
                }
            } else if (G_0239fe68.shoulderScroll == 1 || G_0239fe68.shoulderScroll == 3) {
                if (held & 0x100) {
                    G_0239fe68.shoulderScroll = 3;
                    G_0239fe68.scrollDelay = (G_0239fe68.scrollDelay + 1) % 10;
                    if (G_0239fe68.scrollDelay == 0) {
                        ChatLog_ScrollDown();
                    }
                }
                if (!(held & 0x200)) {
                    G_0239fe68.shoulderScroll = 0;
                }
            } else if (G_0239fe68.shoulderScroll == 2 || G_0239fe68.shoulderScroll == 4) {
                if (held & 0x200) {
                    G_0239fe68.shoulderScroll = 4;
                    G_0239fe68.scrollDelay = (G_0239fe68.scrollDelay + 1) % 10;
                    if (G_0239fe68.scrollDelay == 0) {
                        ChatLog_ScrollUp();
                    }
                }
                if (!(held & 0x100)) {
                    G_0239fe68.shoulderScroll = 0;
                }
            }
            if ((unsigned int)G_0239fe68.shoulderScroll <= 2) {
                if (keys & 0x200) {
                    ChatLog_CursorDown();
                } else if (keys & 0x100) {
                    ChatLog_CursorUp();
                }
            }
        } else if (keys & 8) {
            DrawCanvas_Send(&G_023a0098);
        } else if (held == 0) {
            G_0239fe68.shoulderScroll = 0;
            G_0239fe68.scrollDelay = 0;
        }
        if (Input_GetTrigger(4) != 0) {
            G_0239fe68.selectFrames = 0;
        } else if (Input_GetHeld(4) != 0) {
            if (G_0239fe68.selectFrames < 0x1e) {
                G_0239fe68.selectFrames = G_0239fe68.selectFrames + 1;
                if (G_0239fe68.selectFrames == 0x1e) {
                    DrawCanvas_ClearWithSound(&G_023a0098);
                }
            }
        } else if (Input_GetRelease(4) != 0 && G_0239fe68.selectFrames < 0x1e) {
            DrawCanvas_CopyFromLog(&G_023a0098);
        }
        if (G_0239fe68.state != 2) {
            FUN_02323840();
        }
        DrawCanvas_HandleKey(app, Keyboard_GetEnteredKey());
        break;
    case 5:
        id = HitBoxTable_FindAt(&G_0233b4d8, Input_GetTouchX(), Input_GetTouchY());
        switch (Input_GetTouchState()) {
        case 1:
            if (id == 0x10) {
                G_0239fe68.heldButton = id;
            }
            break;
        case 3:
            if (id == G_0239fe68.heldButton && id == 0x10) {
                G_0239fe68.state = 6;
            }
            G_0239fe68.heldButton = -1;
            break;
        }
        if (Input_GetTrigger(1) != 0) {
            G_0239fe68.state = 6;
        }
        FUN_023210c8(&G_023a068c, 0, 0, 0, 0);
        OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x1a, ButtonPanel_GetButtonFrame(0x10, 1));
        NameTag_DrawFrame();
        break;
    case 9:
        id = HitBoxTable_FindAt(&G_0233b4d8, Input_GetTouchX(), Input_GetTouchY());
        switch (Input_GetTouchState()) {
        case 1:
            if (id == 0x10) {
                G_0239fe68.heldButton = id;
            }
            break;
        case 3:
            if (id == G_0239fe68.heldButton && id == 0x10) {
                if (Comm_GetFailureKind() == 2) {
                    PM_ForceToPowerOff();
                } else {
                    G_0239fe68.state = 10;
                }
            }
            G_0239fe68.heldButton = -1;
            break;
        }
        if (Input_GetTrigger(1) != 0) {
            if (Comm_GetFailureKind() == 2) {
                PM_ForceToPowerOff();
            } else {
                G_0239fe68.state = 10;
            }
        }
        FUN_023210c8(&G_023a064c, 0, 0, 0, 0);
        OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x1a, ButtonPanel_GetButtonFrame(0x10, 1));
        if (G_0239fe68.state == 10) {
            Comm_ResetPeers(1);
        }
        break;
    case 2:
        if (Dialog_IsOpen() == 0) {
            G_0239fe68.closeFrames = G_0239fe68.closeFrames + 1;
            if (G_0239fe68.closeFrames > 0x16) {
                G_0239fe68.state = G_0239fe68.nextState;
                GXS_LoadOBJPltt(G_02348944, 0x60, 0x20);
                GXS_LoadOBJPltt(G_02348ac4, 0x1e0, 0x20);
                break;
            }
        }
        if (Dialog_IsCloseRequested() != 0) {
            break;
        }
        switch (Dialog_HandleYesNoInput()) {
        case 1:
            Sound_PlaySeq(0x1b);
            G_0239fe68.nextState = 3;
            Dialog_RequestClose();
            G_0239fe68.closeFrames = 0;
            break;
        case 0:
            Sound_PlaySeq(0x20);
            G_0239fe68.nextState = 0;
            Dialog_RequestClose();
            G_0239fe68.closeFrames = 0x16;
            break;
        }
        break;
    case 3:
        G_0239fe68.state = 1;
        break;
    }

    if (G_0239fe68.state == 0 || G_0239fe68.state == 2 || G_0239fe68.state == 3 ||
        G_0239fe68.state == 7) {
        NameTag_DrawFrame();
    }
    if (G_0239fe68.state != 2) {
        SubTextSlot_DrawAll();
    }
    Keyboard_GetTouchedKeyCorners(view.corners);
    if (Keyboard_GetDragChar() != 0) {
        view.dragText[0] = (u16)Keyboard_GetDragChar();
        view.dragText[1] = 0;
        TextSprite_SetText(&G_023a06cc, view.dragText);
        FUN_023210c8(&G_023a06cc, Input_GetTouchX(), Input_GetTouchY(), 0, 0);
    }
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x1e, view.corners[0], view.corners[1]);
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x1f, view.corners[2], view.corners[3]);
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x20, view.corners[4], view.corners[5]);
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x21, view.corners[6], view.corners[7]);
    if (Comm_CanSend() != 0) {
        OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 1, ButtonPanel_GetButtonFrame(0, 0));
        OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 2, ButtonPanel_GetButtonFrame(0, 0));
    }
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0, ButtonPanel_GetButtonFrame(0, 0));
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 3, ButtonPanel_GetButtonFrame(1, 0));
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 4, ButtonPanel_GetButtonFrame(2, 0));
    value = ButtonPanel_GetButtonFrame(0xe, 0);
    if (value == 7) {
        id = 0x12;
    } else {
        id = 0x11;
    }
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, id, value);
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 5, ButtonPanel_GetButtonFrame(3, 0));
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 6, ButtonPanel_GetButtonFrame(4, 0));
    id = 0;
    if (G_023a00d8.pen.tool == 2) {
        switch (G_023a05f8.rainbowMode) {
        case 3:
            id = 8;
            break;
        case 4:
            id = 9;
            break;
        case 1:
            id = 5;
            ColorCycle_Apply();
            ColorCycle_Step();
            break;
        case 0:
        case 2:
        default:
            ColorCycle_Init(6);
            id = 6;
            break;
        }
    } else {
        ColorCycle_Init(6);
    }
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 7, id);
    if (G_023a00d8.pen.tool == 3) {
        id = 6;
    } else {
        id = 0;
    }
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 8, id);
    if (G_023a00d8.pen.shape == 0) {
        id = 6;
    } else {
        id = 0;
    }
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0xa, id);
    if (G_023a00d8.pen.shape == 1) {
        id = 6;
    } else {
        id = 0;
    }
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 9, id);
    tbl0 = G_0233a0f0;
    Mem_ZeroBytes(&tbl1, 0xc);
    if (((struct LanguageBits *)0x02FFFCE4)->language == 0) {
        tbl = &tbl0;
    } else {
        tbl = &tbl1;
    }
    if (Keyboard_GetPage() == 0) {
        value = 6;
    } else {
        value = 0;
    }
    OamBuffer_AddSpriteAtWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0xb, 0, tbl->a, value);
    if (Keyboard_GetPage() == 2) {
        value = 6;
    } else {
        value = 0;
    }
    OamBuffer_AddSpriteAtWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0xc, 0, tbl->b, value);
    if (Keyboard_GetPage() == 1) {
        value = 6;
    } else {
        value = 0;
    }
    OamBuffer_AddSpriteAtWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0xd, 0, tbl->c, value);
    if (Keyboard_GetPage() == 3) {
        id = 6;
    } else {
        id = 0;
    }
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0xe, id);
    if (Keyboard_GetPage() == 4) {
        id = 6;
    } else {
        id = 0;
    }
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0xf, id);
    OamBuffer_AddSpriteWithPaletteAndPriority(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x10, 6, 3);
    OamBuffer_AddSpriteWithObjMode(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x10, 2);
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x1c, 0);
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x1d, 0);
    if ((G_0239fe68.state == 0 || G_0239fe68.state == 7) && G_0239fe68.heldButton == -1 &&
        Keyboard_IsKeyPressed() == 0) {
        DrawCanvas_UpdatePen(app, 0);
    }
    if (G_0239fe68.state == 0 || G_0239fe68.state == 7) {
        MIi_CpuCopyFast(app->layers[0].pixels, app->merged, app->bufferSize);
        DrawCanvas_OverlayPixels((u8 *)app->merged, (u8 *)app->layers[1].pixels, app->bufferSize);
        MIi_CpuCopyFast(app->merged, app->displayPixels, app->bufferSize);
    } else if (G_0239fe68.state != 2) {
        MIi_CpuCopyFast(app->layers[2].pixels, app->displayPixels, app->bufferSize);
    }
}

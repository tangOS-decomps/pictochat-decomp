// decomp: module=unk_autoload_0 addr=0x02327e80 name=ChatScene_Update
#include "include/nitro/gx/g2.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on
#pragma optimize_for_size on

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;

typedef struct Coord {
    s16 v : 12;
    u16 a : 2;
    u16 b :typedef  2;
} Coord;

struct Vec {
    struct Coord x;
  typedef   struct Coord y;
} Vec;

struct View {
    struct Vec v[2];
    s16typedef  w;
    s16 h;
    s16 pt[8];
} View;

struct Nibbles {
    u16typedef  lo : 4;
    u16 hi : 4;
    u16 rest : 8;
}typedef  Nibbles;

struct Nibbles8 {
    u8 lo : 4;
  typedef   u8 hi : 4;
} Nibbles8;

struct Bits3 {
    typedef u16 lo : 3;
    u16 rest : 13;
} Bits3;

struct Triple {
    int a;
    int b;
    int c;
} Triple;

struct Ctx {
    /* 0x00 */ int dir;
    /* 0x04 */ int hold;
    /* 0x08 */ int repeat;
    /* 0x0c */ int timer;
    /* 0x10 */ int state;
    /* 0x14 */ int next;
    /* 0x18 */ int unk18;
    /* 0x1c */ int unk1c;
typedef     /* 0x20 */ int sel;
    /* 0x24 */ void *unk24;
    /* 0x28 */ u16 *unk28;
    /* 0x2c */ int unk2c;
} Ctx;

struct App {
    /* 0x000 */ u8 pad000[0x10];
    /* 0x010 */ void *f10;
    /* 0x014 */ u8 pad014[0x10];
    /* 0x024 */ void *f24;
    /* 0x028 */ u8 pad028[0x10];
    /* 0x038 */ void *f38;
    /* 0x03c */ void *f3c;
    /* 0x040 */ void *f40;
    /* 0x044 */ int f44;
    /* 0x048 */ struct Nibbles modetypedef ;
    /* 0x04a */ u8 pad04a[0x520];
    /* 0x56a */ u16 patypedef ge;
    /* 0x56c */ u8 pad56c[4];
    /* 0x570 */ u8 f57typedef 0;
} App;

struct Slot {
    u8 pad000[0x156];
    /* 0x156 */ u1typedef 6 f156;
} Slot;

struct Entry {
    u8 pad000[0x4c];
typedef     /* 0x4c */ u16 f4c;
} Entry;

struct Bits8 {
    u8 pad000[8];
    /* 0x08 */ struct Nibbles mode;
} Bits8;

struct Sel {
    u8 pad000[0x10];
    /* 0x10 */ u8 f10;
} Sel;

struct Menu {
    u8 pad000[0xc];
    /* 0x0c */ u16 f0c;
} Menu;

extern struct Ctx G_0239fe68;
extern struct App G_023a0098;
extern struct Bits8 G_023a00d8;
extern struct Sel G_023a05f8;
extern struct Menu G_023a060c;
extern struct Triple G_0233a0f0;
extern int G_0239fe80[];
extern int G_0239fe98[];
extern int G_023a00c0[];
extern int G_023a064c[];
extern int G_023a068c[];
extern int G_023a06cc[];
extern int G_0233b4d8[];
extern int G_0233b5cc[];
extern int G_0235ed70[];
extern int G_02348944[];
extern int G_02348ac4[];
extern int G_02348d44[];
extern u8 G_023490e4[];

extern void Sound_PlaySeq(int);
extern int Oam_GetSubBuffer(void);
extern void OamBuffer_AddSpriteAt(int, void *, void *, int, int, int);
extern void OamBuffer_AddSpriteWithPalette(int, void *, void *, int, int);
extern void OamBuffer_AddSpriteAtWithPalette(int, void *, void *, int, int, int, int);
extern void OamBuffer_AddSpriteWithObjMode(int, void *, void *, int, int);
extern void OamBuffer_AddSpriteWithPaletteAndPriority(int, void *, void *, int, int, int);
extern void FUN_023210c8(void *, int, int, int, int);
extern int Input_GetTrigger(int);
extern int Input_GetHeld(int);
extern int Input_GetRelease(int);
extern int Input_IsTouching(void);
extern int Input_GetTouchState(void);
extern int Input_GetTouchX(void);
extern int Input_GetTouchY(void);
extern void TextSprite_SetText(void *, void *);
extern int Font_GetCanvasFont(void);
extern int StringTable_GetString(int);
extern void Dialog_ShowText(int, int, void *);
extern void Dialog_RequestClose(void);
extern int Dialog_IsCloseRequested(void);
extern int Dialog_IsOpen(void);
extern int Dialog_HandleYesNoInput(void);
extern void Dialog_RefreshLabels(void);
extern void *Owner_LoadNickname(void);
extern void *Owner_LoadComment(void);
extern int Owner_GetFavoriteColor(void);
extern void ColorCycle_Step(void);
extern void ColorCycle_Apply(void);
extern void ColorCycle_ShowColor(void);
extern void ColorCycle_Init(int);
extern int Keyboard_GetDragChar(void);
extern void Keyboard_CancelPress(void);
extern void Keyboard_SelectPage(int);
extern void Keyboard_NextPage(void);
extern int Keyboard_GetPage(void);
extern void FUN_02323840(void);
extern int Keyboard_GetEnteredKey(void);
extern int Keyboard_IsKeyPressed(void);
extern void Keyboard_GetTouchedKeyCorners(void *);
extern void Keyboard_SetKeyTouched(void);
extern void RepeatTimer_Step(void *);
extern void RepeatTimer_Reset(void *);
extern int RepeatTimer_IsDue(void *);
extern int KeyRepeat_GetRepeated(void);
extern int Input_GetPressedOrRepeated(void);
extern void DrawCanvas_GetCycleColor(void *);
extern void DrawCanvas_UpdatePen(void *, int);
extern void DrawCanvas_OverlayPixels(void *, void *, int);
extern void DrawCanvas_CycleLastKana(void *);
extern void DrawCanvas_HandleKey(void *, int);
extern void DrawCanvas_UpdateOutsideTimer(void *);
extern void App_ClearVramUploaded(void);
extern int App_IsVramUploaded(void);
extern int *FUN_023260bc(void);
extern int App_IsScreenActive(void);
extern void SubTextSlot_DrawAll(void);
extern struct Entry *FUN_023277ec(int);
extern int NameTag_GetExtraWidth(int, int);
extern void DrawCanvas_Send(void *);
extern void DrawCanvas_CopyFromLog(void *);
extern void DrawCanvas_ClearWithSound(void *);
extern void ChatLog_CursorUp(void);
extern void ChatLog_ScrollUp(void);
extern void ChatLog_CursorDown(void);
extern void ChatLog_ScrollDown(void);
extern void NameTag_DrawFrame(void);
extern int ButtonPanel_GetButtonFrame(int, int);
extern void SubScreen_SetDimmed(int);
extern void SubScreen_LoadColorPalette(int);
extern void Comm_ResetPeers(int);
extern int Comm_GetFailureKind(void);
extern int Comm_CanSend(void);
extern void TextLayout_SetSpacing(u16 *, int);
extern void TextLayout_SetLineHeight(void *, int);
extern int Comm_GetState(void);
extern void Font_DrawString(int, void *, struct Coord, struct Coord, int, int, u16 *, int);
extern int HitBoxTable_FindAt(void *, int, int);
extern void wcscpy(u16 *, int);
extern void wcsncpy(u16 *, u16 *, int);
extern void Mem_ZeroBytes(void *, int);

void ChatScene_Update(void)
{
    u16 line0[14];
    u16 names[27];
    struct Triple tbl1;
    struct Triple tbl0;
    struct View view;
    u16 line1[256];
    struct App *app;
    u16 *src;
    u16 *dst;
    struct Entry *entry;
    struct Triple *tbl;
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
            SubScreen_LoadColorPalette(G_0239fe68.unk2c);
            view.v[0].y.a = view.v[0].x.a = view.v[0].y.b = view.v[0].x.b = 0;
            MIi_CpuClearFast(0, G_023a0098.f38, G_023a0098.f44);
            line0[13] = 0;
            MIi_CpuClearFast(0, names, 0x1b);
            src = G_0239fe68.unk28;
            dst = names;
            MIi_CpuClearFast(0, names, 0x36);
            while (*src != 0 && src < G_0239fe68.unk28 + 26) {
                *dst = *src;
                src++;
                dst++;
            }
            view.v[0].y.v = 0x1a;
            view.v[0].x.v = 0x12;
            wcsncpy(line0, names, 0xd);
            Font_DrawString(Font_GetCanvasFont(), G_023a00c0, view.v[0].y, view.v[0].x, 1, 3, line0, 1);
            view.v[0].x.v += 0x10;
            wcsncpy(line0, &names[13], 0xd);
            Font_DrawString(Font_GetCanvasFont(), G_023a00c0, view.v[0].y, view.v[0].x, 1, 3, line0, 1);
            TextSprite_SetText(&G_023a060c, G_0239fe68.unk24);
            G_0239fe68.sel = -1;
            SubScreen_SetDimmed(1);
            G_0239fe68.state = 5;
            break;
        case 2:
            Sound_PlaySeq(0x28);
            SubScreen_LoadColorPalette(Owner_GetFavoriteColor());
            TextSprite_SetText(&G_023a060c, Owner_LoadNickname());
            MIi_CpuClearFast(0, G_023a0098.f38, G_023a0098.f44);
            G_0239fe68.sel = -1;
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
            view.v[1].y.a = view.v[1].x.a = view.v[1].y.b = view.v[1].x.b = 0;
            MIi_CpuClearFast(0, app->f38, app->f44);
            view.v[1].y.v = 0x1a;
            view.v[1].x.v = 2;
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
            Font_DrawString(Font_GetCanvasFont(), G_023a00c0, view.v[1].y, view.v[1].x, 1, 4, line1, 1);
            G_0239fe68.sel = -1;
            Sound_PlaySeq(0x23);
            SubScreen_SetDimmed(1);
            G_0239fe68.state = 9;
            break;
        case 6:
            G_0239fe68.sel = -1;
            MIi_CpuClearFast(0, app->f38, app->f44);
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
        sel = HitBoxTable_FindAt(G_0233b4d8, Input_GetTouchX(), Input_GetTouchY());
        if (Input_GetTouchState() == 1) {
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
                G_0239fe68.sel = sel;
                break;
            case 15:
                limit = NameTag_GetExtraWidth(G_023a060c.f0c, 2) + 0x37;
                if (Input_GetTouchX() <= limit + 0x17) {
                    G_0239fe68.sel = sel;
                }
                break;
            }
            switch (sel) {
            case 5:
                if (app->mode.hi == 2) {
                    frame = app->f570 + 1;
                    if (frame >= 2) {
                        frame = 0;
                    } else {
                        DrawCanvas_GetCycleColor(app);
                        ColorCycle_ShowColor();
                    }
                    app->f570 = (u8)frame;
                }
                app->mode.hi = 2;
                Sound_PlaySeq(0x10);
                break;
            case 6:
                app->mode.hi = 3;
                Sound_PlaySeq(0x11);
                break;
            case 8:
                app->mode.lo = 0;
                Sound_PlaySeq(0x12);
                break;
            case 7:
                app->mode.lo = 1;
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
                    G_0239fe68.unk24 = entry;
                    G_0239fe68.unk28 = (u16 *)((u8 *)entry + 0x16);
                    G_0239fe68.unk2c = entry->f4c;
                    G_0239fe68.state = 4;
                }
                break;
            }
        } else if (RepeatTimer_IsDue(G_0239fe80) != 0 && sel == G_0239fe68.sel) {
            switch (sel) {
            case 3:
                ChatLog_CursorUp();
                break;
            case 4:
                ChatLog_CursorDown();
                break;
            }
            RepeatTimer_Step(G_0239fe80);
        } else if (Input_IsTouching() != 0 && sel != G_0239fe68.sel) {
            RepeatTimer_Reset(G_0239fe80);
        } else if (Input_IsTouching() != 0 && sel == G_0239fe68.sel) {
            RepeatTimer_Step(G_0239fe80);
        } else if (Input_GetTouchState() == 3 && sel == G_0239fe68.sel) {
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
                G_0239fe68.unk24 = Owner_LoadNickname();
                G_0239fe68.unk28 = Owner_LoadComment();
                G_0239fe68.unk2c = Owner_GetFavoriteColor();
                G_0239fe68.state = 4;
                break;
            }
        }
        if (Input_GetTouchState() == 3) {
            G_0239fe68.sel = -1;
            RepeatTimer_Reset(G_0239fe80);
        }
        keys = Input_GetPressedOrRepeated();
        held = (u16)Input_GetHeld(0x300);
        if (keys & 1) {
            Keyboard_SetKeyTouched();
        } else if (!(KeyRepeat_GetRepeated() & 2) && Input_GetTrigger(2) != 0 && app->page == 0 &&
                   ((struct Slot *)((u8 *)app + app->page * 0x104))->f156 == 0 &&
                   Input_IsTouching() == 0) {
            Keyboard_CancelPress();
            Dialog_RefreshLabels();
            TextLayout_SetLineHeight(G_0239fe98, *FUN_023260bc());
            Dialog_ShowText(0x39, 2, G_0239fe98);
            GXS_LoadOBJPltt(G_02348d44, 0x60, 0x20);
            GXS_LoadOBJPltt(&G_023490e4[((struct Nibbles8 *)0x02FFFC82)->lo * 0x20], 0x1e0, 0x20);
            G_0239fe68.state = 2;
            Sound_PlaySeq(0x1a);
        } else if (keys & 0x400) {
            if (Keyboard_GetPage() == 1) {
                DrawCanvas_CycleLastKana(&G_023a0098);
            }
        } else if (keys & 0x800) {
            Keyboard_NextPage();
        } else if (held != 0) {
            if (G_0239fe68.dir == 0) {
                if ((held & 0x200) && !(held & 0x100)) {
                    G_0239fe68.dir = 1;
                } else if ((held & 0x100) && !(held & 0x200)) {
                    G_0239fe68.dir = 2;
                }
            } else if (G_0239fe68.dir == 1 || G_0239fe68.dir == 3) {
                if (held & 0x100) {
                    G_0239fe68.dir = 3;
                    G_0239fe68.repeat = (G_0239fe68.repeat + 1) % 10;
                    if (G_0239fe68.repeat == 0) {
                        ChatLog_ScrollDown();
                    }
                }
                if (!(held & 0x200)) {
                    G_0239fe68.dir = 0;
                }
            } else if (G_0239fe68.dir == 2 || G_0239fe68.dir == 4) {
                if (held & 0x200) {
                    G_0239fe68.dir = 4;
                    G_0239fe68.repeat = (G_0239fe68.repeat + 1) % 10;
                    if (G_0239fe68.repeat == 0) {
                        ChatLog_ScrollUp();
                    }
                }
                if (!(held & 0x100)) {
                    G_0239fe68.dir = 0;
                }
            }
            if ((unsigned int)G_0239fe68.dir <= 2) {
                if (keys & 0x200) {
                    ChatLog_CursorDown();
                } else if (keys & 0x100) {
                    ChatLog_CursorUp();
                }
            }
        } else if (keys & 8) {
            DrawCanvas_Send(&G_023a0098);
        } else if (held == 0) {
            G_0239fe68.dir = 0;
            G_0239fe68.repeat = 0;
        }
        if (Input_GetTrigger(4) != 0) {
            G_0239fe68.hold = 0;
        } else if (Input_GetHeld(4) != 0) {
            if (G_0239fe68.hold < 0x1e) {
                G_0239fe68.hold = G_0239fe68.hold + 1;
                if (G_0239fe68.hold == 0x1e) {
                    DrawCanvas_ClearWithSound(&G_023a0098);
                }
            }
        } else if (Input_GetRelease(4) != 0 && G_0239fe68.hold < 0x1e) {
            DrawCanvas_CopyFromLog(&G_023a0098);
        }
        if (G_0239fe68.state != 2) {
            FUN_02323840();
        }
        DrawCanvas_HandleKey(app, Keyboard_GetEnteredKey());
        break;
    case 5:
        id = HitBoxTable_FindAt(G_0233b4d8, Input_GetTouchX(), Input_GetTouchY());
        switch (Input_GetTouchState()) {
        case 1:
            if (id == 0x10) {
                G_0239fe68.sel = id;
            }
            break;
        case 3:
            if (id == G_0239fe68.sel && id == 0x10) {
                G_0239fe68.state = 6;
            }
            G_0239fe68.sel = -1;
            break;
        }
        if (Input_GetTrigger(1) != 0) {
            G_0239fe68.state = 6;
        }
        FUN_023210c8(G_023a068c, 0, 0, 0, 0);
        OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x1a, ButtonPanel_GetButtonFrame(0x10, 1));
        NameTag_DrawFrame();
        break;
    case 9:
        id = HitBoxTable_FindAt(G_0233b4d8, Input_GetTouchX(), Input_GetTouchY());
        switch (Input_GetTouchState()) {
        case 1:
            if (id == 0x10) {
                G_0239fe68.sel = id;
            }
            break;
        case 3:
            if (id == G_0239fe68.sel && id == 0x10) {
                if (Comm_GetFailureKind() == 2) {
                    PM_ForceToPowerOff();
                } else {
                    G_0239fe68.state = 10;
                }
            }
            G_0239fe68.sel = -1;
            break;
        }
        if (Input_GetTrigger(1) != 0) {
            if (Comm_GetFailureKind() == 2) {
                PM_ForceToPowerOff();
            } else {
                G_0239fe68.state = 10;
            }
        }
        FUN_023210c8(G_023a064c, 0, 0, 0, 0);
        OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x1a, ButtonPanel_GetButtonFrame(0x10, 1));
        if (G_0239fe68.state == 10) {
            Comm_ResetPeers(1);
        }
        break;
    case 2:
        if (Dialog_IsOpen() == 0) {
            G_0239fe68.timer = G_0239fe68.timer + 1;
            if (G_0239fe68.timer > 0x16) {
                G_0239fe68.state = G_0239fe68.next;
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
            G_0239fe68.next = 3;
            Dialog_RequestClose();
            G_0239fe68.timer = 0;
            break;
        case 0:
            Sound_PlaySeq(0x20);
            G_0239fe68.next = 0;
            Dialog_RequestClose();
            G_0239fe68.timer = 0x16;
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
    Keyboard_GetTouchedKeyCorners(view.pt);
    if (Keyboard_GetDragChar() != 0) {
        view.w = (s16)Keyboard_GetDragChar();
        view.h = 0;
        TextSprite_SetText(G_023a06cc, &view.w);
        FUN_023210c8(G_023a06cc, Input_GetTouchX(), Input_GetTouchY(), 0, 0);
    }
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x1e, view.pt[0], view.pt[1]);
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x1f, view.pt[2], view.pt[3]);
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x20, view.pt[4], view.pt[5]);
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0x21, view.pt[6], view.pt[7]);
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
    if (G_023a00d8.mode.hi == 2) {
        switch (G_023a05f8.f10) {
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
    if (G_023a00d8.mode.hi == 3) {
        id = 6;
    } else {
        id = 0;
    }
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 8, id);
    if (G_023a00d8.mode.lo == 0) {
        id = 6;
    } else {
        id = 0;
    }
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 0xa, id);
    if (G_023a00d8.mode.lo == 1) {
        id = 6;
    } else {
        id = 0;
    }
    OamBuffer_AddSpriteWithPalette(Oam_GetSubBuffer(), G_0235ed70, G_0233b5cc, 9, id);
    tbl0 = G_0233a0f0;
    Mem_ZeroBytes(&tbl1, 0xc);
    if (((struct Bits3 *)0x02FFFCE4)->lo == 0) {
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
    if ((G_0239fe68.state == 0 || G_0239fe68.state == 7) && G_0239fe68.sel == -1 &&
        Keyboard_IsKeyPressed() == 0) {
        DrawCanvas_UpdatePen(app, 0);
    }
    if (G_0239fe68.state == 0 || G_0239fe68.state == 7) {
        MIi_CpuCopyFast(app->f10, app->f3c, app->f44);
        DrawCanvas_OverlayPixels(app->f3c, app->f24, app->f44);
        MIi_CpuCopyFast(app->f3c, app->f40, app->f44);
    } else if (G_0239fe68.state != 2) {
        MIi_CpuCopyFast(app->f38, app->f40, app->f44);
    }
}

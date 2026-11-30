#ifndef CHAT_SCENE_H
#define CHAT_SCENE_H

#include "include/game_common.h"
#include "include/hit_box.h"
#include "include/repeat_timer.h"
#include "include/text_sprite.h"
#include "include/draw_canvas.h"

/* Top-level screen state at 0x0239c914 (the App_* functions and the chat room). */
typedef struct {
    s32 screen;         /* 0x00 */
    s32 state;          /* 0x04 */
    u32 clockTick;      /* 0x08: set once every CLOCK_TICK_FRAMES frames */
    u32 unk_c;
    BOOL vramUploaded;  /* 0x10: cleared by App_ClearVramUploaded */
    s32 nextScreen;     /* 0x14 */
} ChatScene;

#define CLOCK_TICK_FRAMES 20

extern ChatScene G_0239c914;

/* Number the chat messages put in at their digit mark (see TextLayout_FormatMessage). */
extern u32 G_0239c92c;
u32 *FUN_023260bc(void);    /* &G_0239c92c */

/* Touch boxes of the chat screen's buttons; 3 and 4 are the log's up and down arrows. */
extern const HitBoxTable G_0233b4d8;

/* Input and mode state of the chat room's sub-screen controls. */
typedef struct {
    s32 shoulderScroll;     /* 0x00: L/R hold-to-scroll state, 0 when idle */
    s32 selectFrames;       /* 0x04: frames SELECT has been held; at 30 the canvas is cleared */
    s32 scrollDelay;        /* 0x08: counts to 10 between held L/R scroll steps */
    s32 closeFrames;        /* 0x0c: frames since the quit dialog started closing */
    s32 state;              /* 0x10 */
    s32 nextState;          /* 0x14: state to enter once the dialog has closed */
    RepeatTimer touchRepeat;    /* 0x18: auto-repeat of a held log arrow */
    s32 heldButton;         /* 0x20: button the current touch started on, -1 for none */
    const u16 *profileName;     /* 0x24: profile shown on the name tag (state 4/5) */
    const u16 *profileComment;  /* 0x28 */
    s32 profileColor;       /* 0x2c */
} ChatSceneInput;

extern ChatSceneInput G_0239fe68;
/* G_0239fe68.touchRepeat; the code reaches it through its own symbol. */
extern RepeatTimer G_0239fe80;

extern DrawCanvas G_023a0098;   /* the chat room's draw canvas */
/* The canvas's text layer target (G_023a0098.layers[2].target) under its own symbol. */
extern FontTarget G_023a00c0;

/* Sub-screen text sprites. */
extern TextSprite G_023a060c;   /* the name tag: own name, or the profile being shown */
extern TextSprite G_023a064c;   /* string 0x1b */
extern TextSprite G_023a068c;
extern TextSprite G_023a06cc;   /* the character being dragged off the keyboard */

void ChatScene_Update(void);
void ChatScene_UploadCanvasAndKeys(void);
int ButtonPanel_GetButtonFrame(int button, BOOL selected);
void SubScreen_LoadColorPalette(int color);
void SubScreen_SetDimmed(BOOL dim);
BOOL ChatScene_IsLeaving(void);

/* Read and clear the G_0239c914 flags. */
void App_ClearVramUploaded(void);
BOOL App_IsVramUploaded(void);
BOOL App_IsScreenActive(void);    /* state == 2 */

/* Sub screen palette data: the BG palette runs up to where the OBJ palette starts.
   The favourite-colour ramps sit 0x100 bytes into the OBJ palette. */
extern u8 G_023486e4[];
extern u8 G_023488e4[];

/* Not matched yet. */
void FUN_02325040(void);
void FUN_0232647c(void);
void FUN_02326488(const u16 *text, int kind);
void FUN_02326c9c(void);

#endif

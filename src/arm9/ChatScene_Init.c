// decomp: module=unk_autoload_0 addr=0x023279bc name=ChatScene_Init
#include "include/chat_scene.h"
#include "include/name_tag_cache.h"
#include "include/oam_buffer.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/memory.h"

// Sub-screen setup for the chat scene: palettes, BG0, OBJ characters, the
// nickname/label text sprites, sub-text slots, the draw canvas and dialogs.

extern u8 G_0239fe78[];         /* G_0239fe68 from .state on */
extern u8 G_023488e4[];         /* start of the second region */
extern u8 G_endB_02348ae4[];    /* one past its end */
extern u8 G_02348d24[];
extern u8 G_023486e4[];         /* start of the first region */
extern u8 G_endA_023488e4[];    /* one past its end */
extern u8 G_02348ae4[];         /* per-slot table */
extern u8 G_0233b4ac[];
extern u8 G_02348704[];
extern u8 G_023464e4[];
extern u8 G_02346ce4[];
extern u8 G_0235ed70[];
extern u8 G_02349a1c[];

#define REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_DB_BG0OFS  (*(volatile int *)0x04001010)

extern void Keyboard_CancelPress(void);
extern int Owner_GetFavoriteColor(void);
extern void SubScreen_LoadColorPalette(int color);
extern OamBuffer *Oam_GetSubBuffer(void);
extern void OamBuffer_Reset(OamBuffer *buf);
extern void OamBuffer_LoadCharacters(OamBuffer *buf, void *charData);
extern void TextCanvas_Init(TextCanvas *canvas, u32 charVramOffset);
extern u16 *Owner_LoadNickname(void);
extern void TextSprite_CreateFromString(TextCanvas *canvas, TextSprite *sprite, void *messages, int stringId);
extern const u16 *StringTable_GetString(int id);
extern void SubTextSlot_InitAll(void);
extern void SubScreen_ResetBgOffsets(void);
extern void Dialog_Reset(void);
extern void Dialog_InitSprites(TextCanvas *canvas);

void ChatScene_Init(void)
{
    MIi_CpuClearFast(0, G_0239fe78, 0x20);
    Keyboard_CancelPress();
    G_0239fe68.heldButton = -1;
    RepeatTimer_InitDefault(&G_0239fe80);
    GXS_LoadOBJPltt(G_023488e4, 0, G_endB_02348ae4 - G_023488e4);
    GXS_LoadOBJPltt(G_02348d24, 0x40, 0x20);
    SubScreen_LoadColorPalette(Owner_GetFavoriteColor());
    GXS_LoadBGPltt(G_023486e4, 0, G_endA_023488e4 - G_023486e4);
    GXS_LoadBGPltt(G_0233b4ac, 0, 2);
    GXS_LoadBGPltt(G_02348704, 5 << 6, 0x16);
    GXS_LoadBGPltt(&G_02348ae4[Owner_GetFavoriteColor() * 16] + 6, 0x156, 0xa);
    REG_DB_BG0CNT = (u16)((REG_DB_BG0CNT & 0x43) | 4);
    GXS_LoadBG0Scr(G_023464e4, 0, G_02346ce4 - G_023464e4);
    REG_DB_BG0OFS = 0;
    OamBuffer_Reset(Oam_GetSubBuffer());
    OamBuffer_LoadCharacters(Oam_GetSubBuffer(), G_0235ed70);
    OamBuffer_LoadCharacters(Oam_GetSubBuffer(), G_02349a1c);
    TextCanvas_Init(TextCanvas_GetSub(), Oam_GetSubBuffer()->charVramOffset);
    TextSprite_Create(TextCanvas_GetSub(), &G_023a060c, G_0233b904, 0);
    TextSprite_SetText(&G_023a060c, Owner_LoadNickname());
    TextSprite_CreateFromString(TextCanvas_GetSub(), &G_023a064c, G_0233b904, 3);
    TextSprite_SetText(&G_023a064c, StringTable_GetString(0x1b));
    TextSprite_CreateFromString(TextCanvas_GetSub(), &G_023a068c, G_0233b904, 3);
    TextSprite_Create(TextCanvas_GetSub(), &G_023a06cc, G_0233b904, 5);
    SubTextSlot_InitAll();
    SubScreen_ResetBgOffsets();
    DrawCanvas_Clear(&G_023a0098);
    Dialog_Reset();
    Dialog_InitSprites(TextCanvas_GetSub());
}

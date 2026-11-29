// decomp: module=unk_autoload_0 addr=0x023279bc name=FUN_023279bc

// One-shot boot of the chat screen: clears the shared state block, wipes the
// three VRAM regions it draws into, programs the capture/blend register, then
// registers the four screen handlers and their per-screen data before handing
// control to the first one.

typedef unsigned short u16;

extern char G_0239fe78[];
extern char G_0239fe80[];
extern char G_023488e4[];      /* start of the second region */
extern char G_endB_02348ae4[]; /* one past its end */
extern char G_02348d24[];
extern char G_023486e4[];      /* start of the first region */
extern char G_endA_023488e4[]; /* one past its end */
extern char G_02348ae4[];      /* per-slot table */
extern char G_0233b4ac[];
extern char G_02348704[];
extern char G_023464e4[];
extern char G_02346ce4[];
extern char G_0235ed70[];
extern char G_02349a1c[];
extern char G_023a060c[];
extern char G_0233b904[];
extern char G_023a064c[];
extern char G_023a068c[];
extern char G_023a06cc[];
extern char G_023a0098[];

struct State {
    char pad00[0x20];
    int f20;    /* 0x20 */
};

extern struct State G_0239fe68;

#define REG_DISPCAPCNT (*(volatile u16 *)0x04001008)
#define REG_04001010   (*(volatile int *)0x04001010)

extern void FUN_0233746c(int, void *, int);
extern void Keyboard_CancelPress(void);
extern void RepeatTimer_InitDefault(void *);
extern void FUN_02336880(void *, int, int);
extern int Owner_GetFavoriteColor(void);
extern void SubScreen_LoadColorPalette(void);
extern void FUN_02336800(void *, int, int);
extern void FUN_023369fc(void *, int, int);
extern void *Oam_GetSubBuffer(void);
extern void OamBuffer_Reset(void *);
extern void OamBuffer_LoadCharacters(void *, void *);
extern void *TextCanvas_GetSub(void);
extern void TextCanvas_Init(void *, int);
extern void TextSprite_Create(void *, void *, void *, int);
extern int Owner_LoadNickname(void);
extern void TextSprite_SetText(void *, int);
extern void TextSprite_CreateFromString(void *, void *, void *, int);
extern int StringTable_GetString(int);
extern void SubTextSlot_InitAll(void);
extern void SubScreen_ResetBgOffsets(void);
extern void DrawCanvas_Clear(void *);
extern void Dialog_Reset(void);
extern void Dialog_InitSprites(void *);

void FUN_023279bc(void)
{
    FUN_0233746c(0, G_0239fe78, 0x20);
    Keyboard_CancelPress();
    G_0239fe68.f20 = -1;
    RepeatTimer_InitDefault(G_0239fe80);
    FUN_02336880(G_023488e4, 0, G_endB_02348ae4 - G_023488e4);
    FUN_02336880(G_02348d24, 0x40, 0x20);
    Owner_GetFavoriteColor();
    SubScreen_LoadColorPalette();
    FUN_02336800(G_023486e4, 0, G_endA_023488e4 - G_023486e4);
    FUN_02336800(G_0233b4ac, 0, 2);
    FUN_02336800(G_02348704, 5 << 6, 0x16);
    FUN_02336800(&G_02348ae4[Owner_GetFavoriteColor() * 16] + 6, 0x156, 0xa);
    REG_DISPCAPCNT = (u16)((REG_DISPCAPCNT & 0x43) | 4);
    FUN_023369fc(G_023464e4, 0, G_02346ce4 - G_023464e4);
    REG_04001010 = 0;
    OamBuffer_Reset(Oam_GetSubBuffer());
    OamBuffer_LoadCharacters(Oam_GetSubBuffer(), G_0235ed70);
    OamBuffer_LoadCharacters(Oam_GetSubBuffer(), G_02349a1c);
    TextCanvas_Init(TextCanvas_GetSub(), *(int *)((char *)Oam_GetSubBuffer() + 0x62c));
    TextSprite_Create(TextCanvas_GetSub(), G_023a060c, G_0233b904, 0);
    TextSprite_SetText(G_023a060c, Owner_LoadNickname());
    TextSprite_CreateFromString(TextCanvas_GetSub(), G_023a064c, G_0233b904, 3);
    TextSprite_SetText(G_023a064c, StringTable_GetString(0x1b));
    TextSprite_CreateFromString(TextCanvas_GetSub(), G_023a068c, G_0233b904, 3);
    TextSprite_Create(TextCanvas_GetSub(), G_023a06cc, G_0233b904, 5);
    SubTextSlot_InitAll();
    SubScreen_ResetBgOffsets();
    DrawCanvas_Clear(G_023a0098);
    Dialog_Reset();
    Dialog_InitSprites(TextCanvas_GetSub());
}

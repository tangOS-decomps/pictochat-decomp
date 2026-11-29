// decomp: module=unk_autoload_0 addr=0x023245a0 name=ChatScreen_Update
#include "include/game_common.h"

#pragma optimize_for_size on

#define SEQ_DIALOG_CLOSE 0x28

extern s32 G_0239be50;

extern void Dialog_Update(void);
extern void Dialog_Draw(void);
extern void FUN_02328ea8(void);
extern void ChatScene_Update(void);
extern void FUN_02326c9c(void);
extern BOOL ChatScene_IsLeaving(void);
extern u32 *FUN_023260bc(void);
extern u16 *Owner_LoadNickname(void);
extern int TextLayout_DrawGlyph(u16 *dest, u32 format, const u16 *name);
extern void FUN_02326488(const u16 *text, int unk);
extern void Comm_ResetPeers(int unk);
extern void Sound_PlaySeq(int seq);

BOOL ChatScreen_Update(void)
{
    u16 text[128];

    Dialog_Update();
    Dialog_Draw();
    FUN_02328ea8();
    ChatScene_Update();
    FUN_02326c9c();
    if (ChatScene_IsLeaving()) {
        u32 *format = FUN_023260bc();

        TextLayout_DrawGlyph(text, *format, Owner_LoadNickname());
        FUN_02326488(text, 0x11);
        Comm_ResetPeers(1);
        G_0239be50 = 0;
        Sound_PlaySeq(SEQ_DIALOG_CLOSE);
        return TRUE;
    }
    return FALSE;
}

//cpp
// decomp: module=unk_autoload_0 addr=0x023245fc name=ChatScreen_UploadVram

#pragma thumb on
extern "C" {
extern void FUN_02328ce4(void);
extern void ChatLog_LoadVisibleRows(void);
void ChatScreen_UploadVram(void) { FUN_02328ce4(); ChatLog_LoadVisibleRows(); }
}

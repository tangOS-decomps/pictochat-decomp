//cpp
// decomp: module=unk_autoload_0 addr=0x023245fc name=ChatScreen_UploadVram

#pragma thumb on
extern "C" {
extern void ChatScene_UploadCanvasAndKeys(void);
extern void ChatLog_LoadVisibleRows(void);
void ChatScreen_UploadVram(void) { ChatScene_UploadCanvasAndKeys(); ChatLog_LoadVisibleRows(); }
}

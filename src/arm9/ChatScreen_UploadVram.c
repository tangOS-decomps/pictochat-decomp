#include "include/chat_log.h"
#include "include/chat_scene.h"

#pragma thumb on
void ChatScreen_UploadVram(void) { ChatScene_UploadCanvasAndKeys(); ChatLog_LoadVisibleRows(); }

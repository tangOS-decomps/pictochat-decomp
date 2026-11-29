// decomp: module=unk_autoload_0 addr=0x023278a0 name=ChatSound_Update
#include "include/melody.h"
extern void Sound_Main(void);
void ChatSound_Update(void) {
    Sound_Main();
    Melody_Update();
}


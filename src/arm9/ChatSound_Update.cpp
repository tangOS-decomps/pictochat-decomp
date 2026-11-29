//cpp
extern "C" {
// decomp: module=unk_autoload_0 addr=0x023278a0 name=ChatSound_Update
extern void Sound_Main(void);
extern void Melody_Update(void);
void ChatSound_Update(void) {
    Sound_Main();
    Melody_Update();
}

}

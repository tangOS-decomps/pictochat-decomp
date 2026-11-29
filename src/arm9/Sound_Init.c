// decomp: module=unk_autoload_0 addr=0x02320938 name=Sound_Init
#include "include/sound.h"

extern void FUN_0232e754(void);
extern void FUN_0233016c(void *buffer, u32 size, int);
extern void FUN_0232f4ac(void *archive, const void *sdat);
extern void FUN_0232fd90(int);
extern void FUN_0232e980(u32 *handle);

extern u8 gSoundHeap[];
extern u8 gSoundArchive[];
extern const u8 gSoundData[];   /* embedded SDAT */

void Sound_Init(void)
{
    FUN_0232e754();
    FUN_0233016c(gSoundHeap, 0x1000, 1);
    FUN_0232f4ac(gSoundArchive, gSoundData);
    FUN_0232fd90(0);
    FUN_0232e980(&gSound.handle);
}

// decomp: module=unk_autoload_0 addr=0x02320938 name=Sound_Init
#include "include/sound.h"

extern void FUN_0232e754(void);
extern void FUN_0233016c(void *buffer, u32 size, int);
extern void FUN_0232f4ac(void *archive, const void *sdat);
extern void FUN_0232fd90(int);
extern void FUN_0232e980(u32 *handle);

extern u8 G_0236b7e0[];
extern u8 G_0236b748[];
extern const u8 G_0233ff64[];   /* embedded SDAT */

void Sound_Init(void)
{
    FUN_0232e754();
    FUN_0233016c(G_0236b7e0, 0x1000, 1);
    FUN_0232f4ac(G_0236b748, G_0233ff64);
    FUN_0232fd90(0);
    FUN_0232e980(&G_0236b73c.handle);
}

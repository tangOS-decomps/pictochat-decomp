// decomp: module=unk_autoload_0 addr=0x02320938 name=Sound_Init
#include "include/sound.h"

extern void NNS_SndInit(void);
extern void SndEffect_Start(void *buffer, u32 size, int);
extern void NNS_SndArcInitOnMemory(void *archive, const void *sdat);
extern void NNS_SndArcPlayerSetup(int);
extern void NNS_SndHandleInit(u32 *handle);

extern u8 G_0236b7e0[];
extern u8 G_0236b748[];
extern const u8 G_0233ff64[];   /* embedded SDAT */

void Sound_Init(void)
{
    NNS_SndInit();
    SndEffect_Start(G_0236b7e0, 0x1000, 1);
    NNS_SndArcInitOnMemory(G_0236b748, G_0233ff64);
    NNS_SndArcPlayerSetup(0);
    NNS_SndHandleInit(&G_0236b73c.handle);
}

// decomp: module=unk_autoload_0 addr=0x02320c74 name=Oam_GetMainBuffer
#pragma optimize_for_size on
#include "include/oam_buffer.h"

OamBuffer *Oam_GetMainBuffer(void)
{
    return &gOamSystem.main;
}

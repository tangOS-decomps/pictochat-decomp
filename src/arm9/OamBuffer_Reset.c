// decomp: module=unk_autoload_0 addr=0x02320ac8 name=OamBuffer_Reset
#pragma optimize_for_size on
#include "include/oam_buffer.h"

void OamBuffer_Reset(OamBuffer *buf)
{
    int i;

    for (i = 0; i < OAM_MAX_CHAR_LOADS; i++) {
        buf->charLoads[i].charData = 0;
        buf->charLoads[i].vramOffset = 0;
    }
    buf->charLoadCount = 0;
    buf->charVramOffset = 0;
    buf->entryCount = 0;
    buf->affineCount = 0;
}

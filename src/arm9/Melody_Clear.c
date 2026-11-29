// decomp: module=unk_autoload_0 addr=0x02322df0 name=Melody_Clear
#include "include/melody.h"

#pragma optimize_for_size on

void Melody_Clear(Melody *melody, int length)
{
    int i;
    int j;
    u8 *header = &melody->type;

    header[0] = MELODY_TYPE_EMPTY;
    for (i = 1; i < 6u; i++)
        header[i] = 0;

    if (length > MELODY_MAX_NOTES)
        length = MELODY_MAX_NOTES;
    for (j = 0; j < length; j++)
        melody->notes[j] = MELODY_NOTE_BLANK;
}

// decomp: module=unk_autoload_0 addr=0x02322e4c name=Melody_GetLength
#include "include/melody.h"

#pragma optimize_for_size on

int Melody_GetLength(const Melody *melody)
{
    u8 length = 0;
    u8 i;

    if (melody->noteLength == 0 || melody->noteLength > 48)
        return 0;

    do {
        if (melody->notes[length++] == MELODY_NOTE_END)
            break;
    } while (length < MELODY_MAX_NOTES + 1);

    for (i = 0; i < length; i++) {
        if (melody->notes[i] >= MELODY_NOTE_BLANK + 1)
            return 0;
    }
    if (length >= MELODY_MAX_NOTES + 1)
        length = 0;
    return length;
}

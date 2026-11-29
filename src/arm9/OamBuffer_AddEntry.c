// decomp: module=unk_autoload_0 addr=0x02320fa0 name=OamBuffer_AddEntry
#pragma optimize_for_size on
#include "include/oam_buffer.h"

BOOL OamBuffer_AddEntry(OamBuffer *buf, const OamEntry *entry, const OamAffine *affine)
{
    if (buf->entryCount == OAM_ENTRY_COUNT - 1) {
        return FALSE;
    }
    if (affine != NULL && buf->affineCount == OAM_AFFINE_COUNT - 1) {
        return FALSE;
    }

    buf->entries[buf->entryCount] = *entry;
    buf->entries[buf->entryCount].affineIndex = affine != NULL ? buf->affineCount : 0;
    if (affine != NULL) {
        buf->affine[buf->affineCount] = *affine;
        buf->affineCount++;
    }
    buf->entryCount++;
    return TRUE;
}

//cpp
// decomp: module=unk_autoload_0 addr=0x0232e000 name=HitBoxTable_GetCount
#include "include/hit_box.h"

extern "C" u16 HitBoxTable_GetCount(const HitBoxTable *table)
{
    return table->count;
}

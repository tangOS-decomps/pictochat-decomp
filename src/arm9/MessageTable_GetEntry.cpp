//cpp
// decomp: module=unk_autoload_0 addr=0x0232dfa8 name=MessageTable_GetEntry
#include "include/message_table.h"

typedef struct MessageTable {
    u8 unk_00[6];
    u16 count;                  // 0x6
    MessageEntry entries[1];    // 0x8
} MessageTable;

// Entry id of the table, or NULL when id is out of range.
extern "C" MessageEntry *MessageTable_GetEntry(MessageTable *table, int id)
{
    u16 count = table->count;
    MessageEntry *entries = table->entries;

    if (id < 0 || id >= count)
        return 0;
    return &entries[id];
}

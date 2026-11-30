// decomp: module=unk_autoload_0 addr=0x0232dfa8 name=MessageTable_GetEntry
#include "include/message_table.h"

// Entry id of the table, or NULL when id is out of range.
MessageEntry *MessageTable_GetEntry(MessageTable *table, int id)
{
    u16 count = table->count;
    MessageEntry *entries = table->entries;

    if (id < 0 || id >= count)
        return 0;
    return &entries[id];
}

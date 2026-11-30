// flags: -O4,p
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

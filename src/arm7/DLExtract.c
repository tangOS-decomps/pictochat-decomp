// decomp: module=arm7 addr=0x022c5bb0 name=DLExtract
// flags: -noThumb

#include "include/nitro/os/alloc.h"

Cell *DLExtract(Cell *list, Cell *cell)
{
    if (cell->next != NULL) {
        cell->next->prev = cell->prev;
    }

    if (cell->prev == NULL) {
        list = cell->next;
    } else {
        cell->prev->next = cell->next;
    }

    return list;
}

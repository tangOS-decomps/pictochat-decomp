// decomp: module=arm7 addr=0x022c5bd8 name=DLInsert
// flags: -O4,s -noThumb

// Free-list insert with coalescing. Walks the address-ordered list to find the
// first block at or above `blk`, links `blk` in, then merges forward into the
// successor and backward into the predecessor when they are adjacent. Returns
// the (possibly new) list head.

#include "include/nitro/os/alloc.h"

Cell *DLInsert(Cell *list, Cell *cell)
{
    Cell *prev = NULL;
    Cell *next = list;

    while (next != NULL) {
        if (cell <= next) {
            break;
        }
        prev = next;
        next = next->next;
    }

    cell->prev = prev;
    cell->next = next;

    if (next != NULL) {
        next->prev = cell;
        if ((Cell *)((char *)cell + cell->size) == next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next != NULL) {
                next->prev = cell;
            }
        }
    }

    if (prev != NULL) {
        prev->next = cell;
        if ((Cell *)((char *)prev + prev->size) == cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next != NULL) {
                next->prev = prev;
            }
        }
    } else {
        list = cell;
    }

    return list;
}

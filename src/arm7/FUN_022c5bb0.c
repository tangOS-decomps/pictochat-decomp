// decomp: module=arm7 addr=0x022c5bb0 name=FUN_022c5bb0
// flags: -noThumb

typedef struct Cell {
    struct Cell *prev;
    struct Cell *next;
} Cell;

Cell *FUN_022c5bb0(Cell *list, Cell *cell)
{
    if (cell->next != 0) {
        cell->next->prev = cell->prev;
    }

    if (cell->prev == 0) {
        list = cell->next;
    } else {
        cell->prev->next = cell->next;
    }

    return list;
}

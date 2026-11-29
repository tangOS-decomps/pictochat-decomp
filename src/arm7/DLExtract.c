// decomp: module=arm7 addr=0x022c5bb0 name=DLExtract
// flags: -noThumb

typedef struct Cell {
    struct Cell *prev;
    struct Cell *next;
} Cell;

Cell *DLExtract(Cell *list, Cell *cell)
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

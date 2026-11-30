// decomp: module=unk_autoload_0 addr=0x02325c7c name=DrawCanvas_AbsDiff
#include "include/draw_canvas.h"
// Contributed by opie-x (TangOS Discord): AI-assisted candidate (local
// checkpoints/final-v1 model), verified byte-exact via tools/match.py.
// Absolute difference.
int DrawCanvas_AbsDiff(int a, int b) {
    if (a > b) return a - b;
    return b - a;
}


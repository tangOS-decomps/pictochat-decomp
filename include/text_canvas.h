#ifndef TEXT_CANVAS_H
#define TEXT_CANVAS_H

#include "include/game_common.h"
#include "include/nns_fnd.h"

#define TEXT_CANVAS_BUFFER_SIZE 0x10000

/* Per-screen descriptor for the 4bpp character buffer text and drawings are rendered into. */
typedef struct {
    NNSFndList sprites;     /* 0x00: TextSprites placed in the buffer, linked at offset 0 */
    u16 charBase;           /* 0x0c: first OBJ char name of the buffer in VRAM */
    u16 charBase2;          /* 0x0e */
    u16 isMainScreen;       /* 0x10 */
    u16 pad_12;
    u8 *pixels;             /* 0x14: TEXT_CANVAS_BUFFER_SIZE bytes */
    u8 unk_18[8];
} TextCanvas;

typedef struct {
    TextCanvas main;
    TextCanvas sub;
} TextCanvasPair;

extern TextCanvasPair G_0236db34;
extern u8 G_0236db74[TEXT_CANVAS_BUFFER_SIZE];
extern u8 G_0237db74[TEXT_CANVAS_BUFFER_SIZE];

#endif

#ifndef OAM_BUFFER_H
#define OAM_BUFFER_H

#include "include/game_common.h"

#define OAM_ENTRY_COUNT    128
#define OAM_AFFINE_COUNT   32
#define OAM_MAX_CHAR_LOADS 4

typedef union {
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
        s16 affineParam;
    };
    struct {
        u32 attr01;
        u32 attr23;
    };
    struct {
        u32 y : 8;
        u32 affineMode : 2;
        u32 objMode : 2;
        u32 mosaic : 1;
        u32 colorMode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 affineIndex : 5;
        u32 size : 2;
        u32 charNo : 10;
        u32 priority : 2;
        u32 palette : 4;
        u32 : 16;
    };
} OamEntry;

/* fx32 affine matrix, packed into the affineParam slots of four OAM entries. */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} OamAffine;

typedef struct {
    void *charData;
    u32 vramOffset;
} OamCharLoad;

/* CPU-side shadow of one screen's OAM plus its character-VRAM allocator. */
typedef struct {
    OamEntry entries[OAM_ENTRY_COUNT];      /* 0x000 */
    OamAffine affine[OAM_AFFINE_COUNT];     /* 0x400 */
    s32 entryCount;                         /* 0x600 */
    u32 affineCount;                            /* 0x604 */
    OamCharLoad charLoads[OAM_MAX_CHAR_LOADS]; /* 0x608 */
    s32 charLoadCount;                      /* 0x628 */
    u32 charVramOffset;                     /* 0x62c */
} OamBuffer;

typedef struct {
    OamBuffer main;
    OamBuffer sub;
    BOOL transferPending;
} OamSystem;

extern OamSystem G_0236c8a8;

OamBuffer *Oam_GetSubBuffer(void);
void Oam_GetObjDimensions(s32 objSize, int *width, int *height);

#endif

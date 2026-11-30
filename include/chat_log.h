#ifndef CHAT_LOG_H
#define CHAT_LOG_H

#include "include/game_common.h"

/* The chat log keeps its last CHAT_LOG_SLOTS entries in ring buffers. */
#define CHAT_LOG_SLOTS 0x400
#define CHAT_LOG_FULL 0x380
#define CHAT_LOG_SLOT_BYTES 0x400

/* One received or sent entry (0x1c bytes). */
typedef struct {
    u8 *image;          /* 0x00: first slot of its pixels in ChatLog.images */
    u8 unk_4[0x16];
    u8 kind;            /* 0x1a */
    u8 bands;           /* 0x1b: 16-pixel bands of drawing */
} ChatLogEntry;

typedef struct {
    u8 *unk_0;
    s32 count;          /* 0x04 */
    ChatLogEntry *entries; /* 0x08: CHAT_LOG_SLOTS entries */
    u8 *images;         /* 0x0c: CHAT_LOG_SLOTS * CHAT_LOG_SLOT_BYTES */
    u8 *unk_10;
    s32 scroll;         /* 0x14 */
    s32 cursor;         /* 0x18: entry row the view is on */
    u32 unk_1c;
    s32 head;           /* 0x20 */
    u32 unk_24;
    u32 unk_28;
} ChatLog;

#define ENTRY_KIND_NONE 0x10

extern ChatLog G_0239c930;

/* Steps the log cursor one entry older (direction < 0) or newer; TRUE when it moved.
   The arrow buttons call it with scrollView 0, the scroll buttons with 1. */
BOOL ChatLog_StepCursor(int direction, BOOL scrollView);
void ChatLog_CursorUp(void);
void ChatLog_CursorDown(void);
void ChatLog_ScrollUp(void);
void ChatLog_ScrollDown(void);

int ChatLog_NextIndex(int index);
int ChatLog_PrevIndex(int index);
void ChatLog_LoadVisibleRows(void);

#endif

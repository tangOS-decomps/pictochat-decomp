#ifndef OWNER_INFO_H
#define OWNER_INFO_H

#include "include/game_common.h"

#define OWNER_NICKNAME_MAX 10
#define OWNER_COMMENT_MAX 26

/* Owner name and message from the user settings copy in main RAM. */
typedef struct OwnerNickname {
    u16 text[OWNER_NICKNAME_MAX];
    u8 length;
} OwnerNickname;

typedef struct OwnerComment {
    u16 text[OWNER_COMMENT_MAX];
    u8 length;
} OwnerComment;

#define OWNER_NICKNAME ((OwnerNickname *)0x02FFFC86)
#define OWNER_COMMENT ((OwnerComment *)0x02FFFC9C)

#endif

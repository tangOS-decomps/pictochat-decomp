#ifndef GAME_COMMON_H
#define GAME_COMMON_H

#include "include/nds/types.h"

/* Clears n bytes and returns p; a NULL p or a zero n does nothing. */
void *Mem_ZeroBytes(void *p, int n);

#endif

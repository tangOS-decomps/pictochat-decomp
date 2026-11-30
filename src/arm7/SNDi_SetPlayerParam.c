// decomp: module=arm7 addr=0x022c8b50 name=SNDi_SetPlayerParam
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"
#include "include/nitro/snd/snd.h"

void SNDi_SetPlayerParam(int playerNo, unsigned int offset, unsigned int data, int size)
{
    unsigned char *p = (unsigned char *)&G_03805d7c[playerNo];

    switch (size) {
    case 1:
        *(unsigned char *)(p + offset) = (unsigned char)data;
        break;
    case 2:
        *(unsigned short *)(p + offset) = (unsigned short)data;
        break;
    case 4:
        *(unsigned int *)(p + offset) = data;
        break;
    }
}

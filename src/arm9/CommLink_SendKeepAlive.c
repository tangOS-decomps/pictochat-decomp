// decomp: module=unk_autoload_0 addr=0x0232a8b8 name=CommLink_SendKeepAlive
#include "include/comm_state.h"

#pragma thumb on

#define RAND_MULTIPLIER 0x5eedf715
#define RAND_INCREMENT  0x1b0cb173

void FUN_02337584(const void *src, void *dest, u32 size);
void CommSendQueue_Add(int unk, void *data, u32 size, u16 aidMask, void (*callback)(void *arg));
void CommLink_OnKeepAliveSent(void *arg);

void CommLink_SendKeepAlive(void)
{
    CommPacketHeader header;

    if (G_023bd698.unk_10 != 0) {
        return;
    }
    G_023bd698.unk_10 = 1;
    header.kind = 5;
    header.size = sizeof(header) + sizeof(G_023bd7b4);
    header.seed = G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
    FUN_02337584(&header, G_023bd698.buf_3c, sizeof(header));
    FUN_02337584(G_023bd7b4, (u8 *)G_023bd698.buf_3c + sizeof(header), sizeof(G_023bd7b4));
    CommSendQueue_Add(12, G_023bd698.buf_3c, sizeof(header) + sizeof(G_023bd7b4), 0xffff, CommLink_OnKeepAliveSent);
}

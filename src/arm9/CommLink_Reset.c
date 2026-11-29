// decomp: module=unk_autoload_0 addr=0x0232a1e4 name=CommLink_Reset
#include "include/comm_state.h"

#pragma thumb on

#define COMM_PEER_COUNT 16

typedef struct {
    u16 half[3];
} CommMacAddr;

typedef struct {
    u16 unk_0;
    u8 pad_2[0xa];
    u16 unk_c;
    u8 pad_e[2];
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1c;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2c;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u32 unk_3c;
    u32 unk_40;
    u32 unk_44;
    u32 unk_48;
    u32 unk_4c[3];
    u32 unk_58;
    u32 unk_5c;
    u32 unk_60;
} CommLink;

extern CommLink G_023bd698;
extern CommMacAddr G_023bd754[COMM_PEER_COUNT];
extern CommMacAddr G_023bd7b4[COMM_PEER_COUNT];

void FUN_023374f0(void *dest, u8 value, u32 size);
void FUN_0232b9e4(void);
void FUN_0232c0c4(void);

void CommLink_Reset(void)
{
    CommMacAddr zero;
    CommMacAddr none;
    int i;

    G_023bd698.unk_c = 0xffff;
    G_023bd698.unk_38 = 0;
    G_023bd698.unk_30 = 0;
    G_023bd698.unk_40 = 0;
    G_023bd698.unk_2c = 0;
    G_023bd698.unk_48 = 0;
    G_023bd698.unk_14 = 0;
    G_023bd698.unk_1c = 0;
    G_023bd698.unk_10 = 0;
    G_023bd698.unk_20 = 0;
    G_023bd698.unk_24 = 0;
    G_023bd698.unk_0 = 8;
    G_023bd698.unk_5c = 0;
    G_023bd698.unk_60 = 0;
    G_023bd698.unk_58 = 0;
    FUN_023374f0(&zero, 0, sizeof(zero));
    for (i = 0; i < COMM_PEER_COUNT; i++) {
        none = zero;
        G_023bd7b4[i] = none;
        G_023bd754[i] = none;
    }
    FUN_0232b9e4();
    FUN_0232c0c4();
}

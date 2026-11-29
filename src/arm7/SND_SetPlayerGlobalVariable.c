// decomp: module=arm7 addr=0x022c9a40 name=SND_SetPlayerGlobalVariable
// flags: -O4,s

#pragma thumb on

typedef struct SNDSharedWorkVars {
    unsigned char unk000[0x260];
    short globalVariable[16];           /* +0x260 */
} SNDSharedWorkVars;

extern SNDSharedWorkVars *G_03805838;

void SND_SetPlayerGlobalVariable(int varNo, short var)
{
    G_03805838->globalVariable[varNo] = var;
}

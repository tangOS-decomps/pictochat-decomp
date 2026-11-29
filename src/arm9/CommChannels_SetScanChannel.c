// decomp: module=unk_autoload_0 addr=0x02329d24 name=CommChannels_SetScanChannel
#pragma thumb on
extern int Comm_GetState(void);
extern unsigned short G_023bd60C[];

void CommChannels_SetScanChannel(unsigned short v)
{
    if (Comm_GetState() == 0 || Comm_GetState() == 1)
        G_023bd60C[2] = v;
}

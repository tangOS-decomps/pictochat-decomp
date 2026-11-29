//cpp
// decomp: module=unk_autoload_0 addr=0x0232a4fc name=CommLink_SetChannel

#pragma thumb on
extern "C" {
extern int Comm_GetState(void);
extern unsigned short G_023bd698[];
void CommLink_SetChannel(unsigned short v)
{
    if (Comm_GetState() == 0 || Comm_GetState() == 1) G_023bd698[0] = v;
}
}

// decomp: module=arm7 addr=0x022c73f0 name=PXI_SendWordByFifo
// flags: -O4,s

#pragma thumb on

typedef union PXIFifoMessage {
    unsigned int raw;
    struct {
        unsigned int tag : 5;
        unsigned int err : 1;
        unsigned int data : 26;
    } e;
} PXIFifoMessage;

extern int PXIi_SetToFifo(unsigned int data);

int PXI_SendWordByFifo(int fifotag, unsigned int data, int err)
{
    PXIFifoMessage msg;

    msg.e.tag = fifotag;
    msg.e.err = err;
    msg.e.data = data;
    return PXIi_SetToFifo(msg.raw);
}

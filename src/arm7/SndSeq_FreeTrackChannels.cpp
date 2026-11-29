//cpp
// decomp: module=arm7 addr=0x022c8dcc name=SndSeq_FreeTrackChannels
// flags: -O4,s -thumb
typedef unsigned char u8;

struct Node {
    u8 _pad[0x50];
    Node* next;
};

extern "C" void SND_FreeExChannel(Node* node);

extern "C" void SndSeq_FreeTrackChannels(void* self)
{
    Node* node = *(Node**)((u8*)self + 0x3c);

    for (; node != 0; node = node->next) {
        SND_FreeExChannel(node);
    }

    *(Node**)((u8*)self + 0x3c) = 0;
}

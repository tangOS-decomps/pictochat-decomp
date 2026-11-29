// decomp: module=unk_autoload_0 addr=0x02337930 name=PushCommand_impl
// verify: python tools/match.py --c src/arm9/PushCommand_impl.cpp --func PushCommand_impl --addr 0x02337930 --size 0x26 --module unk_autoload_0 --version 2.0/sp1
#include "include/nitro/snd/snd.h"

// Fills a fresh node with the five caller words and queues it.

#pragma thumb on
typedef struct Node Node;
struct Node {
    Node *next;
    int a, b, c, d, e;
};
void PushCommand_impl(int a, int b, int c, int d, int e)
{
    Node *n = SND_AllocCommand(1);

    if (n == 0) return;
    n->a = a;
    n->b = b;
    n->c = c;
    n->d = d;
    n->e = e;
    SND_PushCommand(n);
}

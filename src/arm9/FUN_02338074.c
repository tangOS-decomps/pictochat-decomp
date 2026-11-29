// decomp: module=unk_autoload_0 addr=0x02338074 name=FUN_02338074
#pragma thumb on

typedef struct Node {
    struct Node *prev;
    struct Node *next;
} Node;

extern void SNDi_LockMutex(void);
extern void SNDi_UnlockMutex(void);
extern void DC_StoreRange(void *, int);

void FUN_02338074(Node **self)
{
    Node *n;

    SNDi_LockMutex();
    n = self[6];
    while (n != 0) {
        Node *next = n->next;
        n->prev = 0;
        n->next = 0;
        DC_StoreRange(n, 8);
        n = next;
    }
    SNDi_UnlockMutex();
}

//cpp
// decomp: module=unk_autoload_0 addr=0x02337b2c name=SND_PushCommand
// NONMATCHING: identical apart from base-pointer caching: the target keeps the queue base live across the if/else merge, mwcc reloads it from the pool afterwards. This is the base-pointer caching floor already documented in notes/tooling.md. (div=4). Logic verified correct vs ROM; not
// byte-matchable from C at mwccarm 2.0/sp1 (see notes/matching-style.md).
// Counts as decompiled, not matched.

// Appends the node to the singly-linked queue at G_023c1960 with interrupts
// held off.

#pragma thumb on
extern "C" {
typedef struct Node Node;
struct Node {
    Node *next;
};
typedef struct Q {
    char pad[8];
    Node *head;
    Node *tail;
} Q;
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern Q G_023c1960;
void SND_PushCommand(Node *n)
{
    int s = OS_DisableInterrupts();
    Q *q = &G_023c1960;
    Node *tail = q->tail;

    if (tail == 0) q->head = n;
    else tail->next = n;
    q->tail = n;
    n->next = 0;
    OS_RestoreInterrupts(s);
}
}

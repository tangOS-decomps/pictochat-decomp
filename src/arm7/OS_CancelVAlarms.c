// decomp: module=arm7 addr=0x022c6ac4 name=OS_CancelVAlarms
// flags: -O4,s -noThumb

typedef struct Node {
    char pad0[8];
    int owner;          // +0x08
    char pad8[0x0c];
    struct Node *next;  // +0x18
} Node;

typedef struct List {
    char pad0[0x0c];
    Node *head;         // +0x0c
} List;

extern List G_0380520c;

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void OS_Terminate(void);
extern void OS_CancelVAlarm(Node *n);

void OS_CancelVAlarms(int owner)
{
    Node *p;
    Node *next;
    int state;

    state = OS_DisableInterrupts();
    if (owner == 0) {
        OS_Terminate();
    }

    p = G_0380520c.head;
    next = p != 0 ? p->next : 0;
    while (p != 0) {
        if (p->owner == owner) {
            OS_CancelVAlarm(p);
        }
        p = next;
        next = p != 0 ? p->next : 0;
    }

    OS_RestoreInterrupts(state);
}

// decomp: module=unk_autoload_0 addr=0x023323c4 name=CARDi_NotifyEvent
#include "include/nds/types.h"

#ifndef NULL
#define NULL 0
#endif

typedef void (*CARDEventFunction)(void *userdata, u32 event, void *arg);

typedef struct CARDEventListener {
    struct CARDEventListener *next;     // 0x00
    void *userdata;                     // 0x04
    CARDEventFunction callback;         // 0x08
} CARDEventListener;

extern CARDEventListener *G_023c10c0;
#define CARDi_EventListeners G_023c10c0

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

// Tells every registered listener about a card event. A listener may remove
// itself from the list from inside its callback.
void CARDi_NotifyEvent(u32 event, void *arg)
{
    u32 enabled = OS_DisableInterrupts();
    // The ROM holds two pool words for the list head; the literal address
    // produces the second one.
    CARDEventListener **link = (CARDEventListener **)0x023c10c0;
    CARDEventListener *node;

    for (node = CARDi_EventListeners; node != NULL; node = *link) {
        if (node->callback != NULL)
            node->callback(node->userdata, event, arg);
        if (*link == node)
            link = &(*link)->next;
    }
    OS_RestoreInterrupts(enabled);
}

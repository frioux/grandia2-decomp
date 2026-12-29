/* score 615: the address of the priority field is formed differently in the loop. */
#include "common.h"

typedef struct {
    s32 next;
    s32 prev;
    s32 priority;
    s32 unkC[6];
} Layer;

extern u8 dbgWindows[];

#define LAYER(i) (&((Layer *) dbgWindows)[i])

void dbgWindowSetLayer(Layer *w, s32 priority) {
    u32 size = sizeof(Layer);
    u32 id;
    s32 i;
    Layer *n;
    Layer *p;

    id = ((u8 *) w - dbgWindows) / size;
    n = LAYER(w->next);
    p = LAYER(w->prev);
    n->prev = w->prev;
    p->next = w->next;
    i = 0;
    if (w->priority < priority) {
        i = w->next;
    }
    w->priority = priority;
    while (priority >= LAYER(i)->priority) {
        i = LAYER(i)->next;
    }
    w->prev = LAYER(i)->prev;
    LAYER(i)->prev = id;
    w->next = i;
    LAYER(w->prev)->next = id;
}

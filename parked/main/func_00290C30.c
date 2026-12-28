/* score 775: the disc keeps a divide-by-zero check of sizeof(Layer) at the top. */
#include "common.h"

typedef struct {
    s32 next;
    s32 prev;
    s32 priority;
    s32 unkC[6];
} Layer;

extern u8 dbgWindows[];

#define LAYER(i) ((Layer *) (dbgWindows + (i) * size))

void func_00290C30(Layer *w, s32 priority) {
//{
    u32 size = sizeof(Layer);
//|
    s32 size = sizeof(Layer);
//}
    u32 id;
    s32 i;

//{
    Layer *n = LAYER(w->next);
    Layer *p = LAYER(w->prev);
//|
    Layer *n;
    Layer *p;

    n = LAYER(w->next);
    p = LAYER(w->prev);
//}
    n->prev = w->prev;
    id = ((u8 *) w - dbgWindows) / size;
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

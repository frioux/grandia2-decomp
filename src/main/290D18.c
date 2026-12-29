#include "common.h"

typedef struct {
    s32 unk0[3];
    s32 flags;
} W;
extern void dbgWindowSetLayer(W *, s32);

void dbgWindowShow(W *w) {
    dbgWindowSetLayer(w, 4);
    w->flags &= ~1;
}

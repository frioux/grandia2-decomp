#include "common.h"

void dbgWindowHide(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0xC) = (s32) ((*(s32 *)((u8 *)(arg0) + 0xC) | 1) & ~2);
}

typedef struct {
    u8 pad[8];
    void *unk8;
} O;
extern void dbgWindowSetLayer(O *, void *);
void dbgWindowRaise(O *o) {
    dbgWindowSetLayer(o, o->unk8);
}

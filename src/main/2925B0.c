#include "common.h"
/* G: 8 */

typedef struct W {
    s32 type;
    struct O *owner;
    s32 x, y, w, h;
    s32 unk18, unk1C;
    s32 flags;
    s32 action;
    s32 unk28;
    void (*hook)(struct W *);
} W;
struct O {
    s32 unk0[4];
    s32 x, y;
};
extern s16 dbgPointer[];
extern s32 dbgCellWidth, dbgCellHeight;
extern s32 func_002902E8(s32, s32, s32, s32, s32, s32);

void func_002925B0(W *w) {
    if (dbgPointer[2] & 1) {
        return;
    }
    w->flags &= ~0x80;
    if (func_002902E8(w->x, w->y, w->w, w->h, dbgPointer[0] / dbgCellWidth - w->owner->x, dbgPointer[1] / dbgCellHeight - w->owner->y)) {
        if (w->type == 2) {
            w->flags ^= 4;
        }
        if (w->hook != 0) {
            w->hook(w);
        }
    }
    if (w->action == 0) {
        w->flags ^= 2;
    }
}

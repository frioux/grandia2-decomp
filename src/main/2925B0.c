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
extern s16 D_003F9F20[];
extern s32 D_00401924, D_00401928;
extern s32 func_002902E8(s32, s32, s32, s32, s32, s32);

void func_002925B0(W *w) {
    if (D_003F9F20[2] & 1) {
        return;
    }
    w->flags &= ~0x80;
    if (func_002902E8(w->x, w->y, w->w, w->h, D_003F9F20[0] / D_00401924 - w->owner->x, D_003F9F20[1] / D_00401928 - w->owner->y)) {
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

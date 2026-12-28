/* score 20: the disc reads the value and the maximum in the other order. */
#include "common.h"
/* G: 8 */

typedef struct  {
    u8 pad0[0x10];
    s32 x;
    s32 y;
} Owner;
typedef struct  {
    s32 type;
    Owner *owner;
    s32 x;
    s32 y;
    u32 w;
    u32 h;
    u8 pad18[8];
    s32 flags;
    s32 at;
    u8 pad28[0xC];
    s32 min;
    s32 max;
    s32 value;
} Widget;
typedef struct  {
    s16 x;
    s16 y;
    u16 held;
    u16 unk6[4];
} Pad;
extern Pad D_003F9F20;
extern s32 D_00401924;
extern s32 D_00401928;
extern s32 func_002902E8(s32, s32, u32, u32, s32, s32);

void func_002920F8(Widget *w) {
    s32 x = (D_003F9F20.x / D_00401924) - w->owner->x;
    s32 y = (D_003F9F20.y / D_00401928) - w->owner->y;
    f32 num = w->value - w->min;
    f32 at = num / (f32) (w->max - w->min);
    long hit;
    if (w->flags & 0x10) {
        f32 step = at * ((f32) (w->h - 1));
        s32 offset;
        if (step >= 0.0f) {
            offset = (s32) ((at * ((f32) (w->h - 1))) + 0.5f);
        } else {
            offset = (s32) ((at * ((f32) (w->h - 1))) - 0.5f);
        }
        hit = func_002902E8(w->x, w->y + offset, 1, 1, x, y);
    } else {
        f32 step = at * ((f32) (w->w - 1));
        s32 offset;
        if (step >= 0.0f) {
            offset = (s32) ((at * ((f32) (w->w - 1))) + 0.5f);
        } else {
            offset = (s32) ((at * ((f32) (w->w - 1))) - 0.5f);
        }
        hit = func_002902E8(w->x + offset, w->y, 1, 1, x, y);
    }
    if (hit != 0) {
        w->flags = (w->flags ^ 2) | 0x80;
    }
}

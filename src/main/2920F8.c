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
extern Pad dbgPointer;
extern s32 dbgCellWidth;
extern s32 dbgCellHeight;
extern s32 dbgPointInRect(s32, s32, u32, u32, s32, s32);

void dbgSliderPress(Widget *w) {
    s32 x = (dbgPointer.x / dbgCellWidth) - w->owner->x;
    s32 y = (dbgPointer.y / dbgCellHeight) - w->owner->y;
    s32 range = w->max - w->min;
    f32 at = (f32) (w->value - w->min) / (f32) range;
    long hit;
    if (w->flags & 0x10) {
        f32 step = at * ((f32) (w->h - 1));
        s32 offset;
        if (step >= 0.0f) {
            offset = (s32) ((at * ((f32) (w->h - 1))) + 0.5f);
        } else {
            offset = (s32) ((at * ((f32) (w->h - 1))) - 0.5f);
        }
        hit = dbgPointInRect(w->x, w->y + offset, 1, 1, x, y);
    } else {
        f32 step = at * ((f32) (w->w - 1));
        s32 offset;
        if (step >= 0.0f) {
            offset = (s32) ((at * ((f32) (w->w - 1))) + 0.5f);
        } else {
            offset = (s32) ((at * ((f32) (w->w - 1))) - 0.5f);
        }
        hit = dbgPointInRect(w->x + offset, w->y, 1, 1, x, y);
    }
    if (hit != 0) {
        w->flags = (w->flags ^ 2) | 0x80;
    }
}

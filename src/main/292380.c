#include "common.h"

/* G: 8 */

typedef struct {
    u8 pad0[0x10];
    s32 x;
    s32 y;
} Owner;

typedef struct {
    s32 type;
    Owner *owner;
    s32 x;
    s32 y;
    u32 w;
    u32 h;
    u8 pad18[8];
    s32 flags;
    s32 at;
    u8 pad28[0x14];
    s32 value;
} Widget;

typedef struct {
    s16 x;
    s16 y;
    u16 held;
    u16 unk6;
    u16 pressed;
    u16 unkA;
    u16 unkC;
} Pad;

extern Widget D_01142090[];
extern Pad D_003F9F20;
extern s32 D_00401924;
extern s32 D_00401928;
extern s32 D_00401940;
extern s32 func_002902E8(s32, s32, u32, u32, s32, s32);
extern void func_00291EE8(Widget *);

/* Keep the widgets that are being held down up to date. */
void func_00292380(void) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (D_01142090[i].owner != 0 && (D_01142090[i].flags & 0x80)) {
            if (D_01142090[i].type == 5) {
                if (D_003F9F20.held & 1) {
                    func_00291EE8(&D_01142090[i]);
                } else {
                    D_01142090[i].flags = (D_01142090[i].flags & ~0x80) ^ 2;
                }
            } else if (D_01142090[i].type == 6) {
                if (!(D_003F9F20.held & 1)) {
                    D_01142090[i].flags &= ~0x80;
                    break;
                }
                if (func_002902E8(D_01142090[i].x, D_01142090[i].y, D_01142090[i].w, D_01142090[i].h,
                                  D_003F9F20.x / D_00401924 - D_01142090[i].owner->x,
                                  D_003F9F20.y / D_00401928 - D_01142090[i].owner->y) != 0) {
                    s32 at = D_01142090[i].value + D_003F9F20.y / D_00401928 - D_01142090[i].owner->y - D_01142090[i].y;

                    if (D_01142090[i].at != at) {
                        D_01142090[i].at = at;
                        D_00401940 = 0;
                    }
                }
            } else {
                if (func_002902E8(D_01142090[i].x, D_01142090[i].y, D_01142090[i].w, D_01142090[i].h,
                                  D_003F9F20.x / D_00401924 - D_01142090[i].owner->x,
                                  D_003F9F20.y / D_00401928 - D_01142090[i].owner->y) == 0) {
                    D_01142090[i].flags = (D_01142090[i].flags & ~0x80) ^ 2;
                }
            }
        }
    }
    D_00401940++;
}

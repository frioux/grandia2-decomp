#include "common.h"

extern s32 func_00294258(s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_002943A0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    return func_00294258(a, b, c, d, e, f, 1, g);
}

s32 func_002943C0(s32 a, s32 b, s32 c, s32 d) {
    return func_00294258(0, a, b, c, 0, 0, 2, d);
}

typedef struct {
    u8 pad[0x20];
    s32 unk20;
    u8 pad24[8];
    s32 unk2C;
} S;
extern void func_00294100(s32, s32, s32, s32, s32, S *, s32);
void func_00294400(s32 a, S *s, s32 flags) {
    func_00294100(a, 0, 0, s->unk20, 1, s, s->unk2C | flags);
}

typedef struct {
    u8 pad0[0x8];
    s32 *target;
    u8 padC[0x8];
    s32 owner;
    u8 pad18[0x30];
} E;
extern E D_01144090[];
extern void func_00293C10(E *);

void func_00294420(s32 a, s32 b, s32 owner) {
    s32 i;

    for (i = 0x7F; i >= 0; i--) {
        if (D_01144090[i].owner != 0 && D_01144090[i].owner == owner && (*D_01144090[i].target & 0x20)) {
            func_00293C10(&D_01144090[i]);
            break;
        }
    }
}

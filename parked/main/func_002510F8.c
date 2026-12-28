/* score 190: the disc tests the two conditions with conditional moves on other registers. */
#include "common.h"

typedef struct {
    s32 unk0;
    u32 flags;
    u32 pressed;
    s32 unkC;
    u32 repeat;
    s32 unk14;
    u16 unk18;
    u16 unk1A;
    s16 x;
    s16 y;
    s16 unk20;
    s16 unk22;
    u8 pad24[0xC];
    s32 *state;
} Pad;

extern Pad D_002E4EF0;
extern u8 D_002E4ED8;
extern s32 D_002AF388;
extern s32 D_002AF4BC;
extern Pad *D_002E4F24;
extern s32 D_002E4F28;
extern s32 D_002E4F2C;
extern s32 D_002E4F30;
extern u32 D_002E4F34;
extern Pad *func_0025EAD0(u8);
extern void func_0025EE20(void);
extern void func_002515F8(s32);
extern void func_00251378(s16, s16, u32 *, u32 *);

/* Read the pad that is in use, with key repeat on the directions. */
Pad *func_002510F8(Pad *owner) {
    u32 extra[2];
    Pad *pad;
    s32 kind;

    extra[0] = 0;
    extra[1] = 0;
    if (D_002AF388 != 0) {
        pad = func_0025EAD0(D_002E4ED8);
        if ((pad->pressed & 0x60E) == 0x60E) {
            func_0025EE20();
        }
    } else {
        s64 bad;

        pad = func_0025EAD0(D_002E4ED8);
        {
            s32 one = 1;
            u32 missing = (pad->flags & 0xF06FE) ^ 0xF06FE;

            bad = one;
            if (missing == 0) {
                bad = 0;
            }
        }
        if (*pad->state != 1) {
            bad = 1;
        }
        if (!bad) {
            goto run;
        }
    }
    D_002E4EF0.pressed = 0;
    D_002E4EF0.unkC = 0;
    D_002E4EF0.repeat = 0;
    D_002E4EF0.unk14 = 0;
    D_002E4EF0.unk18 = 0;
    D_002E4EF0.unk1A = 0;
    D_002E4EF0.x = 0;
    D_002E4EF0.y = 0;
    D_002E4EF0.unk20 = 0;
    D_002E4EF0.unk22 = 0;
    return &D_002E4EF0;
run:
    func_002515F8(0);
    if (kind == 4) {
        func_002515F8(1);
        return pad;
    }
    D_002E4EF0 = *pad;
    func_00251378(pad->x, pad->y, &extra[0], &extra[1]);
    D_002E4EF0.repeat |= extra[0];
    D_002E4EF0.pressed |= extra[1];
    if (owner != 0) {
        if (D_002E4F24 != owner) {
            D_002E4F30 = D_002E4F28;
            D_002E4F34 = 0;
        }
        if (D_002E4EF0.pressed != 0 && (D_002E4F34 & 0xF0) == (D_002E4EF0.pressed & 0xF0)) {
            if (--D_002E4F30 == 0) {
                D_002E4EF0.repeat = D_002E4F34 & 0xF0;
                D_002E4F30 = D_002E4F2C;
            }
        } else {
            D_002E4F30 = D_002E4F28;
        }
        D_002E4F34 = D_002E4EF0.pressed & 0xF0;
    }
    D_002E4F24 = owner;
    if (D_002AF4BC & 1) {
        u16 t = D_002E4EF0.unk18;

        D_002E4EF0.unk18 = D_002E4EF0.unk1A;
        D_002E4EF0.unk1A = t;
    }
    return &D_002E4EF0;
}

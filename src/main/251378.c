#include "common.h"

extern s32 D_002E4EE8;

void func_00251378(s16 x, s16 y, u32 *trigger, u32 *held) {
    if ((u16)(x + 0x80) >= 0x100) {
        x = 0;
    }
    if ((u16)(y + 0x80) >= 0x100) {
        y = 0;
    }
    if (x > 0x40) {
        *held |= 0x80;
    }
    if (x < -0x40) {
        *held |= 0x40;
    }
    if (y > 0x40) {
        *held |= 0x20;
    }
    if (y < -0x40) {
        *held |= 0x10;
    }
    *trigger = *held & ~D_002E4EE8;
    D_002E4EE8 = *held;
}

extern void *func_0025EAD0();
extern s32 func_0025ED68();
extern s32 func_0025ED78();
extern s32 D_002AF4C0;
extern s32 D_002B35A8;
extern u8 D_002B35B0[];
extern u8 D_002E4ED8[];
extern u8 D_002E4EE0[];

void func_00251428(s32 arg0) {
    s32 spr;
    s32 frame;
    s32 offset;
    u32 i;

    frame = D_002AF4C0;
    offset = frame * 0xC0;
    for (i = 0; i < 8; i++) {
        spr = func_0025ED68(D_002E4EE0[i]);
        if (spr == 1) {
            u8 *p = func_0025EAD0(D_002E4ED8[i >> 1]);
            s32 a = **(s32 **)(p + 0x30);

            if (a == spr && (*(s32 *)(p + 4) & 0xF06FE) == 0xF06FE) {
                if (D_002B35B0[i] == 0) {
                    D_002B35B0[i] = a;
                    func_0025ED78(D_002E4EE0[i], arg0 + offset);
                } else if (D_002B35A8 != frame) {
                    func_0025ED78(D_002E4EE0[i], arg0 + offset);
                }
            }
        } else {
            D_002B35B0[i] = 0;
        }
    }
    D_002B35A8 = frame;
}

extern s32 D_002AF394;
extern u8 D_002E4EE0[];
extern s32 func_0025ED68(s32);
extern s32 func_00251608(s32);

s32 func_00251568(void) {
    s32 i;
    s32 n;

    if (D_002AF394 == 0) {
        return 0;
    }
    n = 0;
    for (i = 0; i < 8; i++) {
        if (func_0025ED68(D_002E4EE0[i]) == 1) {
            n++;
        }
    }
    if (n == 0) {
        return func_00251608(0);
    }
    return 0;
}

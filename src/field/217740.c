#include "common.h"

extern u8 D_0023AF10;
extern s32 (*D_0023AF28[2])(f32 *, f32);
extern void func_002178F0(s32);

typedef struct {
    u8 pad0[8];
    s32 unk8;
    f32 unkC[3];
    f32 unk18;
} S217490;

void func_00217740(S217490 *arg0) {
    if (D_0023AF28[D_0023AF10 & 1](arg0->unkC, arg0->unk18) != 0) {
        func_002178F0(arg0->unk8);
    }
}

typedef struct {
    u8 pad0[0xC];
    u8 unkC[0xC];
    u8 unk18[0xC];
    u8 unk24[0xC];
} S2177A0;

extern s8 D_0023AF1A;
extern u8 D_249418[];
extern void func_00214658(void *);
extern void func_00214698(void *);
extern void func_002146B8(void *);

void func_002177A0(S2177A0 *obj, s32 mask, s32 *args) {
    s32 v[4];
    void *p;
    s32 mode = D_0023AF1A;

    if (mask & 1) {
        p = obj->unkC;
        if (*args++ != 0) {
            (*(void (**)(s32 *, s32))0x1006B0)(v, mode);
            p = v;
        }
        func_00214658(p);
    }
    if (mask & 2) {
        p = obj->unk18;
        if (*args++ != 0) {
            (*(void (**)(s32 *, s32))0x1006A8)(v, mode);
            p = v;
        }
        func_00214698(p);
    }
    if (mask & 0x2000) {
        if (*args++ != 0) {
            (*(void (**)(u8 *, s32))0x1006A4)(D_249418, 0);
            (*(void (**)(u8 *))0x100888)(D_249418);
        } else {
            func_00214698(obj->unk18);
        }
    }
    if (mask & 4) {
        p = obj->unk24;
        if (*args != 0) {
            (*(void (**)(s32 *, s32))0x1006AC)(v, mode);
            p = v;
        }
        func_002146B8(p);
    }
}

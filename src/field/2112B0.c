#include "common.h"

f32 func_002112B0(s32 arg0) {
    return (*(f32 *)&arg0);
}

typedef struct {
    u8 pad0[0x44];
    f32 unk44;
    f32 unk48;
    f32 unk4C;
} S2112C0;

typedef struct {
    u8 pad0[0x24];
    void *model;
} S2112C0Obj;

extern f32 func_002112B0(s32);
extern S2112C0Obj *func_001CEE38(s32);
extern void func_0020F620(void *, f32 *);

void func_002112C0(S2112C0 *out, s32 axis, s32 value) {
    f32 v = func_002112B0(value);
    f32 pos[4];

    if (value == 0x7FFFFFFF) {
        return;
    }
    if (value == 0x7FFFFFFD) {
        func_0020F620(func_001CEE38(0)->model, pos);
        switch (axis) {
        case 0:
            out->unk44 = pos[0];
            break;
        case 1:
            out->unk48 = pos[1] + 180.0f;
            break;
        case 2:
            out->unk4C = pos[2];
            break;
        }
    } else {
        switch (axis) {
        case 0:
            out->unk44 = v;
            break;
        case 1:
            out->unk48 = v;
            break;
        case 2:
            out->unk4C = v;
            break;
        }
    }
}

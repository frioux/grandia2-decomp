#include "common.h"

extern s32 __th_getkeypt_main(s32, s32, s32, s32, f32);
extern s32 D_002E719C;
extern f32 D_002E71A0;

s32 func_00263F60(s32 arg0, s32 arg1, s32 arg2) {
    return __th_getkeypt_main(D_002E719C, arg0, arg1, arg2, D_002E71A0);
}

typedef struct {
    s32 unk0, unk4, unk8, unkC, unk10, unk14;
} S;
extern void __th_MakePolygonPacket(s32, s32, s32, s32, s32);
extern void func_00256780(void);

void func_00263FA0(S *s) {
    if (!(s->unk10 & 0x8000)) {
        __th_MakePolygonPacket(s->unk0, s->unk4, s->unk8, s->unk10, s->unk14);
        s->unk4 = 0;
    } else {
        func_00256780();
        s->unk4 = 0;
    }
}

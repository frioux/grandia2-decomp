#include "common.h"

u16 func_00265C50(f32 x) {
    u16 i = (s32) x;
    u16 temp_new;
    temp_new = (u16) (i << 4);
    return temp_new | ((s32) ((x - i) * 15.0f));
}

typedef struct {
    f32 x, y, z;
} Vec;
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u32 color;
    Vec pos;
} L;
extern s32 D_00845C78;
extern L D_00845C80[];
extern f32 D_002E7538[], D_002E7548[], D_002E7568[];
extern s32 D_002E7558[];
extern f32 D_002E75C0[], D_002E75D0[], D_002E75E0[];
extern Vec D_002E7620[];
extern char D_003FD910[];
extern void func_002A6A80(const char *, s32);
extern u32 __th_get_pkt_rgb_pt(f32, f32, f32);

L *__th_get_gamultilight_pt(s32 n) {
    L *l;

    if (D_00845C78 >= 0x4B0) {
        func_002A6A80(D_003FD910, 0x4B0);
        return D_00845C80;
    }
    l = &D_00845C80[D_00845C78++];
    l->unk0 = D_002E7538[n];
    l->unk4 = D_002E7548[n];
    if (D_002E7558[n + 1] != 0) {
        l->unk8 = D_002E7568[n + 1];
    } else {
        l->unk8 = 0;
    }
    l->color = __th_get_pkt_rgb_pt(D_002E75C0[n + 1], D_002E75D0[n + 1], D_002E75E0[n + 1]);
    l->pos.x = D_002E7620[n].x;
    l->pos.y = D_002E7620[n].y;
    l->pos.z = D_002E7620[n].z;
    return l;
}

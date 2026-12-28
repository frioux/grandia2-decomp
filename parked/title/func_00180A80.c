// Parked: score 1725.
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 x;
    f32 y;
    f32 unk14;
    f32 unk18;
    f32 dx;
    f32 dy;
    s32 frames;
} Moving;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 x;
    f32 y;
    f32 unk14;
    f32 unk18;
} Window;

extern void func_00180640(Window *w);

void func_00180A80(Moving *m) {
    Window w;

    if (m->frames != 0) {
        m->frames--;
        m->x += m->dx;
        m->y += m->dy;
    }
    w = *(Window *)m;
    func_00180640(&w);
}

#include "common.h"
#include "battle.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    s32 state;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 handle;
    Vec points[32];
    s32 unk19C;
    s32 unk1A0;
    void *model;
    void *texture;
    s32 unk1AC;
    u8 unk1B0[0x14];
} Trail;

extern Trail *D_00170938[12];
extern void *func_0010F410(s32 size);
extern void func_0010F570(void *block);
extern void func_00121848(s32 handle);
extern s32 func_001217A0(s32 mask);
extern void func_00121B18(s32 handle, f32 a, f32 b, f32 c, f32 d);
extern void func_00121B68(s32 handle, f32 a, f32 b);

void func_0015E388(s32 slot, s32 command) {
    Trail *trail;
    Vec *point;
    s32 i;

    if (D_00170938[slot] != 0) {
        trail = D_00170938[slot];
        if (command == 1) {
            if (trail->state == command) {
                return;
            }
            func_00121848(trail->handle);
            if (trail->model != 0) {
                mReleaseTexture(trail->texture);
                func_0010F570(trail->model);
                func_0010F570(trail->texture);
                trail->model = 0;
            }
        }
    } else {
        if (command != 1) {
            return;
        }
        trail = D_00170938[slot] = func_0010F410(sizeof(Trail));
    }
    trail->state = command;
    trail->unk8 = 0;
    trail->unk4 = 0;
    if (command == 1) {
        trail->unkC = 0;
        trail->unk14 = 0;
        trail->unk1A0 = 0;
        trail->unk19C = 0;
        trail->handle = func_001217A0((0xFFFF - (command << slot)) | 0x10000);
        func_00121B18(trail->handle, 1.0f, 2.0f, 2.0f, 1.5f);
        func_00121B68(trail->handle, 128.0f, 512.0f);
        point = trail->points;
        for (i = 0; i < 32; i++, point++) {
            point->y = 320.0f;
        }
        trail->model = 0;
        trail->unk1AC = 0;
    }
}

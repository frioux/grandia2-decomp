#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    Vec position;
} Model;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} S227DD8Mover;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 unk20;
    Model *model;
} Actor;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Motion;

extern Actor *func_001CEE38(s32);
extern Actor *func_0020D248(s32);
extern void func_001F3510(Vec *, s32);
extern void FldObjMoveToDirect(Actor *, Vec *, s32, f32);
extern void func_002269D0(Motion *, Vec *);
extern void func_002278F0(Motion *, s32);
extern void func_00227900(Motion *, f32);
extern void func_00227AD0(Motion *, s32, s32);

void func_00227DD8(s32 step) {
    Actor *leader = func_001CEE38(0);
    Actor *actor = func_0020D248(9);
    Motion *motion = (Motion *)actor->model;
    Vec pos;

    if (step == 0) {
        motion->unk18 = 0;
        actor->flags |= 0x40;
        func_00227AD0(motion, 0x1C00, 1);
        func_00227AD0(motion, 0x300, 0);
        func_00227900(motion, 0.0f);
    }
    if (step < 13) {
        actor->unk20 = leader->unk20;
        pos.x = 36.601f;
        pos.y = 133.99f;
        pos.z = -9.122f;
        func_001F3510(&pos, leader->unk20);
        pos.x += leader->model->position.x;
        pos.y += leader->model->position.y;
        pos.z += leader->model->position.z;
        func_002269D0(motion, &pos);
        func_002278F0(motion, 5);
    } else {
        pos.x = 36.601f;
        pos.y = (step - 13) * 18 + 133.99f + 40.0f;
        pos.z = (step - 6) * 30 + -9.122f;
        func_001F3510(&pos, leader->unk20);
        pos.x += leader->model->position.x;
        pos.y += leader->model->position.y;
        pos.z += leader->model->position.z;
        FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
        func_002278F0(motion, 3);
    }
}

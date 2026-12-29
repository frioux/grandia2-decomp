#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} S219120Vec;

typedef struct {
    u8 pad0[8];
    f32 offset[3];
    u8 pad14[0x1E];
    u16 flags;
    u8 pad34[0x48];
    void *matrix;
} S219120Target;

typedef struct {
    u8 pad0[3];
    u8 flags;
    f32 position[3];
    u8 pad10[0x18];
    f32 scale[3];
    u8 pad34[8];
    f32 alpha;
    u8 pad40[4];
    S219120Target *target;
} S219120Source;

typedef struct {
    u16 active;
    u16 pad2;
    f32 position[3];
    u8 pad10[0xC];
    f32 alpha;
    u8 pad20[8];
    f32 scale[3];
    s32 unk34;
    s32 unk38;
} S219120Draw;

extern u8 *gFldLightViewList;
extern u8 *gFldPointLights;
extern s32 gModelLightList;
extern void MtxTransformFull(S219120Vec *, S219120Vec *);
extern void MtxLoad(void *);

void FldPointLightBuildViewList(void) {
    S219120Vec v;
    s32 count;
    s32 i;
    S219120Source *src;
    S219120Draw *draw;
    S219120Source *first;
    u8 *camera;
    S219120Target *target;

    first = (S219120Source *)(gFldPointLights + 0x50);
    count = *(s32 *)gFldPointLights;
    v.x = *(f32 *)(gFldPointLights + 0x60);
    camera = gFldLightViewList;
    v.y = *(f32 *)(gFldPointLights + 0x64);
    v.z = *(f32 *)(gFldPointLights + 0x68);
    v.w = 0.0f;
    MtxTransformFull(&v, &v);
    *(u16 *)(camera + 0x40) = 1;
    draw = (S219120Draw *)(camera + 0x40);
    *(f32 *)(camera + 0x44) = v.x;
    draw->unk38 = 0;
    draw->unk34 = 0;
    *(f32 *)(camera + 0x48) = v.y;
    *(f32 *)(camera + 0x4C) = v.z;
    *(f32 *)(camera + 0x50) = v.x;
    *(f32 *)(camera + 0x54) = v.y;
    *(f32 *)(camera + 0x58) = v.z;
    draw->alpha = first->alpha;
    draw->scale[0] = first->scale[0];
    draw->scale[1] = first->scale[1];
    draw->scale[2] = first->scale[2];
    for (i = 3; i < count; i++) {
        src = &((S219120Source *)(gFldPointLights + 8))[i];
        draw = &((S219120Draw *)(gFldLightViewList + 4))[i];
        if (!(src->flags & 1)) {
            draw->active = 0;
            continue;
        }
        target = src->target;
        if (target == 0) {
            v.x = src->position[0];
            v.y = src->position[1];
            v.z = src->position[2];
            v.w = 1.0f;
            MtxTransformFull(&v, &v);
        } else {
            if (src->flags & 2) {
                v.x = src->position[0];
                v.y = src->position[1];
                v.z = src->position[2];
                v.w = 1.0f;
                (*(void (**)(void))njPushMatrixExSlot)();
                MtxLoad(src->target);
                MtxTransformFull(&v, &v);
                njPopMatrixEx();
            } else if (target->flags & 0x80) {
                (*(void (**)(void))njPushMatrixExSlot)();
                MtxLoad(target->matrix);
                v.x = src->position[0] + target->offset[0];
                v.y = src->position[1] + target->offset[1];
                v.z = src->position[2] + target->offset[2];
                v.w = 1.0f;
                MtxTransformFull(&v, &v);
                njPopMatrixEx();
            } else {
                v.x = src->position[0] + target->offset[0];
                v.y = src->position[1] + target->offset[1];
                v.z = src->position[2] + target->offset[2];
                v.w = 1.0f;
                MtxTransformFull(&v, &v);
            }
        }
        draw->active = 1;
        draw->position[0] = v.x;
        draw->unk38 = 0;
        draw->unk34 = 0;
        draw->position[1] = v.y;
        draw->position[2] = v.z;
        draw->alpha = src->alpha;
        draw->scale[0] = src->scale[0];
        draw->scale[1] = src->scale[1];
        draw->scale[2] = src->scale[2];
    }
    gModelLightList = 0;
}

#include "common.h"
#pragma cc 991111-01
#include "ninja.h"
#include "slots.h"

typedef struct {
    s32 *data;
    s32 unk4;
    u16 flags;
    u16 info;
} CnkMotion;

typedef struct {
    NJS_VECTOR position;
    s32 angle[3];
} JointPose;

typedef struct {
    u8 pad0[0xC];
    NJS_VECTOR pos;
    s32 ang[3];
    u8 pad24[0x20];
} Joint;

typedef struct {
    u8 pad0[0x2C];
    Joint *joints;
} ChrModel;

extern s8 gModelMotionInterp;
extern f32 gChrPartQuat[4];
extern CnkMotion *ChrModelGetMotion(ChrModel *, s32);
#define fabsf __builtin_fabsf
#define NJM_RAD_TO_ANG(n) ((n) * 65536.0 / (2.0 * 3.141592))

s32 ChrModelGetPartXform(ChrModel *model, s32 joint, s32 id, JointPose *pose, f32 frame) {
    CnkMotion *motion;
    s32 *data;
    Joint *node;
    s32 *angle;
    s32 i;
    s32 count;
    s32 flags;
    f32 length;
    f32 x;
    f32 y;
    f32 z;

    motion = ChrModelGetMotion(model, id);
    if (motion == NULL) {
        return 0;
    }
    node = model->joints;
    (*(void (**)(CnkMotion *, f32)) njSetCnkMotionSlot)(motion, frame);
    angle = pose->angle;
    count = motion->info & 0xF;
    data = motion->data;
    flags = motion->flags;
    gModelMotionInterp = (motion->info >> 6) & 3;
    for (i = 0; i != joint; i++) {
        node++;
        data += count * 2;
        njCnkNextMotionNode();
    }
    if (flags & 1) {
        if (*data++ != 0) {
            njGetCnkMotionPosition(pose, gModelMotionInterp);
        } else {
            pose->position.x = node->pos.x;
            pose->position.y = node->pos.y;
            pose->position.z = node->pos.z;
        }
    }
    if (flags & 2) {
        if (*data++ != 0) {
            njGetCnkMotionRotate(angle, gModelMotionInterp);
        } else {
            *angle++ = node->ang[0];
            *angle++ = node->ang[1];
            *angle = node->ang[2];
            angle -= 2;
        }
    }
    if (flags & 0x2000) {
        if (*data != 0) {
            (*(void (**)(f32 *, s32)) njGetCnkMotionQuaternionSlot)(gChrPartQuat, 0);
            length = acosf(gChrPartQuat[0]);
            x = gChrPartQuat[1] / sinf(length);
            y = gChrPartQuat[2] / sinf(length);
            z = gChrPartQuat[3] / sinf(length);
            length += length;
            do {
                if (fabsf(x) >= 0.99f) {
                    if (x < 0.0f) {
                        length = -length;
                    }
                    *angle++ = NJM_RAD_TO_ANG(length);
                    angle[0] = 0;
                    angle[1] = 0;
                    break;
                }
                if (fabsf(y) >= 0.99f) {
                    if (y < 0.0f) {
                        length = -length;
                    }
                    *angle++ = 0;
                    angle[0] = NJM_RAD_TO_ANG(length);
                    angle[1] = 0;
                    break;
                }
                if (fabsf(z) >= 0.99f) {
                    if (z < 0.0f) {
                        length = -length;
                    }
                    *angle++ = 0;
                    *angle++ = 0;
                    *angle = NJM_RAD_TO_ANG(length);
                    break;
                }
                *angle++ = 0;
                angle[0] = 0;
                angle[1] = 0;
            } while (0);
        } else {
            *angle++ = node->ang[0];
            angle[0] = node->ang[1];
            angle[1] = node->ang[2];
        }
    }
    return 0;
}

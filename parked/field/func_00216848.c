/* score 1460 - axis angle conversion branches and doubles placement */
#pragma cc 991111-01
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 *data;
    s32 unk4;
    u16 flags;
    u16 info;
} S216848Motion;
typedef struct  {
    u8 pad0[0xC];
    f32 position[3];
    s32 angle[3];
} S216848Joint;
typedef struct  {
    u8 pad0[0x2C];
    S216848Joint *joints;
} S216848Obj;
extern s8 gModelMotionInterp;
extern f32 D_249418[];
extern S216848Motion *ChrModelGetMotion(S216848Obj *, s32);

s32 ChrModelGetPartXform(S216848Obj *obj, s32 joint, s32 id, s32 *out, f32 frame) {
    S216848Motion *motion;
    s32 *data;
    u8 *entry;
    s32 *angle;
    f32 *position;
    s32 i;
    s32 count;
    u16 flags;
    f32 length;
    f32 x;
    f32 y;
    f32 z;
    f32 yaw;
    motion = ChrModelGetMotion(obj, id);
    if (motion != 0) {
        (*((void (**)(S216848Motion *, f32)) njSetCnkMotionSlot))(motion, frame);
        entry = (u8 *) obj->joints;
        do {
            angle = out + 3;
        }
        while (0);
        flags = motion->flags;
        count = motion->info & 0xF;
        data = motion->data;
        gModelMotionInterp = (motion->info >> 6) & 3;
        for (i = 0; i != joint; i++) {
            entry += 0x44;
            data = (s32 *) (((u8 *) data) + (count * 8));
            njCnkNextMotionNode();
        }
        if (flags & 1) {
            if ((*(data++)) != 0) {
                njGetCnkMotionPosition(out, gModelMotionInterp);
            } else {
                ((f32 *) out)[0] = ((S216848Joint *) entry)->position[0];
                ((f32 *) out)[1] = ((S216848Joint *) entry)->position[1];
                ((f32 *) out)[2] = ((S216848Joint *) entry)->position[2];
            }
        }
        if (flags & 2) {
            if ((*(data++)) != 0) {
                njGetCnkMotionRotate(angle, gModelMotionInterp);
            } else {
                *(angle++) = ((S216848Joint *) entry)->angle[0];
                *(angle++) = ((S216848Joint *) entry)->angle[1];
                *angle = ((S216848Joint *) entry)->angle[2];
                angle -= 2;
            }
        }
        if (flags & 0x2000) {
            if ((*data) != 0) {
                (*((void (**)(f32 *, s32)) njGetCnkMotionQuaternionSlot))(D_249418, 0);
                length = acosf(D_249418[0]);
                x = D_249418[1] / sinf(length);
                y = D_249418[2] / sinf(length);
                yaw = length + length;
                z = D_249418[3] / sinf(length);
                do {
                }
                while (0);
                if (0.99f <= __builtin_fabsf(x)) {
                    goto pure_x;
                } else
                    if (0.99f <= __builtin_fabsf(y)) {
                    if (y < 0.0f) {
                        yaw = -yaw;
                    }
                    *(angle++) = 0;
                    *(angle++) = (yaw * 65536.0) / 360.0;
                    *angle = 0;
                } else
                    if (0.99f <= __builtin_fabsf(z)) {
                    if (z < 0.0f) {
                        yaw = -yaw;
                    }
                    *(angle++) = 0;
                    *(angle++) = 0;
                    *angle = (yaw * 65536.0) / 360.0;
                } else {
                    angle++;
                    angle[1] = 0;
                    angle[0] = 0;
                }
                return 0;
                pure_x:
                if (x < 0.0f) {
                    yaw = -yaw;
                }
                *(angle++) = (yaw * 65536.0) / 360.0;
                angle[1] = 0;
                angle[0] = 0;
            } else {
                *(angle++) = ((S216848Joint *) entry)->angle[0];
                *(angle++) = ((S216848Joint *) entry)->angle[1];
                *angle = ((S216848Joint *) entry)->angle[2];
            }
        }
        return 0;
    }
    return 0;
}

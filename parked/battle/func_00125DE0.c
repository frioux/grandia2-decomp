#include "common.h"
#include "battle.h"
//{
#pragma cc 991111-01

/* Parked: score 2075. When the angles are stored among the loads of the pose. */
//|

//}

typedef struct {
    s32 unk0;
    s32 frames;                 /* +0x4 */
} Clip00125DE0;

typedef struct {
    s32 model;                  /* +0x0 */
    Clip00125DE0 *clip;         /* +0x4 */
    f32 speed;                  /* +0x8 */
    f32 frame;                  /* +0xC */
    Vec3f offset;               /* +0x10 */
    f32 height;                 /* +0x1C */
    f32 distance;               /* +0x20 */
    s32 pitch;                  /* +0x24 */
    s32 yaw;                    /* +0x28 */
    s32 roll;                   /* +0x2C */
    s32 mode;                   /* +0x30 */
} Follow00125DE0;

typedef struct {
    Vec3f pos;                  /* +0x0 */
    Vec3f dir;                  /* +0xC */
    s32 roll;                   /* +0x18 */
} Pose00125DE0;

typedef struct {
    u8 pad0[0x34];
    Vec3f look;                 /* +0x34 */
    Vec3f target;               /* +0x40 */
    s32 pitch;                  /* +0x4C */
    s32 yaw;                    /* +0x50 */
    s32 roll;                   /* +0x54 */
    f32 distance;               /* +0x58 */
} Shot00125DE0;

typedef struct {
    s32 kind;                   /* +0x0 */
    u8 pad4[0x3C];
    f32 scale;                  /* +0x40 */
} View00125DE0;

extern Follow00125DE0 D_00165778;
extern View00125DE0 D_001656E8_ asm("D_001656E8");
extern f32 fabsf(f32);

//{
#define POSE (*(Pose00125DE0 **) 0x1020A4)
//|
#define POSE ((Pose00125DE0 *) *(s32 *) 0x1020A4)
//|
#define POSE (*(Pose00125DE0 *volatile *) 0x1020A4)
//}
#define SQRT (*(f32 (**)(f32)) 0x100A4C)
#define ASIN (*(f32 (**)(f32)) 0x101904)
#define ATAN2 (*(f32 (**)(f32, f32)) 0x10190C)
#define COS (*(f32 (**)(s32)) 0x100A44)
#define SIN (*(f32 (**)(s32)) 0x100598)
#define LENGTH (*(f32 (**)(Vec3f *, Vec3f *)) 0x1005C4)
#define ANGLE(x) ((s32) ((x) * 65536.0 / 6.283184))

void func_00125DE0(Shot00125DE0 *shot) {
    Vec3f zero;
    Vec3f pos;
    Vec3f at;
    f32 reach;
    f32 c;
    s32 around;

    if (D_00165778.frame >= (f32) (u32) (D_00165778.clip->frames - 1)) {
        D_00165778.frame = (u32) (D_00165778.clip->frames - 1);
    }
    (*(void (**)(s32, Clip00125DE0 *, f32)) 0x100434)(D_00165778.model, D_00165778.clip, D_00165778.frame);
    if (D_00165778.mode == 0) {
        D_001656E8_.kind = 0x1000;
        shot->target.y = POSE->pos.y;
        shot->target.y += D_00165778.height * -POSE->dir.y + D_00165778.offset.y;
        shot->pitch = ANGLE(ASIN(-POSE->dir.y));
        shot->roll = (POSE->roll + D_00165778.roll) & 0xFFFF;
        reach = SQRT(POSE->pos.x * POSE->pos.x + POSE->pos.z * POSE->pos.z);
        around = ANGLE(ATAN2(POSE->pos.x, POSE->pos.z)) + D_00165778.yaw + 0x8000;
        reach += D_00165778.height * SQRT(1.0f - POSE->dir.y * POSE->dir.y);
        shot->target.x = COS(around) * reach + D_00165778.offset.x;
        shot->target.z = SIN(around) * reach + D_00165778.offset.z;
        shot->yaw = (ANGLE(ATAN2(POSE->dir.x, POSE->dir.z)) + D_00165778.yaw + 0x8000) & 0xFFFF;
        c = fabsf(COS(shot->pitch));
        if (c < 0.01f) {
            shot->distance = shot->target.y / D_001656E8_.scale;
        } else {
            shot->distance = reach / c / D_001656E8_.scale;
        }
    } else if (D_00165778.mode == 1) {
        D_001656E8_.kind = 0;
        shot->pitch = (ANGLE(ASIN(-POSE->dir.y)) + D_00165778.pitch) & 0xFFFF;
        shot->yaw = (ANGLE(ATAN2(-POSE->dir.x, -POSE->dir.z)) + D_00165778.yaw) & 0xFFFF;
        shot->roll = (POSE->roll + D_00165778.roll) & 0xFFFF;
        if (D_00165778.distance > 0.0f) {
            reach = D_00165778.distance;
        } else {
            zero.x = zero.y = zero.z = 0.0f;
            pos.x = POSE->pos.x;
            pos.y = POSE->pos.y;
            pos.z = POSE->pos.z;
            reach = LENGTH(&zero, &pos);
        }
        {
            at.x = POSE->pos.x + reach * POSE->dir.x;
            at.y = POSE->pos.y + reach * POSE->dir.y;
            at.z = POSE->pos.z + reach * POSE->dir.z;
            (*(void (**)(void)) 0x10087C)();
            (*(void (**)(s32)) 0x100A98)(0);
            (*(void (**)(s32, s32)) 0x100924)(0, shot->yaw);
            (*(void (**)(s32, Vec3f *, Vec3f *)) 0x100414)(0, &at, &shot->look);
            (*(void (**)(void)) 0x10080C)();
        }
        shot->look.x += D_00165778.offset.x;
        shot->look.y += D_00165778.offset.y;
        shot->look.z += D_00165778.offset.z;
        shot->distance = reach / D_001656E8_.scale + D_00165778.height;
    } else {
        D_001656E8_.kind = 0x1000;
        shot->target.x = POSE->pos.x + D_00165778.offset.x;
        shot->target.y = POSE->pos.y + D_00165778.offset.y;
        shot->target.z = POSE->pos.z + D_00165778.offset.z;
        shot->pitch = (ANGLE(ASIN(POSE->dir.y)) + D_00165778.pitch) & 0xFFFF;
        shot->yaw = (ANGLE(ATAN2(POSE->dir.x, POSE->dir.z)) + D_00165778.yaw) & 0xFFFF;
        shot->roll = (POSE->roll + D_00165778.roll) & 0xFFFF;
        if (D_00165778.distance > 0.0f) {
            shot->distance = D_00165778.distance;
        } else {
            zero.x = zero.y = zero.z = 0.0f;
            pos.x = POSE->pos.x;
            pos.y = POSE->pos.y;
            pos.z = POSE->pos.z;
            shot->distance = LENGTH(&zero, &pos);
        }
    }
    D_00165778.frame += D_00165778.speed;
}

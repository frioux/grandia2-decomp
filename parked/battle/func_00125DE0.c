#include "common.h"
#include "battle.h"
#include "slots.h"
#pragma cc 991111-01

/* Parked: score 2075. When the angles are stored among the loads of the pose. */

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

extern Follow00125DE0 btlCamMotion;
extern View00125DE0 D_001656E8_ asm("btlCameraShot");
extern f32 fabsf(f32);

#define POSE (*(Pose00125DE0 **) 0x1020A4)
#define LENGTH (*(f32 (**)(Vec3f *, Vec3f *))njDistanceP2PSlot)
#define ANGLE(x) ((s32) ((x) * 65536.0 / 6.283184))

void BtlCamProcMotion(Shot00125DE0 *shot) {
    Vec3f zero;
    Vec3f pos;
    Vec3f at;
    f32 reach;
    f32 c;
    s32 around;

    if (btlCamMotion.frame >= (f32) (u32) (btlCamMotion.clip->frames - 1)) {
        btlCamMotion.frame = (u32) (btlCamMotion.clip->frames - 1);
    }
    (*(void (**)(s32, Clip00125DE0 *, f32))func_00256EC0_2Slot)(btlCamMotion.model, btlCamMotion.clip, btlCamMotion.frame);
    if (btlCamMotion.mode == 0) {
        D_001656E8_.kind = 0x1000;
        shot->target.y = POSE->pos.y;
        shot->target.y += btlCamMotion.height * -POSE->dir.y + btlCamMotion.offset.y;
        shot->pitch = ANGLE(acosf(-POSE->dir.y));
        shot->roll = (POSE->roll + btlCamMotion.roll) & 0xFFFF;
        reach = njSqrt(POSE->pos.x * POSE->pos.x + POSE->pos.z * POSE->pos.z);
        around = ANGLE(atan2f(POSE->pos.x, POSE->pos.z)) + btlCamMotion.yaw + 0x8000;
        reach += btlCamMotion.height * njSqrt(1.0f - POSE->dir.y * POSE->dir.y);
        shot->target.x = njSin(around) * reach + btlCamMotion.offset.x;
        shot->target.z = njCos(around) * reach + btlCamMotion.offset.z;
        shot->yaw = (ANGLE(atan2f(POSE->dir.x, POSE->dir.z)) + btlCamMotion.yaw + 0x8000) & 0xFFFF;
        c = fabsf(njSin(shot->pitch));
        if (c < 0.01f) {
            shot->distance = shot->target.y / D_001656E8_.scale;
        } else {
            shot->distance = reach / c / D_001656E8_.scale;
        }
    } else if (btlCamMotion.mode == 1) {
        D_001656E8_.kind = 0;
        shot->pitch = (ANGLE(acosf(-POSE->dir.y)) + btlCamMotion.pitch) & 0xFFFF;
        shot->yaw = (ANGLE(atan2f(-POSE->dir.x, -POSE->dir.z)) + btlCamMotion.yaw) & 0xFFFF;
        shot->roll = (POSE->roll + btlCamMotion.roll) & 0xFFFF;
        if (btlCamMotion.distance > 0.0f) {
            reach = btlCamMotion.distance;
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
            ((s32 (*)(void))*(s32 *)njPushMatrixExSlot)();
            njUnitMatrix(0);
            (*(void (**)(s32, s32))njRotateYSlot)(0, shot->yaw);
            (*(void (**)(s32, Vec3f *, Vec3f *))njCalcPointSlot)(0, &at, &shot->look);
            njPopMatrixEx();
        }
        shot->look.x += btlCamMotion.offset.x;
        shot->look.y += btlCamMotion.offset.y;
        shot->look.z += btlCamMotion.offset.z;
        shot->distance = reach / D_001656E8_.scale + btlCamMotion.height;
    } else {
        D_001656E8_.kind = 0x1000;
        shot->target.x = POSE->pos.x + btlCamMotion.offset.x;
        shot->target.y = POSE->pos.y + btlCamMotion.offset.y;
        shot->target.z = POSE->pos.z + btlCamMotion.offset.z;
        shot->pitch = (ANGLE(acosf(POSE->dir.y)) + btlCamMotion.pitch) & 0xFFFF;
        shot->yaw = (ANGLE(atan2f(POSE->dir.x, POSE->dir.z)) + btlCamMotion.yaw) & 0xFFFF;
        shot->roll = (POSE->roll + btlCamMotion.roll) & 0xFFFF;
        if (btlCamMotion.distance > 0.0f) {
            shot->distance = btlCamMotion.distance;
        } else {
            zero.x = zero.y = zero.z = 0.0f;
            pos.x = POSE->pos.x;
            pos.y = POSE->pos.y;
            pos.z = POSE->pos.z;
            shot->distance = LENGTH(&zero, &pos);
        }
    }
    btlCamMotion.frame += btlCamMotion.speed;
}

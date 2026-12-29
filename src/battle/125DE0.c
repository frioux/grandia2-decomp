#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"
#pragma cc 991111-01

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

extern Follow00125DE0 btlCamMotion;
extern f32 fabsf(f32);

#define POSE (*(Pose00125DE0 **) 0x1020A4)
#define SQRT ((f32 (*)(f32))*(s32 *)njSqrtSlot)
#define ACOS ((f32 (*)(f32))*(s32 *)acosfSlot)
#define ATAN2 ((f32 (*)(f32, f32))*(s32 *)atan2fSlot)
#define SIN ((f32 (*)(s32))*(s32 *)njSinSlot)
#define COS ((f32 (*)(s32))*(s32 *)njCosSlot)
#define LENGTH ((f32 (*)(Vec3f *, Vec3f *))*(s32 *)njDistanceP2PSlot)
#define ANGLE(x) ((s32) ((x) * 65536.0 / 6.283184))

/* Moves the battle's camera along its motion: the pose of the current frame, turned and shifted by btlCamMotion. */
void BtlCamProcMotion(BattleCamera *shot) {
    Vec3f zero;
    Vec3f pos;
    Vec3f at;
    f32 reach;
    f32 c;
    s32 around;

    if (btlCamMotion.frame >= (f32) (u32) (btlCamMotion.clip->frames - 1)) {
        btlCamMotion.frame = (u32) (btlCamMotion.clip->frames - 1);
    }
    ((void (*)(s32, Clip00125DE0 *, f32))*(s32 *)func_00256EC0_2Slot)(btlCamMotion.model, btlCamMotion.clip, btlCamMotion.frame);
    if (btlCamMotion.mode == 0) {
        btlCameraShot.kind = 0x1000;
        shot->offset.y = POSE->pos.y;
        shot->offset.y += btlCamMotion.height * -POSE->dir.y + btlCamMotion.offset.y;
        shot->pitch = ANGLE(ACOS(-POSE->dir.y));
        shot->roll = (POSE->roll + btlCamMotion.roll) & 0xFFFF;
        reach = SQRT(POSE->pos.x * POSE->pos.x + POSE->pos.z * POSE->pos.z);
        around = ANGLE(ATAN2(POSE->pos.x, POSE->pos.z)) + btlCamMotion.yaw + 0x8000;
        reach += btlCamMotion.height * SQRT(1.0f - POSE->dir.y * POSE->dir.y);
        shot->offset.x = SIN(around) * reach + btlCamMotion.offset.x;
        shot->offset.z = COS(around) * reach + btlCamMotion.offset.z;
        shot->yaw = (ANGLE(ATAN2(POSE->dir.x, POSE->dir.z)) + btlCamMotion.yaw + 0x8000) & 0xFFFF;
        c = fabsf(SIN(shot->pitch));
        if (c < 0.01f) {
            shot->distance = shot->offset.y / btlCameraShot.unk40;
        } else {
            shot->distance = reach / c / btlCameraShot.unk40;
        }
    } else if (btlCamMotion.mode == 1) {
        btlCameraShot.kind = 0;
        shot->pitch = (ANGLE(ACOS(-POSE->dir.y)) + btlCamMotion.pitch) & 0xFFFF;
        shot->yaw = (ANGLE(ATAN2(-POSE->dir.x, -POSE->dir.z)) + btlCamMotion.yaw) & 0xFFFF;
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
            ((void (*)(s32, s32))*(s32 *)njRotateYSlot)(0, shot->yaw);
            ((void (*)(s32, Vec3f *, Vec3f *))*(s32 *)njCalcPointSlot)(0, &at, (Vec3f *) &shot->x);
            ((s32 (*)(void))*(s32 *)njPopMatrixExSlot)();
        }
        shot->x += btlCamMotion.offset.x;
        shot->y += btlCamMotion.offset.y;
        shot->z += btlCamMotion.offset.z;
        shot->distance = reach / btlCameraShot.unk40 + btlCamMotion.height;
    } else {
        btlCameraShot.kind = 0x1000;
        shot->offset.x = POSE->pos.x + btlCamMotion.offset.x;
        shot->offset.y = POSE->pos.y + btlCamMotion.offset.y;
        shot->offset.z = POSE->pos.z + btlCamMotion.offset.z;
        shot->pitch = (ANGLE(ACOS(POSE->dir.y)) + btlCamMotion.pitch) & 0xFFFF;
        shot->yaw = (ANGLE(ATAN2(POSE->dir.x, POSE->dir.z)) + btlCamMotion.yaw) & 0xFFFF;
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

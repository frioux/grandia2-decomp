#include "common.h"
#pragma cc 991111-01
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct {
    u8 unk0[8];
    s32 time;
} Clip;
typedef struct {
    u8 unk0[0x38];
    f32 frame;
    u8 unk3C[0x44];
    Vec position;
    u8 unk8C[0x1C];
    s32 angle;
    u8 unkAC[0x6C];
    Clip *clip;
} Actor;
typedef struct {
    u8 unk0[8];
    s32 done;
    Actor *actor;
} Track;
typedef struct {
    u8 unk0[0xC];
    Vec from;
    u8 unk18[0xC];
    s32 distance;
    s32 pitch;
    s32 turn;
    f32 zoom;
    Vec target;
    u8 unk40[0xC];
    s32 height;
    s32 lean;
    s32 roll;
    f32 size;
} View;
#define Sin ((f32 (*)(s32)) * (s32 *)njSinSlot)
#define Cos ((f32 (*)(s32)) * (s32 *)njCosSlot)

extern s32 btlCameraFacingYaw;

void BtlCamProcCircleBehind(View *view, Track *track) {
    Vec spot;
    f32 t;
    f32 ease;
    f32 rest;
    f32 wave;
    f32 length;
    f32 blend;
    if (track->done == 0) {
        spot = track->actor->position;
        spot.x += Sin(track->actor->angle) * 10.0f;
        spot.z += Cos(track->actor->angle) * 10.0f;
        t = track->actor->frame < track->actor->clip->time ? track->actor->frame / track->actor->clip->time : 1.0f;
        ease = Sin((s32)(t * 16384.0f));
        rest = 1.0f - ease;
        length = njSqrt(spot.x * spot.x + spot.z * spot.z) * 0.002f * 2048.0f;
        view->height = (s32)(15872.0f - length) * ease + view->distance * rest;
        if (view->turn < 0x8000) {
            view->roll = ease * 0.0f + view->turn * rest;
        } else {
            view->roll = ease * 65536.0f + view->turn * rest;
        }
        rest = rest * (rest * rest);
        ease = 1.0f - rest;
        view->target.x = spot.x * ease + view->from.x * rest;
        view->target.y = 100.0f * ease + view->from.y * rest;
        view->target.z = spot.z * ease + view->from.z * rest;
        wave = Cos((s32)(t * 16384.0f));
        blend = 1.0f - wave;
        view->size = 320.0f * blend + view->zoom * wave;
        wave = (Cos((s32)(t * 24576.0f)) + Cos(0x2000)) / (Cos(0x2000) + 1.0f);
        blend = 1.0f - wave;
        if (btlCameraFacingYaw & 1) {
            view->lean = view->pitch + (((btlCameraFacingYaw - view->pitch) & 0xFFFF) * blend);
        } else {
            view->lean = view->pitch - (((view->pitch - btlCameraFacingYaw) & 0xFFFF) * blend);
        }
        if (t >= 1.0f) {
            track->done++;
        }
    } else if (btlCameraFacingYaw & 1) {
        view->lean += 8;
    } else {
        view->lean -= 8;
    }
}

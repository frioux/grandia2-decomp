/* Parked: score 216. Track that flies the view round behind an actor; float register choice differs. */
#include "common.h"
#pragma cc 991111-01

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    u8 unk0[8];
    s32 time;
} Clip;
typedef struct  {
    u8 unk0[0x38];
    f32 frame;
    u8 unk3C[0x44];
    Vec position;
    u8 unk8C[0x1C];
    s32 angle;
    u8 unkAC[0x6C];
    Clip *clip;
} Actor;
typedef struct  {
    u8 unk0[8];
    s32 done;
    Actor *actor;
} Track;
typedef struct  {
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
extern s32 btlCameraFacingYaw;

void BtlCamProcCircleBehind(View *view, Track *track) {
    Vec spot;
    Actor *actor;
    f32 t;
    f32 ease;
    f32 rest;
    f32 wave;
    f32 length;
    f32 blend;
    f32 weight;
    if (track->done == 0) {
        t = 1.0f;
        spot = track->actor->position;
        spot.x += ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(track->actor->angle) * 10.0f;
        spot.z += ((f32 (*)(s32)) (*((s32 *) 0x100598)))(track->actor->angle) * 10.0f;
        if (track->actor->frame < track->actor->clip->time) {
            t = track->actor->frame / track->actor->clip->time;
        }
        do {
        }
        while (0);
        ease = ((f32 (*)(s32)) (*((s32 *) 0x100A44)))((s32) (t * 16384.0f));
        rest = 1.0f - ease;
        weight = spot.z;
        length = (((f32 (*)(f32)) (*((s32 *) 0x100A4C)))((spot.z * weight) + (spot.x * spot.x)) * 0.002f) * 2048.0f;
        view->height = (((s32) (15872.0f - length)) * ease) + (view->distance * rest);
        if (view->turn <= 0x7FFF) {
            view->roll = (ease * 0.0f) + (view->turn * rest);
        } else {
            view->roll = (ease * 65536.0f) + (view->turn * rest);
        }
        weight = rest * (rest * rest);
        blend = 1.0f - weight;
        view->target.x = (spot.x * blend) + (view->from.x * weight);
        view->target.y = (blend * 100.0f) + (view->from.y * weight);
        view->target.z = (spot.z * blend) + (view->from.z * weight);
        wave = ((f32 (*)(s32)) (*((s32 *) 0x100598)))((s32) (t * 16384.0f));
        blend = 1.0f - wave;
        view->size = (blend * 320.0f) + (view->zoom * wave);
        wave = 1.0f - ((((f32 (*)(s32)) (*((s32 *) 0x100598)))((s32) (t * 24576.0f)) + ((f32 (*)(s32)) (*((s32 *) 0x100598)))(0x2000)) / (((f32 (*)(s32)) (*((s32 *) 0x100598)))(0x2000) + 1.0f));
        if (btlCameraFacingYaw & 1) {
            view->lean = view->pitch + (((btlCameraFacingYaw - view->pitch) & 0xFFFF) * wave);
        } else {
            do {
            }
            while (0);
            view->lean = view->pitch - (((view->pitch - btlCameraFacingYaw) & 0xFFFF) * wave);
        }
        if (t >= 1.0f) {
            track->done++;
        }
    } else
        if (btlCameraFacingYaw & 1) {
        view->lean += 8;
    } else {
        view->lean -= 8;
    }
}

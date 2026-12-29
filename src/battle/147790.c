#include "common.h"
#include "slots.h"
#pragma cc 991111-01

#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct {
    u8 pad[0x34];
    f32 x;
    f32 y;
    f32 z;
    u8 pad40[0xC];
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    u8 pad5C[0x18];
    s32 swing;
    u8 pad78[8];
    f32 base;
} CameraView;

typedef struct {
    s32 unk0;
    s32 timer;
    s32 state;
} CameraShot;

typedef struct {
    u8 pad0[0x70];
    f32 height;
    u8 pad74[0x34];
    s32 facing;
    u8 padAC[0x254 - 0xAC];
} BattleUnit;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern BattleUnit btlUnits[];
extern Vec3f *UnitPartPosition(s32, s32);

extern void CameraStart();

void BtlStartCamForestall(CameraView *view, CameraShot *shot) {
    f32 t;

    switch (shot->state) {
    case 0:
        view->pitch = 0x3D80;
        view->yaw = 0x1900;
        view->roll = 0;
        view->distance = 1000.0f;
        view->x = 333.0f;
        view->y = 170.0f;
        view->z = -113.0f;
        shot->state++;
        shot->timer = 0;
    case 1:
        t = (f32)shot->timer;
        shot->timer++;
        view->x = t * -5.1041665f + 333.0f;
        view->z = t * 4.3125f - 113.0f;
        if (shot->timer >= 0x60) {
            shot->timer = 0;
            shot->state++;
        }
        break;
    case 2:
        if (shot->timer >= 0x18) {
            view->x -= -3.925f;
            view->z -= 7.525f;
        }
        t = njCos(shot->timer << 9);
        //P
        view->distance += 6.25f;
        view->yaw = -(t * 17280.0f) + 23680.0f;
        view->pitch -= 22.0f;
        //E
        if (++shot->timer >= 0x40) {
            CameraStart(1, 0x40, 0, 0);
        }
        break;
    }
}

void BtlSpecialIntroCamLookUp(CameraView *view, CameraShot *shot) {
    switch (shot->state) {
    case 0: {
        Vec3f *at;
        s32 facing;
        f32 y;
        u16 low;

        view->base = btlUnits[4].height * 1.5f + 100.0f;
        at = UnitPartPosition(4, 1);
        view->x = at->x;
        y = at->y;
        view->y = y;
        view->z = at->z;
        if (y < view->base) {
            view->swing = SLOT(f32 (*)(f32), 0x101908)(y / view->base) * 65536.0 / 6.283184;
        } else {
            view->swing = 0x3000;
        }
        view->y += btlUnits[4].height * 0.3f;
        facing = btlUnits[4].facing;
        if (((facing + 0x8000) & 0xFFFF) > 0x8000) {
            low = facing;
            view->yaw = (low + 0x7800) & 0xFFFF;
        } else {
            view->yaw = (facing - 0x7800) & 0xFFFF;
        }
        view->roll = 0;
        shot->timer = 0;
        shot->state++;
    }
    case 1: {
        f32 s = SLOT(f32 (*)(s32), 0x100598)(shot->timer * 128.0f);
        f32 r = 1.0f - s;

        view->pitch = view->swing * s + 15360.0f;
        view->distance = view->base + r * 1000.0f * r;
        if (++shot->timer >= 0x80) {
            CameraStart(1, 0x40, 0, 0);
        }
        break;
    }
    }
}

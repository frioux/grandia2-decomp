/* The opening of a battle: the phase that waits for the loading, and its camera shots. */
#pragma oldas
#pragma cc 991111-01
#include "common.h"
#include "battle.h"
#include "slots.h"

typedef struct {
    f32 *points;
    u32 *colours;
    s32 used;
    s32 count;
} Shape;

extern BattleUnit btlEnemyUnits[];
extern s32 btlStartAdvantage;
extern s32 btlPhase;
extern s32 btlPhaseStep;
extern u8 D_0016AB08[];
extern u8 D_0016AB1C[];
extern s32 btlStartTimer;
extern s32 gSpecialBattle;
extern void CameraStart();
extern void MessageShow(u8 *, s32, s32);
extern void MusicPlayStream(s32);
extern void IpPanelSetMode(s32, s32, s32);
extern void TutorialStart(void);
extern void BtlFadeStart(s32, s32, s32, s32);
extern void BtlHudSetVisible(s32);
extern void IpGaugeSetShown(s32);
extern s32 BtlLoadAsyncStep(void);
extern void BtlSortListAlloc(Shape *, s32);
extern void BtlDrawTriangle2D(Shape *, f32, s32, s32);
extern void BtlSortListFree(Shape *);
extern void CameraStart(s32 a, s32 b, s32 c, void (*f)(BattleCamera *, CameraShot *));
extern Vec3f *UnitPartPosition(s32, s32);

void BtlStartCamDefault(BattleCamera *camera, CameraShot *script);
void BtlStartCamSurprised(BattleCamera *view, CameraShot *shot);
void BtlStartCamForestall(BattleCamera *view, CameraShot *shot);
void BtlSpecialIntroCamLookUp(BattleCamera *view, CameraShot *shot);
void BtlSpecialIntroCamPullBack(BattleCamera *camera, CameraShot *shot);
void BtlStartCamDefaultZoom(BattleCamera *camera, CameraShot *script);

void BtlStartUpdate(void) {
    s32 *timer = &btlStartTimer;
    s32 i;
    BattleUnit *actor;

    switch (btlPhaseStep) {
    case 0:
        BtlFadeStart(1, 0xFF000000, 0, 2);
        CameraStart(0, 0, 0, BtlStartCamDefault);
        if ((u32)(gSpecialBattle - 0xC) < 2) {
            CameraStart(0, 0, 0, BtlSpecialIntroCamPullBack);
            MusicPlayStream(0x69A);
        } else if (gSpecialBattle == 0xB) {
            CameraStart(0, 0, 0, BtlSpecialIntroCamPullBack);
            MusicPlayStream(0x69D);
        } else if (gSpecialBattle == 0xA) {
            CameraStart(0, 0, 0, BtlSpecialIntroCamPullBack);
            MusicPlayStream(0x69E);
        } else if ((u32)(gSpecialBattle - 1) < 9) {
            CameraStart(0, 0, 0, BtlSpecialIntroCamLookUp);
            if (gSpecialBattle == 4) {
                MusicPlayStream(0x69C);
            } else if (gSpecialBattle == 9) {
                MusicPlayStream(0x69F);
            } else if (gSpecialBattle == 8) {
                MusicPlayStream(0x6A0);
            } else {
                MusicPlayStream(0x69B);
            }
        } else if (btlStartAdvantage == 2) {
            MusicPlayStream(0x295);
            CameraStart(0, 0, 0, BtlStartCamSurprised);
        } else {
            if (btlStartAdvantage == 1) {
                CameraStart(0, 0, 0, BtlStartCamForestall);
            }
            MusicPlayStream(0x294);
        }
        *timer = 0;
        btlPhaseStep++;
    case 1:
        if (++*timer == 2) {
            if (btlStartAdvantage == 1) {
                MessageShow(D_0016AB08, 0x14, 0xB4);
            } else if (btlStartAdvantage == 2) {
                MessageShow(D_0016AB1C, 0x14, 0xB4);
            }
        }
        if (*timer >= 0x80) {
            *timer = 0;
            btlPhaseStep++;
        }
        break;
    case 2:
        break;
    }
    if (BtlLoadAsyncStep() == 1 && btlPhaseStep == 2) {
        btlPhase = 0x80;
        btlPhaseStep = 0;
        BtlHudSetVisible(1);
        IpPanelSetMode(4, 0x10, 1);
        IpGaugeSetShown(1);
        if (btlStartAdvantage == 2) {
            BattleUnit *member;
            s32 j;

            for (j = 0, member = btlUnits; j < 4; j++, member++) {
                member->gauge += 0.5f;
            }
        }
        if (gSpecialBattle >= 0x65) {
            TutorialStart();
        }
        actor = btlEnemyUnits;
        for (i = 0; i < 8; i++) {
        }
        actor->skill = 5;
    }
}

void BtlStartDraw(void) {
    Shape shape;
    f32 *xy;
    s32 i;
    s32 *fade = &btlStartTimer;

    if (btlPhase == 1 && btlPhaseStep == 1) {
        BtlSortListAlloc(&shape, 4);
        for (i = 0; i < 4; i++) {
            ((u32 *)*(s32 *)&shape.colours)[i] = 0xFF000000;
        }
        ((u8 *)shape.colours)[3] = ((u8 *)shape.colours)[7] = (u16)((0x80 - *fade) * 0.0078125f * 127.0f) + 0x80;
        ((u8 *)shape.colours)[11] = ((u8 *)shape.colours)[15] = (s32)((0x80 - *fade) * 0.0078125f * 255.0f);
        xy = shape.points;
        xy[0] = xy[4] = 0.0f;
        xy[2] = xy[6] = 640.0f;
        xy[1] = xy[3] = 0.0f;
        xy[5] = xy[7] = (0x80 - *fade) * 0.0078125f * 240.0f;
        BtlDrawTriangle2D(&shape, -1.27f, 2, 0x62);
        xy = shape.points;
        xy[0] = xy[4] = 0.0f;
        xy[2] = xy[6] = 640.0f;
        xy[1] = xy[3] = 480.0f;
        xy[5] = xy[7] = *fade * 240.0f * 0.0078125f + 240.0f;
        BtlDrawTriangle2D(&shape, -1.27f, 2, 0x62);
        BtlSortListFree(&shape);
    }
}

void BtlStartCamDefault(BattleCamera *camera, CameraShot *script) {
    if (script->step != 0) {
        CameraStart(0, 0xA0, 0, BtlStartCamDefaultZoom);
        return;
    }
    camera->roll = 0;
    camera->pitch = 0x4000;
    camera->yaw = 0;
    camera->distance = 1280.0f;
    script->step++;
    camera->y = 40.0f;
    camera->z = 0;
    camera->x = 0;
}

void BtlStartCamDefaultZoom(BattleCamera *camera, CameraShot *script) {
    f32 t;

    switch (script->step) {
    case 0:
        camera->pitch = 0x31C7;
        camera->yaw = 0x8000;
        camera->roll = 0;
        script->timer = -0x48;
        camera->x = 0;
        script->step++;
        camera->y = 0;
        camera->z = 0;
    case 1:
        script->timer++;
        t = script->timer * 0.25f;
        camera->distance = t * t * 1.5f + 470.0f;
        if (script->timer >= 0x58) {
            CameraStart(1, 0x40, 0, 0);
        }
        break;
    }
}

void BtlStartCamSurprised(BattleCamera *view, CameraShot *shot) {
    switch (shot->step) {
    case 0:
        shot->timer = 0;
        shot->kind |= 0x2000;
        view->roll = 0x8000;
        view->y = 40.0f;
        view->offset.y = 640.0f;
        view->offset.z = 1.0f;
        shot->step++;
        view->x = 0;
        view->z = 0;
        view->offset.x = 0;
    case 1:
        {
            f32 t = (f32)shot->timer;
            shot->timer++;
            view->offset.y = t * 6.25f + 640.0f;
        }
        if (shot->timer >= 0x20) {
            shot->timer = 0;
            shot->step++;
        }
        break;
    case 2:
        view->offset.y = njSin(shot->timer * 0xE3) * 1200.0f + 840.0f;
        view->offset.z = shot->timer * 9.722222f + 1.0f;
        if (shot->timer < 0x49) {
            view->roll = njCos(shot->timer * 0x1C7) * 16384.0f + 16384.0f;
        }
        if (++shot->timer >= 0xA0) {
            CameraStart(1, 0x40, 0, 0);
        }
        break;
    }
}

void BtlStartCamForestall(BattleCamera *view, CameraShot *shot) {
    f32 t;

    switch (shot->step) {
    case 0:
        view->pitch = 0x3D80;
        view->yaw = 0x1900;
        view->roll = 0;
        view->distance = 1000.0f;
        view->x = 333.0f;
        view->y = 170.0f;
        view->z = -113.0f;
        shot->step++;
        shot->timer = 0;
    case 1:
        t = (f32)shot->timer;
        shot->timer++;
        view->x = t * -5.1041665f + 333.0f;
        view->z = t * 4.3125f - 113.0f;
        if (shot->timer >= 0x60) {
            shot->timer = 0;
            shot->step++;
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

void BtlSpecialIntroCamLookUp(BattleCamera *view, CameraShot *shot) {
    switch (shot->step) {
    case 0: {
        Vec3f *at;
        s32 facing;
        f32 y;
        u16 low;

        view->smooth_distance = btlUnits[4].height * 1.5f + 100.0f;
        at = UnitPartPosition(4, 1);
        view->x = at->x;
        y = at->y;
        view->y = y;
        view->z = at->z;
        if (y < view->smooth_distance) {
            view->smooth_pitch = (*(f32 (**)(f32))asinfSlot)(y / view->smooth_distance) * 65536.0 / 6.283184;
        } else {
            view->smooth_pitch = 0x3000;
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
        shot->step++;
    }
    case 1: {
        f32 s = njCos(shot->timer * 128.0f);
        f32 r = 1.0f - s;

        view->pitch = view->smooth_pitch * s + 15360.0f;
        view->distance = view->smooth_distance + r * 1000.0f * r;
        if (++shot->timer >= 0x80) {
            CameraStart(1, 0x40, 0, 0);
        }
        break;
    }
    }
}

void BtlSpecialIntroCamPullBack(BattleCamera *camera, CameraShot *shot) {
    u16 low;

    switch (shot->step) {
    case 0: {
        Vec3f *at;
        s32 facing;

        camera->distance = 250.0f;
        at = UnitPartPosition(4, 1);
        camera->x = at->x;
        camera->pitch = 0x3E00;
        camera->y = at->y + btlUnits[4].height * 0.2f;
        camera->z = at->z;
        facing = btlUnits[4].facing;
        if (((facing + 0x8000) & 0xFFFF) > 0x8000) {
            low = facing;
            camera->yaw = (low + 0x7800) & 0xFFFF;
        } else {
            camera->yaw = (facing - 0x7800) & 0xFFFF;
        }
        camera->roll = 0;
        shot->timer = 0;
        shot->step++;
    }
    case 1:
        camera->distance += 7.8125f;
        if (shot->timer >= 0x60) {
            camera->pitch = njCos((shot->timer - 0x60) << 9) * 3584.0f + 12288.0f;
        }
        if (++shot->timer >= 0x80) {
            CameraStart(1, 0x40, 0, 0);
        }
        break;
    }
}

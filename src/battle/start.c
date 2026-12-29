/* The opening of a battle: the phase that waits for the loading, and its camera shots. */
#pragma oldas
#pragma cc 991111-01
#include "common.h"
#include "battle.h"
#include "btl_unit.h"
#include "slots.h"
#include "btl_actor.h"

typedef struct {
    f32 *points;
    u32 *colours;
    s32 used;
    s32 count;
} Shape;

extern Actor btlEnemyUnits[];
extern s32 btlStartAdvantage;
extern s32 btlPhaseStep;
extern u8 btlStartPartyAdvantageText[];
extern u8 btlStartEnemyAdvantageText[];
extern s32 btlStartTimer;
extern void MessageShow(u8 *, s32, s32);
extern void MusicPlayStream(s32);
extern void IpPanelSetMode(s32, s32, s32);
extern void TutorialStart(void);
extern void BtlFadeStart(s32, s32, s32, s32);
extern void BtlHudSetVisible(s32);
extern void IpGaugeSetShown(s32);
extern s32 BtlLoadAsyncStep(void);
extern void Point2ColAlloc(Shape *, s32);
extern void BtlDrawTriangle2D(Shape *, f32, s32, s32);
extern void Point2ColFree(Shape *);

void BtlStartCamDefault(BattleCamera *camera, CameraShot *script);
void BtlStartCamSurprised(BattleCamera *camera, CameraShot *shot);
void BtlStartCamForestall(BattleCamera *camera, CameraShot *shot);
void BtlSpecialIntroCamLookUp(BattleCamera *camera, CameraShot *shot);
void BtlSpecialIntroCamPullBack(BattleCamera *camera, CameraShot *shot);
void BtlStartCamDefaultZoom(BattleCamera *camera, CameraShot *script);

void BtlStartUpdate(void) {
    s32 *timer = &btlStartTimer;
    s32 i;
    Actor *actor;

    switch (btlPhaseStep) {
    case 0:
        BtlFadeStart(1, 0xFF000000, 0, 2);
        CameraStart(SHOT_CUSTOM, 0, NULL, BtlStartCamDefault);
        if ((u32)(gSpecialBattle - 0xC) < 2) {
            CameraStart(SHOT_CUSTOM, 0, NULL, BtlSpecialIntroCamPullBack);
            MusicPlayStream(0x69A);
        } else if (gSpecialBattle == 0xB) {
            CameraStart(SHOT_CUSTOM, 0, NULL, BtlSpecialIntroCamPullBack);
            MusicPlayStream(0x69D);
        } else if (gSpecialBattle == 0xA) {
            CameraStart(SHOT_CUSTOM, 0, NULL, BtlSpecialIntroCamPullBack);
            MusicPlayStream(0x69E);
        } else if ((u32)(gSpecialBattle - 1) < 9) {
            CameraStart(SHOT_CUSTOM, 0, NULL, BtlSpecialIntroCamLookUp);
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
            CameraStart(SHOT_CUSTOM, 0, NULL, BtlStartCamSurprised);
        } else {
            if (btlStartAdvantage == 1) {
                CameraStart(SHOT_CUSTOM, 0, NULL, BtlStartCamForestall);
            }
            MusicPlayStream(0x294);
        }
        *timer = 0;
        btlPhaseStep++;
    case 1:
        if (++*timer == 2) {
            if (btlStartAdvantage == 1) {
                MessageShow(btlStartPartyAdvantageText, 0x14, 0xB4);
            } else if (btlStartAdvantage == 2) {
                MessageShow(btlStartEnemyAdvantageText, 0x14, 0xB4);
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
            Actor *member;
            s32 j;

            for (j = 0, member = btlUnits; j < 4; j++, member++) {
                member->charge += 0.5f;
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
        Point2ColAlloc(&shape, 4);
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
        Point2ColFree(&shape);
    }
}

void BtlStartCamDefault(BattleCamera *camera, CameraShot *script) {
    if (script->step != 0) {
        CameraStart(SHOT_CUSTOM, 0xA0, NULL, BtlStartCamDefaultZoom);
        return;
    }
    camera->roll = 0;
    camera->pitch = 0x4000;
    camera->yaw = 0;
    camera->distance = 1280.0f;
    script->step++;
    camera->target.y = 40.0f;
    camera->target.z = 0;
    camera->target.x = 0;
}

void BtlStartCamDefaultZoom(BattleCamera *camera, CameraShot *script) {
    f32 t;

    switch (script->step) {
    case 0:
        camera->pitch = 0x31C7;
        camera->yaw = 0x8000;
        camera->roll = 0;
        script->timer = -0x48;
        camera->target.x = 0;
        script->step++;
        camera->target.y = 0;
        camera->target.z = 0;
    case 1:
        script->timer++;
        t = script->timer * 0.25f;
        camera->distance = t * t * 1.5f + 470.0f;
        if (script->timer >= 0x58) {
            CameraStart(SHOT_VIEW, 0x40, NULL, NULL);
        }
        break;
    }
}

void BtlStartCamSurprised(BattleCamera *camera, CameraShot *shot) {
    switch (shot->step) {
    case 0:
        shot->timer = 0;
        shot->kind |= SHOT_POINTS;
        camera->roll = 0x8000;
        camera->target.y = 40.0f;
        camera->eye.y = 640.0f;
        camera->eye.z = 1.0f;
        shot->step++;
        camera->target.x = 0;
        camera->target.z = 0;
        camera->eye.x = 0;
    case 1:
        {
            f32 t = (f32)shot->timer;
            shot->timer++;
            camera->eye.y = t * 6.25f + 640.0f;
        }
        if (shot->timer >= 0x20) {
            shot->timer = 0;
            shot->step++;
        }
        break;
    case 2:
        camera->eye.y = njSin(shot->timer * 0xE3) * 1200.0f + 840.0f;
        camera->eye.z = shot->timer * 9.722222f + 1.0f;
        if (shot->timer < 0x49) {
            camera->roll = njCos(shot->timer * 0x1C7) * 16384.0f + 16384.0f;
        }
        if (++shot->timer >= 0xA0) {
            CameraStart(SHOT_VIEW, 0x40, NULL, NULL);
        }
        break;
    }
}

void BtlStartCamForestall(BattleCamera *camera, CameraShot *shot) {
    f32 t;

    switch (shot->step) {
    case 0:
        camera->pitch = 0x3D80;
        camera->yaw = 0x1900;
        camera->roll = 0;
        camera->distance = 1000.0f;
        camera->target.x = 333.0f;
        camera->target.y = 170.0f;
        camera->target.z = -113.0f;
        shot->step++;
        shot->timer = 0;
    case 1:
        t = (f32)shot->timer;
        shot->timer++;
        camera->target.x = t * -5.1041665f + 333.0f;
        camera->target.z = t * 4.3125f - 113.0f;
        if (shot->timer >= 0x60) {
            shot->timer = 0;
            shot->step++;
        }
        break;
    case 2:
        if (shot->timer >= 0x18) {
            camera->target.x -= -3.925f;
            camera->target.z -= 7.525f;
        }
        t = njCos(shot->timer << 9);
        camera->distance += 6.25f;
        camera->yaw = -(t * 17280.0f) + 23680.0f;
        camera->pitch -= 22.0f;
        if (++shot->timer >= 0x40) {
            CameraStart(SHOT_VIEW, 0x40, NULL, NULL);
        }
        break;
    }
}

void BtlSpecialIntroCamLookUp(BattleCamera *camera, CameraShot *shot) {
    switch (shot->step) {
    case 0: {
        NJS_VECTOR *at;
        s32 facing;
        f32 y;
        u16 low;

        camera->distanceStep = btlUnits[4].radius * 1.5f + 100.0f;
        at = &UnitPartPosition(4, 1)->p;
        camera->target.x = at->x;
        y = at->y;
        camera->target.y = y;
        camera->target.z = at->z;
        if (y < camera->distanceStep) {
            camera->pitchStep = asinf(y / camera->distanceStep) * 65536.0 / 6.283184;
        } else {
            camera->pitchStep = 0x3000;
        }
        camera->target.y += btlUnits[4].radius * 0.3f;
        facing = btlUnits[4].angle;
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
    case 1: {
        f32 s = njCos(shot->timer * 128.0f);
        f32 r = 1.0f - s;

        camera->pitch = camera->pitchStep * s + 15360.0f;
        camera->distance = camera->distanceStep + r * 1000.0f * r;
        if (++shot->timer >= 0x80) {
            CameraStart(SHOT_VIEW, 0x40, NULL, NULL);
        }
        break;
    }
    }
}

void BtlSpecialIntroCamPullBack(BattleCamera *camera, CameraShot *shot) {
    u16 low;

    switch (shot->step) {
    case 0: {
        NJS_VECTOR *at;
        s32 facing;

        camera->distance = 250.0f;
        at = &UnitPartPosition(4, 1)->p;
        camera->target.x = at->x;
        camera->pitch = 0x3E00;
        camera->target.y = at->y + btlUnits[4].radius * 0.2f;
        camera->target.z = at->z;
        facing = btlUnits[4].angle;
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
            CameraStart(SHOT_VIEW, 0x40, NULL, NULL);
        }
        break;
    }
}

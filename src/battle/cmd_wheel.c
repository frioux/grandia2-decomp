/* Draws the wheel of commands and the mark on the target. */
#include "common.h"
#include "btl_cmd_menu.h"
#include "ninja.h"
#include "slots.h"
#include "btl_actor.h"
#include "btl_camera.h"
#include "btl_env.h"
#include "btl_files.h"
#include "btl_fx.h"
#include "btl_draw.h"

#define DrawModel ((void (*)(NJS_OBJECT *)) * (s32 *)njCnkEasyDrawObjectSlot)

extern BtlTexList *btlMenuTextures;
extern void *btlTargetWheelObject;
extern void *btlTargetAllyTextures;
extern void *btlTargetEnemyTextures;
extern NJS_OBJECT *btlTargetAllyModel;
extern NJS_OBJECT *btlTargetEnemyModel;
extern NJS_OBJECT *btlTargetSpotObject;
extern u8 cmdWheelFrames[];
extern const SpriteFrame btlWheelLabelGlyph[];
extern f32 BtlUnitTop(s32);
extern void TargetCircleDraw(void);
extern void TargetLaneDraw(void);

void CommandWheelDraw(void) {
    NJS_SCREEN view;
    CameraView camera;
    BtlSprite sprite;
    NJS_VECTOR vector;
    NJS_POINT2 second;
    NJS_POINT2 third;
    NJS_SCREEN full;
    SpriteStyle style;
    BtlColorVertex quad[3];
    NJS_OBJECT *model;
    Actor *unit;
    s32 i;
    s32 n;
    f32 t;
    f32 wave;

    if (btlTargetMenu == 0) {
        return;
    }
    if (btlTargetMenu->state == 0x45) {
        njSetTexture(btlTargetAllyTextures);
        njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
        njCnkSetEasyLightIntensity(0.0f, 1.0f);
        njCnkSetEasyLight(1.0f, 0.0f, 0.0f);
        btlTargetSpotObject->pos.y = 0.0f;
        btlTargetSpotObject->pos.x = btlTargetMenu->spots[btlTargetMenu->spot].x;
        btlTargetSpotObject->pos.z = btlTargetMenu->spots[btlTargetMenu->spot].z;
        btlTargetSpotObject->ang[1] = btlTargetMenu->time * 0x555;
        btlTargetSpotObject->scl.y = njSin(btlTargetSpotObject->ang[1]) * 0.1f + 1.0f;
        btlTargetSpotObject->scl.x = btlTargetSpotObject->scl.z =
            -njSin(btlTargetSpotObject->ang[1]) * 0.05f + 1.0f;
        DrawModel(btlTargetSpotObject);
        btlTargetSpotObject->ang[1] = 0;
        btlTargetSpotObject->scl.x = btlTargetSpotObject->scl.y = btlTargetSpotObject->scl.z = 1.0f;
        njCnkSetEasyLightIntensity(0.0f, 0.0f);
        for (i = 0; i < 5; i++) {
            if (i != btlTargetMenu->spot) {
                btlTargetSpotObject->pos.x = btlTargetMenu->spots[i].x;
                btlTargetSpotObject->pos.z = btlTargetMenu->spots[i].z;
                DrawModel(btlTargetSpotObject);
            }
        }
        DrawViewSet(0);
    } else if ((btlTargetMenu->state & 0x40) && btlTargetMenu->targetCount < 13) {
        unit = &btlUnits[btlTargetMenu->actor->target];
        if (unit->index < 4) {
            njSetTexture(btlTargetAllyTextures);
            model = btlTargetAllyModel;
        } else {
            njSetTexture(btlTargetEnemyTextures);
            model = btlTargetEnemyModel;
        }
        njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
        njCnkSetEasyLightIntensity(0.0f, 1.0f);
        njCnkSetEasyLight(1.0f, 0.0f, 0.0f);
        model->pos.x = unit->position.x + unit->shake.x;
        model->pos.y = BtlUnitTop(unit->index);
        model->pos.z = unit->position.z + unit->shake.z;
        t = btlTargetMenu->time & 0x1F;
        if (t < 8.0f) {
            f32 v = (8.0f - t) * 0.125f;

            wave = v * v * 0.25f - 0.25f;
        } else if (t < 16.0f) {
            f32 v = (t - 8.0f) * 0.125f;

            wave = v * v * 0.25f - 0.25f;
        } else if (t < 24.0f) {
            f32 v = (24.0f - t) * 0.125f;

            wave = v * v * -0.25f + 0.25f;
        } else {
            f32 v = (t - 24.0f) * 0.125f;

            wave = v * v * -0.25f + 0.25f;
        }
        model->scl.x = model->scl.z = wave + 1.0f;
        model->scl.y = 1.0f - wave;
        DrawModel(model);
        DrawViewSet(0);
    }
    njTextureFilterMode(0);
    if (btlTargetMenu->ring.phase != 0) {
        if (btlTargetMenu->areaKind == 0) {
            TargetCircleDraw();
        } else {
            TargetLaneDraw();
        }
    }
    if (btlTargetMenu->state != 0x10) {
        return;
    }
    njPushMatrixEx();
    view.dist = 200.0f;
    view.w = 640.0f;
    view.h = 480.0f;
    view.cx = btlTargetMenu->x;
    view.cy = btlTargetMenu->y;
    BtlSetScreen(&view);
    njInitCamera(&camera);
    njSetCameraAngle(&camera, 0x6000);
    njTranslateCameraPosition(&camera, 0.0f, 0.0f, 16.0f);
    njRotateCameraPositionX(&camera, (btlTargetMenu->pageAngle - 0x1010) & 0xFFFF);
    njRotateCameraPositionY(&camera, btlTargetMenu->wheelAngle);
    njPointCameraInterest(&camera, 0.0f, 0.0f, 0.0f);
    if (((btlTargetMenu->pageAngle - 0x5010) & 0xFFFF) <= 0x8000) {
        njRollCameraInterest(&camera, 0x8000);
    }
    njSetCamera(&camera);
    sprite.tlist = btlMenuTextures;
    sprite.tanim = cmdWheelFrames;
    sprite.ang = 0;
    sprite.sx = sprite.sy = 1.0f;
    sprite.p.y = 3.0f;
    for (n = 0; n < 8; n++) {
        if (n & 1) {
            if (n & 2) {
                sprite.p.x = -4.0f;
            } else {
                sprite.p.x = 4.0f;
            }
            sprite.p.z = 0.0f;
        } else {
            sprite.p.x = 0.0f;
            if (n & 2) {
                sprite.p.z = -4.0f;
            } else {
                sprite.p.z = 4.0f;
            }
        }
        if (n == 4) {
            sprite.p.y = -3.0f;
        }
        if (n == btlTargetMenu->choice && btlTargetMenu->pageTurn == 0 && btlTargetMenu->wheelTurn == 0 &&
            btlTargetMenu->scroll >= 0.0f) {
            njProjectScreen(0, &sprite, &vector);
            if (btlTargetMenu->cost == n) {
                btlTargetMenu->mark.x = vector.x;
                btlTargetMenu->mark.y = vector.y;
            }
            btlTargetMenu->cursor.x = sprite.p.x = vector.x;
            btlTargetMenu->cursor.y = sprite.p.y = vector.y;
            sprite.sx = sprite.sy =
                (btlTargetMenu->scroll < 8.0f ? btlTargetMenu->scroll : 16.0f - btlTargetMenu->scroll) +
                16.0f;
            if (n == 7 && btlTargetMenu->noEscape != 0) {
                BtlDrawSprite2D(&sprite, 8, -1.6f, 0x32);
            } else {
                BtlDrawSprite2D(&sprite, n, -1.6f, 0x32);
                if (n < 4) {
                    sprite.p.y = 3.0f;
                } else {
                    sprite.p.y = -3.0f;
                }
                sprite.sy = 1.0f;
                sprite.sx = 1.0f;
            }
        } else {
            if (n == 7 && btlTargetMenu->noEscape != 0) {
                njDrawSprite3D(&sprite, 8, 0x12);
            } else {
                njDrawSprite3D(&sprite, n, 0x12);
            }
            if (btlTargetMenu->cost == n) {
                njProjectScreen(0, &sprite, &second);
                btlTargetMenu->mark.x = second.x;
                btlTargetMenu->mark.y = second.y;
            }
            if (n == btlTargetMenu->choice) {
                njProjectScreen(0, &sprite, &third);
                btlTargetMenu->cursor.x = third.x;
                btlTargetMenu->cursor.y = third.y;
            }
        }
    }
    njCnkSetGaMultiAmbient(0.2f, 0.2f, 0.2f);
    njCnkSetGaMultiLightNum(1);
    vector.x = 0.0f;
    vector.y = -0.3f;
    vector.z = 0.8f;
    njUnitVector(&vector);
    njCnkSetGaMultiLightVector(vector.x, vector.y, vector.z);
    njCnkSetGaMultiLightColor(1, 1.0f, 1.0f, 1.0f);
    njCnkSetGaMultiLightSpecular(1, 0);
    njCnkSetGaMultiLightSpecularIntensity(1, 1.0f);
    njCnkSetGaMultiLightAlpha(1, 1.0f);
    njCnkSetGaMultiExtraColorSwitch(0);
    func_0025E0B8(0);
    njCnkSetGaMultiLightMatrices();
    njCnkGaMultiDrawObject(btlTargetWheelObject);
    njTextureFilterMode(0);
    full.dist = 500.0f;
    full.w = 640.0f;
    full.h = 480.0f;
    full.cx = 320.0f;
    full.cy = 240.0f;
    BtlSetScreen(&full);
    njPopMatrixEx();
    njSetCamera(&btlCameraView);
    if (btlTargetMenu->time >= 16) {
        f32 x;
        f32 y;

        njQuadTextureStart(1);
        njSetTexture(&btlFxTexList);
        njSetQuadTexture(3, 0xFFFFFFFF);
        style.scaleY = 1.0f;
        style.scaleX = 1.0f;
        style.angle = 0;
        style.flags = 0;
        BtlSpriteDraw(&style, &btlWheelLabelGlyph[btlTargetMenu->choice], btlTargetMenu->x + 64.0f,
                      btlTargetMenu->y + 56.0f, 0.625f);
        njQuadTextureEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        quad[0].x = btlTargetMenu->cursor.x + 20.0f;
        quad[0].y = btlTargetMenu->cursor.y + 20.0f;
        x = btlTargetMenu->x + 64.0f;
        quad[1].x = x;
        y = btlTargetMenu->y + 56.0f;
        quad[0].z = quad[1].z = quad[2].z = 1.0f / 1.62f;
        y += btlWheelLabelGlyph[btlTargetMenu->choice].height;
        x += btlWheelLabelGlyph[btlTargetMenu->choice].width;
        quad[2].x = x;
        quad[2].y = quad[1].y = y;
        quad[0].color = 0xFFA0A0C0;
        quad[1].color = quad[2].color = 0xFF000070;
        njDrawPolygon(quad, 3, 1);
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
    }
}

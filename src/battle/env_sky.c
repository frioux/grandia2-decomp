/* The sky. */
#pragma cc 991111-01
#include "common.h"
#include "slots.h"
#include "btl_draw.h"
#include "btl_camera.h"
#include "btl_env.h"
#include "btl_files.h"
#include "btl_handoff.h"

#define TEXLIST (*(void (**)()) njSetTextureSlot)
#define FLOOR ((f32 (*)(f32)) *(s32 *) floorfSlot)

typedef union {
    u32 all;
    struct {
        u8 b, g, r, a;
    } c;
} Colour0012BD50;

extern f32 envSkyHorizon;
extern LightColor envSkyColor;
extern s32 envBackdropOverlayTex;
extern LightColor *envBackdropOverlayColor;
extern SpriteFrame envSkyFrames[];
extern s32 btlStartMode;
extern s32 gSpecialBattle;
extern BtlTexList envSkyTexList;
extern BtlTexName envSkyTexName[];
extern BtlHandoff *btlHandoff;

/* The sky's picture: the field's own if it hands one over, else one that the
 * stage's parameters name. */
void EnvSkyLoad(void) {
    s32 info[11];

    if (btlStartMode != 0 && gSpecialBattle <= 100) {
        if (btlHandoff->sky != NULL) {
            envSkyTexList = *btlHandoff->sky;
            return;
        }
        envSkyTexList.names = NULL;
    } else if (envStageParam.skyArchiveEntry < 0x80) {
        envSkyTexList.names = NULL;
    } else if (ArchiveRead(8, envStageParam.skyArchiveEntry, btlWorkBuffer) != 0) {
        njSetTextureInfo(info, btlWorkBuffer, 0, 0, 0);
        njSetTextureName(envSkyTexName, info, 0, 0x40000000);
        envSkyTexList.names = envSkyTexName;
        envSkyTexList.count = 1;
        njLoadTexture(&envSkyTexList);
    }
}

void EnvSkyInit(void) {
    f32 v = (1.0f - envSkyHorizon) * 512.0f;

    envSkyColor.intensity = 1.0f;
    envSkyColor.b = 1.0f;
    envSkyColor.g = 1.0f;
    envSkyColor.r = 1.0f;
    envBackdropOverlayTex = 0;
    envBackdropOverlayColor = 0;
    envSkyFrames[1].originY = v;
    envSkyFrames[2].originY = v - 510.0f;
}

void EnvSkyRelease(void) {
    if (btlStartMode != 0 && gSpecialBattle < 0x65) {
        return;
    }
    if (envSkyTexList.names != NULL) {
        njReleaseTexture(&envSkyTexList);
    }
}

void EnvSkySetColor(f32 x, f32 y, f32 z) {
    envSkyColor.r = x;
    envSkyColor.g = y;
    envSkyColor.b = z;
}

void EnvSkySetBrightness(f32 value) {
    envSkyColor.intensity = value;
}

void EnvSkySetOverlay(s32 a, LightColor *b) {
    envBackdropOverlayTex = a;
    envBackdropOverlayColor = b;
}

void EnvSkyDraw(void) {
    NJS_VECTOR screen;
    NJS_VECTOR world;
    SpriteStyle sprite;
    Colour0012BD50 colour;
    Colour0012BD50 tint;
    f32 x;
    f32 y;
    f32 slide;

    world.x = btlCameraShot.target.x + njSin(btlCameraShot.yaw) * 8192.0f;
    world.y = 0.0f;
    world.z = btlCameraShot.target.z + njCos(btlCameraShot.yaw) * 8192.0f;
    UtilWorldToScreen(0, &world, &screen.x);
    if (envSkyTexList.names != NULL) {
        TEXLIST(&envSkyTexList);
        njQuadTextureStart(0);
        colour.c.a = 0xFF;
        colour.c.r = envSkyColor.r * 255.0f * envSkyColor.intensity;
        colour.c.g = envSkyColor.g * 255.0f * envSkyColor.intensity;
        colour.c.b = envSkyColor.b * 255.0f * envSkyColor.intensity;
        njSetQuadTexture(0, colour.all);
    }
    slide = (f32) (u16) btlCameraShot.yaw * (1.0f / 65536.0f) * 3840.0f;
    sprite.angle = btlCameraShot.roll;
    sprite.flags = 0;
    sprite.scaleY = 1.0f;
    sprite.scaleX = 1.0f;
    slide -= FLOOR(slide / 768.0f) * 768.0f;
    slide -= 1472.0f;
    x = screen.x + slide * njCos(-sprite.angle);
    y = screen.y + slide * njSin(-sprite.angle);
    if (envSkyTexList.names != NULL) {
        BtlSpriteDraw(&sprite, &envSkyFrames[1], x, y, 1.0f / 65530.0f);
        BtlSpriteDraw(&sprite, &envSkyFrames[2], x, y, 1.0f / 65532.0f);
        sprite.angle = 0;
        BtlSpriteDraw(&sprite, &envSkyFrames[0], 0.0f, 0.0f, 1.0f / 65534.0f);
        njQuadTextureEnd();
    }
    if (envBackdropOverlayTex != 0) {
        (*(s32 (**)(s32)) njSetTextureSlot)(envBackdropOverlayTex);
        if (envBackdropOverlayColor != NULL) {
            tint.c.a = envBackdropOverlayColor->intensity * 255.0f;
            tint.c.r = envBackdropOverlayColor->r * 255.0f;
            tint.c.g = envBackdropOverlayColor->g * 255.0f;
            tint.c.b = envBackdropOverlayColor->b * 255.0f;
            if (envBackdropOverlayColor->intensity < 1.0f) {
                njQuadTextureStart(1);
            } else {
                njQuadTextureStart(0);
            }
            njSetQuadTexture(0, tint.all);
        } else {
            njQuadTextureStart(0);
            njSetQuadTexture(0, 0xFFFFFFFF);
        }
        BtlSpriteDraw(&sprite, &envSkyFrames[0], 0.0f, 0.0f, 1.0f / 65534.0f);
        sprite.angle = btlCameraShot.roll;
        BtlSpriteDraw(&sprite, &envSkyFrames[1], x, y, 1.0f / 65530.0f);
        BtlSpriteDraw(&sprite, &envSkyFrames[2], x, y, 1.0f / 65532.0f);
        njQuadTextureEnd();
    }
}

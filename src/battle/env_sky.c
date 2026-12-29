/* The sky. */
#pragma cc 991111-01
#include "common.h"
#include "slots.h"

#define TEXLIST (*(void (**)()) njSetTextureSlot)
#define FLOOR ((f32 (*)(f32)) *(s32 *) floorfSlot)

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Argb0012BD50;

typedef struct {
    f32 v[8];
} Frame0012BD50;

typedef struct {
    s32 textures;
    s32 count;
} TexList0012BD50;

typedef struct {
    f32 x, y, z;
} Vec0012BD50;

typedef struct {
    u8 pad0[0x14];
    Vec0012BD50 target;         /* +0x14 */
    u8 pad20[0x10];
    s32 yaw;                    /* +0x30 */
    s32 roll;                   /* +0x34 */
} Shot0012BD50;

typedef struct {
    f32 width, height;
    s32 angle;
    s32 flags;
    u8 pad10[0x10];
} Sprite0012BD50;

typedef union {
    u32 all;
    struct {
        u8 b, g, r, a;
    } c;
} Colour0012BD50;

extern f32 envSkyHorizon;
extern Argb0012BD50 envSkyColor;
extern s32 envBackdropOverlayTex;
extern Argb0012BD50 *envBackdropOverlayColor;
extern Frame0012BD50 envSkyFrames[];
extern s32 btlStartMode;
extern s32 gSpecialBattle;
extern TexList0012BD50 envSkyTexList;
extern Shot0012BD50 btlCameraShot;
extern void UtilWorldToScreen(s32, Vec0012BD50 *, Vec0012BD50 *);
extern void BtlSpriteDraw(Sprite0012BD50 *, Frame0012BD50 *, f32, f32, f32);

void EnvSkyInit(void) {
    f32 v = (1.0f - envSkyHorizon) * 512.0f;

    envSkyColor.a = 1.0f;
    envSkyColor.b = 1.0f;
    envSkyColor.g = 1.0f;
    envSkyColor.r = 1.0f;
    envBackdropOverlayTex = 0;
    envBackdropOverlayColor = 0;
    envSkyFrames[1].v[3] = v;
    envSkyFrames[2].v[3] = v - 510.0f;
}

void EnvSkyRelease(void) {
    if (btlStartMode != 0 && gSpecialBattle < 0x65) {
        return;
    }
    if (envSkyTexList.textures != 0) {
        (*(s32 (**)(s32 *))njReleaseTextureSlot)((s32 *)&envSkyTexList);
    }
}

void EnvSkySetColor(f32 x, f32 y, f32 z) {
    envSkyColor.r = x;
    envSkyColor.g = y;
    envSkyColor.b = z;
}

void EnvSkySetBrightness(f32 value) {
    envSkyColor.a = value;
}

void EnvSkySetOverlay(s32 a, Argb0012BD50 *b) {
    envBackdropOverlayTex = a;
    envBackdropOverlayColor = b;
}

void EnvSkyDraw(void) {
    Vec0012BD50 screen;
    Vec0012BD50 world;
    Sprite0012BD50 sprite;
    Colour0012BD50 colour;
    Colour0012BD50 tint;
    f32 x;
    f32 y;
    f32 slide;

    world.x = btlCameraShot.target.x + njSin(btlCameraShot.yaw) * 8192.0f;
    world.y = 0.0f;
    world.z = btlCameraShot.target.z + njCos(btlCameraShot.yaw) * 8192.0f;
    UtilWorldToScreen(0, &world, &screen);
    if (envSkyTexList.textures != 0) {
        TEXLIST(&envSkyTexList);
        njQuadTextureStart(0);
        colour.c.a = 0xFF;
        colour.c.r = envSkyColor.r * 255.0f * envSkyColor.a;
        colour.c.g = envSkyColor.g * 255.0f * envSkyColor.a;
        colour.c.b = envSkyColor.b * 255.0f * envSkyColor.a;
        njSetQuadTexture(0, colour.all);
    }
    slide = (f32) (u16) btlCameraShot.yaw * (1.0f / 65536.0f) * 3840.0f;
    sprite.angle = btlCameraShot.roll;
    sprite.flags = 0;
    sprite.height = 1.0f;
    sprite.width = 1.0f;
    slide -= FLOOR(slide / 768.0f) * 768.0f;
    slide -= 1472.0f;
    x = screen.x + slide * njCos(-sprite.angle);
    y = screen.y + slide * njSin(-sprite.angle);
    if (envSkyTexList.textures != 0) {
        BtlSpriteDraw(&sprite, &envSkyFrames[1], x, y, 1.0f / 65530.0f);
        BtlSpriteDraw(&sprite, &envSkyFrames[2], x, y, 1.0f / 65532.0f);
        sprite.angle = 0;
        BtlSpriteDraw(&sprite, &envSkyFrames[0], 0.0f, 0.0f, 1.0f / 65534.0f);
        njQuadTextureEnd();
    }
    if (envBackdropOverlayTex != 0) {
        (*(s32 (**)(s32)) njSetTextureSlot)(envBackdropOverlayTex);
        if (envBackdropOverlayColor != NULL) {
            tint.c.a = envBackdropOverlayColor->a * 255.0f;
            tint.c.r = envBackdropOverlayColor->r * 255.0f;
            tint.c.g = envBackdropOverlayColor->g * 255.0f;
            tint.c.b = envBackdropOverlayColor->b * 255.0f;
            if (envBackdropOverlayColor->a < 1.0f) {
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

#include "common.h"
#include "slots.h"
#pragma cc 991111-01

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

typedef struct {
    f32 v[8];
} Frame0012BD50;

typedef struct {
    s32 textures;
    s32 count;
} TexList0012BD50;

typedef struct {
    f32 a, r, g, b;
} Argb0012BD50;

typedef union {
    u32 all;
    struct {
        u8 b, g, r, a;
    } c;
} Colour0012BD50;

extern Shot0012BD50 btlCameraShot;
extern Frame0012BD50 D_00165CE8[];
extern TexList0012BD50 D_16D938;
extern Argb0012BD50 D_16D940;
extern s32 D_0016D950;
extern Argb0012BD50 *D_0016D954;
extern void UtilWorldToScreen(s32, Vec0012BD50 *, Vec0012BD50 *);
extern void func_00118B08(Sprite0012BD50 *, Frame0012BD50 *, f32, f32, f32);

#define TEXLIST (*(void (**)()) njSetTextureSlot)
#define FLOOR ((f32 (*)(f32)) *(s32 *) floorfSlot)

void func_0012BD50(void) {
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
    if (D_16D938.textures != 0) {
        TEXLIST(&D_16D938);
        njQuadTextureStart(0);
        colour.c.a = 0xFF;
        colour.c.r = D_16D940.r * 255.0f * D_16D940.a;
        colour.c.g = D_16D940.g * 255.0f * D_16D940.a;
        colour.c.b = D_16D940.b * 255.0f * D_16D940.a;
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
    if (D_16D938.textures != 0) {
        func_00118B08(&sprite, &D_00165CE8[1], x, y, 1.0f / 65530.0f);
        func_00118B08(&sprite, &D_00165CE8[2], x, y, 1.0f / 65532.0f);
        sprite.angle = 0;
        func_00118B08(&sprite, &D_00165CE8[0], 0.0f, 0.0f, 1.0f / 65534.0f);
        njQuadTextureEnd();
    }
    if (D_0016D950 != 0) {
        (*(s32 (**)(s32)) njSetTextureSlot)(D_0016D950);
        if (D_0016D954 != NULL) {
            tint.c.a = D_0016D954->a * 255.0f;
            tint.c.r = D_0016D954->r * 255.0f;
            tint.c.g = D_0016D954->g * 255.0f;
            tint.c.b = D_0016D954->b * 255.0f;
            if (D_0016D954->a < 1.0f) {
                njQuadTextureStart(1);
            } else {
                njQuadTextureStart(0);
            }
            njSetQuadTexture(0, tint.all);
        } else {
            njQuadTextureStart(0);
            njSetQuadTexture(0, 0xFFFFFFFF);
        }
        func_00118B08(&sprite, &D_00165CE8[0], 0.0f, 0.0f, 1.0f / 65534.0f);
        sprite.angle = btlCameraShot.roll;
        func_00118B08(&sprite, &D_00165CE8[1], x, y, 1.0f / 65530.0f);
        func_00118B08(&sprite, &D_00165CE8[2], x, y, 1.0f / 65532.0f);
        njQuadTextureEnd();
    }
}

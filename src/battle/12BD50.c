#include "common.h"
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

extern Shot0012BD50 D_001656E8;
extern Frame0012BD50 D_00165CE8[];
extern TexList0012BD50 D_16D938;
extern Argb0012BD50 D_16D940;
extern s32 D_0016D950;
extern Argb0012BD50 *D_0016D954;
extern void func_0010E080(s32, Vec0012BD50 *, Vec0012BD50 *);
extern void func_00118B08(Sprite0012BD50 *, Frame0012BD50 *, f32, f32, f32);

#define COS (*(f32 (**)(s32)) 0x100A44)
#define SIN (*(f32 (**)(s32)) 0x100598)
#define TEXLIST (*(void (**)()) 0x100A14)
#define ALPHA (*(void (**)(s32)) 0x100884)
#define TEXTURE (*(void (**)(s32, u32)) 0x1009F4)
#define END (*(void (**)(void)) 0x100880)
#define FLOOR ((f32 (*)(f32)) *(s32 *) 0x10193C)

void func_0012BD50(void) {
    Vec0012BD50 screen;
    Vec0012BD50 world;
    Sprite0012BD50 sprite;
    Colour0012BD50 colour;
    Colour0012BD50 tint;
    f32 x;
    f32 y;
    f32 slide;

    world.x = D_001656E8.target.x + COS(D_001656E8.yaw) * 8192.0f;
    world.y = 0.0f;
    world.z = D_001656E8.target.z + SIN(D_001656E8.yaw) * 8192.0f;
    func_0010E080(0, &world, &screen);
    if (D_16D938.textures != 0) {
        TEXLIST(&D_16D938);
        ALPHA(0);
        colour.c.a = 0xFF;
        colour.c.r = D_16D940.r * 255.0f * D_16D940.a;
        colour.c.g = D_16D940.g * 255.0f * D_16D940.a;
        colour.c.b = D_16D940.b * 255.0f * D_16D940.a;
        TEXTURE(0, colour.all);
    }
    slide = (f32) (u16) D_001656E8.yaw * (1.0f / 65536.0f) * 3840.0f;
    sprite.angle = D_001656E8.roll;
    sprite.flags = 0;
    sprite.height = 1.0f;
    sprite.width = 1.0f;
    slide -= FLOOR(slide / 768.0f) * 768.0f;
    slide -= 1472.0f;
    x = screen.x + slide * SIN(-sprite.angle);
    y = screen.y + slide * COS(-sprite.angle);
    if (D_16D938.textures != 0) {
        func_00118B08(&sprite, &D_00165CE8[1], x, y, 1.0f / 65530.0f);
        func_00118B08(&sprite, &D_00165CE8[2], x, y, 1.0f / 65532.0f);
        sprite.angle = 0;
        func_00118B08(&sprite, &D_00165CE8[0], 0.0f, 0.0f, 1.0f / 65534.0f);
        END();
    }
    if (D_0016D950 != 0) {
        (*(s32 (**)(s32)) 0x100A14)(D_0016D950);
        if (D_0016D954 != NULL) {
            tint.c.a = D_0016D954->a * 255.0f;
            tint.c.r = D_0016D954->r * 255.0f;
            tint.c.g = D_0016D954->g * 255.0f;
            tint.c.b = D_0016D954->b * 255.0f;
            if (D_0016D954->a < 1.0f) {
                ALPHA(1);
            } else {
                ALPHA(0);
            }
            TEXTURE(0, tint.all);
        } else {
            ALPHA(0);
            TEXTURE(0, 0xFFFFFFFF);
        }
        func_00118B08(&sprite, &D_00165CE8[0], 0.0f, 0.0f, 1.0f / 65534.0f);
        sprite.angle = D_001656E8.roll;
        func_00118B08(&sprite, &D_00165CE8[1], x, y, 1.0f / 65530.0f);
        func_00118B08(&sprite, &D_00165CE8[2], x, y, 1.0f / 65532.0f);
        END();
    }
}

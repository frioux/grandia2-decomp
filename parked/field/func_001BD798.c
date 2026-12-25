/* Score 3639, 24 bytes short: control flow and calls match; -16.0 is kept in a saved register where the disc loads it for each call, and the first stores are ordered differently. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    u8 unk0[0x1E];
    s16 hp;
    u8 unk20[2];
    s16 mp;
    u8 unk24[2];
    s16 sp;
    u8 unk28[0x3F];
    u8 status;
    u8 unk68[4];
} Chara;

typedef struct {
    f32 x, y, width, height;
    u32 color[4];
} Gradient;

typedef struct {
    u8 unk0[0x10];
    f32 x;
    f32 y;
    u8 unk18[8];
} Panel;

typedef struct {
    u8 unk0[0x19];
    s8 flash;
    u8 unk1A[2];
} Record; /* 0x1C bytes */

typedef struct {
    u16 flags;
    u8 unk2[0xE];
    Record records[1];
} Party;

typedef struct {
    f32 a, r, g, b;
} Argb;

static inline void InitPoly(NJS_POINT2COL *poly, void *p, void *col, void *tex) {
    poly->p = p;
    poly->col = col;
    poly->tex = tex;
    poly->num = 4;
}

#define njSetConstantMaterial (*(void (**)(Argb *))0x100980)
#define sysMemcpy ((void *(*)(void *, void *, s32))*(s32 *)0x1019A0)

extern NJS_TEXANIM D_00240F80;
extern Panel D_00237978[];
extern NJS_TEXLIST D_002397B8;
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXANIM D_002410E0[];
extern NJS_TEXANIM D_00241E68[];
extern s32 D_0023739C;
extern s32 D_002373A0[];
extern Chara *D_0023A360;
extern Party *D_0023A3A8;
extern volatile s32 D_002378C0; /* the frame count */
extern s32 func_00192360(s32 flag);
extern u32 func_001BEC90(f32 hue);
extern void func_001BC248(Gradient *gradient);
extern void func_001BE7E0(s32 value, f32 pri, NJS_SPRITE *sprite, s32 arg2, u8 digits);
extern void func_001C9288(Chara *chara, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

#define Hue(i) (((D_002378C0 + (i) * 0x20) % 2) * 0.5f * 65536.0f)

/* each member's panel: face, the three gauges' figures and the states they are in */
void func_001BD798(void) {
    Chara chara;
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = D_00240F80;
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    u32 colors[4];
    s32 tex[4];
    Gradient gradient;
    Argb material;
    Panel *panel = D_00237978;
    s32 i;
    s32 index;
    s32 member;
    Record *record;

    InitPoly(&poly, points, colors, tex);
    material.b = material.g = material.r = material.a = 1.0f;
    njSetConstantMaterial(&material);
    sprite.tlist = &D_002397D0;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    for (i = 0, index = 0; i < D_0023739C; i++, index++, panel++) {
        member = D_002373A0[index];
        sysMemcpy(&chara, &D_0023A360[member], 0x6C);
        func_001C9288(&chara, 0, 0, 0, 3);
        sprite.tlist = &D_002397B8;
        sprite.tanim = &anim;
        sprite.p.x = panel->x + 0.0f;
        sprite.p.y = panel->y + 4.0f;
        if (func_00192360(0x8DF) != 0) {
            anim.texid = 0;
        } else {
            anim.texid = index;
        }
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        record = &D_0023A3A8->records[member];
        if ((D_0023A3A8->flags >> member) & 1) {
            record->flash = 15;
        }
        if (record->flash > 0) {
            gradient.x = sprite.p.x;
            gradient.y = sprite.p.y;
            gradient.width = gradient.height = 64.0f;
            gradient.color[0] = func_001BEC90(Hue(0)) & 0x80FFFFFF;
            gradient.color[1] = func_001BEC90(Hue(1)) & 0x80FFFFFF;
            gradient.color[2] = func_001BEC90(Hue(2)) & 0x80FFFFFF;
            gradient.color[3] = func_001BEC90(Hue(3)) & 0x80FFFFFF;
            func_001BC248(&gradient);
            record->flash--;
        }
        sprite.p.x = panel->x + 64.0f;
        sprite.p.y = panel->y + 0.0f;
        sprite.tanim = D_002410E0;
        sprite.tlist = &D_002397D0;
        DrawSprite2D(&sprite, 13, -16.0f, 0x22);
        sprite.p.x += 32.0f;
        func_001BE7E0(chara.hp, -16.0f, &sprite, 1, 4);
        sprite.p.x = panel->x + 64.0f;
        sprite.p.y = panel->y + 24.0f;
        DrawSprite2D(&sprite, 14, -16.0f, 0x22);
        sprite.p.x += 32.0f;
        func_001BE7E0(chara.mp, -16.0f, &sprite, 1, 4);
        sprite.p.x = panel->x + 64.0f;
        sprite.p.y = panel->y + 48.0f;
        DrawSprite2D(&sprite, 15, -16.0f, 0x22);
        sprite.p.x += 32.0f;
        func_001BE7E0(chara.sp, -16.0f, &sprite, 1, 4);
        sprite.p.x = panel->x + 4.0f;
        sprite.p.y = panel->y + 72.0f;
        sprite.tlist = &D_002397D0;
        sprite.tanim = D_00241E68;
        if (chara.status & 0x80) {
            sprite.p.x += 24.0f;
            DrawSprite2D(&sprite, 7, -16.0f, 0x22);
        } else {
            if (chara.status & 0x10) {
                DrawSprite2D(&sprite, 4, -16.0f, 0x22);
            } else if (chara.status & 1) {
                DrawSprite2D(&sprite, 0, -16.0f, 0x22);
            }
            sprite.p.x += 24.0f;
            if (chara.status & 0x20) {
                DrawSprite2D(&sprite, 5, -16.0f, 0x22);
            }
            sprite.p.x += 24.0f;
            if (chara.status & 0x40) {
                DrawSprite2D(&sprite, 6, -16.0f, 0x22);
            }
        }
    }
}

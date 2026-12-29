#include "common.h"
#include "slots.h"

#undef njGetTextureNumFn
#define njGetTextureNumFn ((s32 (*)(void)) * (s32 *)njGetTextureNumSlot)
#undef njQuadTextureEndFn
#define njQuadTextureEndFn ((void (*)(void)) * (s32 *)njQuadTextureEndSlot)
#undef njQuadTextureStartFn
#define njQuadTextureStartFn ((void (*)(s32)) * (s32 *)njQuadTextureStartSlot)
#undef njSetQuadTextureFn
#define njSetQuadTextureFn ((void (*)(s32, u32)) * (s32 *)njSetQuadTextureSlot)
#undef njSetTextureFn
#define njSetTextureFn ((s32 (*)(void *)) * (s32 *)njSetTextureSlot)
#undef njSetTextureNumFn
#define njSetTextureNumFn ((s32 (*)(s32)) * (s32 *)njSetTextureNumSlot)

typedef struct {
    u8 unk0[0x20];
} Glyph;

typedef struct {
    f32 sy;
    f32 sx;
    s32 unk8;
    s32 unkC;
    u8 pad[0x10];
} Scale;

typedef struct {
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Uv;

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    Uv uv;
} Rect;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 ax;
    f32 ay;
    f32 bx;
    f32 by;
    f32 unk1C;
    f32 cx;
    f32 cy;
    f32 u;
    f32 unk30;
    f32 v;
    f32 w;
} Banner;

typedef union {
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } c;
    u32 word;
} Rgba;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Vertex;

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 y;
    f32 alpha;
} Box;

typedef struct {
    s32 kind;
    u8 unk4[0x74];
    s8 foe;
} Data;

typedef struct {
    u8 unk0[0xC];
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 unk24[0x78];
    s32 status;
    u8 unkA0[0x44];
    s32 bonusE4;
    s32 bonusE8;
    s32 bonusEC;
    s32 bonusF0;
    u8 unkF4[0x38];
    s32 charge;
} Sheet;

typedef struct {
    s32 id;
    u8 unk4[0x54];
    s32 target;
    u8 unk5C[0xC4];
    Data *data;
    Sheet sheet;
} Actor;

typedef struct {
    s32 id;
    u8 unk4[0x11C];
    Data *data;
    u8 unk124[0x130];
} Unit;

typedef struct {
    s32 state;
    u8 unk4[4];
    f32 slide;
    u8 unkC[4];
    Actor *actor;
    u8 unk14[0x18];
    u8 texture[8];
    Box box;
} Window;

extern Window *btlCaption;
extern Unit btlUnits[];
extern u8 btlFxTexList[];
extern void *btlMenuTexList;
extern void *btlMenuTextures;
extern Glyph btlCaptionGaugeLabels[];
extern Glyph btlStatusIconSprites[];
extern Glyph btlStatusSprite01[];
extern Glyph btlStatusSprite10[];
extern Glyph btlStatusSprite02[];
extern Glyph btlStatusSprite04[];
extern Glyph btlStatusSprite08[];
extern Glyph btlStatusSprite20[];
extern Glyph btlStatusSprite40[];
extern Glyph btlCaptionTargetLabel[];
extern Glyph btlCaptionStatLabel0[];
extern Glyph btlCaptionStatLabel1[];
extern Glyph btlCaptionStatLabel2[];
extern Glyph btlCaptionStatLabel3[];
extern Glyph btlCaptionDropStarSprite[];
extern Glyph btlCharNameSprites[];
extern Glyph btlEnemyNameSprites[];
extern Glyph btlCaptionPlusSprite[];
extern Glyph btlCaptionMinusSprite[];
extern Uv btlCaptionSlashUv[];
extern Glyph btlCaptionPortraitSprites[];
extern void WindowDraw(Box *);
extern void BtlDrawNumber(s32, s32, Rect *, Uv *, f32);
extern void BtlSpriteDraw(Scale *, Glyph *, f32, f32, f32);

#define DrawBanner ((void (*)(Banner *)) * (s32 *)njDrawQuadTextureExSlot)
#define DrawRect ((void (*)(Rect *, f32)) * (s32 *)njDrawQuadTextureSlot)
#define SCALE 0.625f

void BtlCaptionDraw(void) {
    Window *w;
    Actor *actor;
    Box *box;
    Sheet *sheet;
    Banner banner;
    Rect rect;
    Scale scale;
    Vertex v[6];
    Rgba rgba;
    f32 off;
    s32 color;
    Uv *uv;

    w = btlCaption;
    if (w == 0 || w->state < 0x10 || w->state >= 0x20) {
        return;
    }
    color = 0xFFFFFF;
    box = &w->box;
    WindowDraw(box);
    actor = w->actor;
    color |= (s32)(box->alpha * 255.0f) << 24;
    njSetTextureFn(w->texture);
    sheet = &actor->sheet;
    njQuadTextureStartFn(1);
    njSetQuadTextureFn(0, color);
    if (actor->id >= 4) {
        banner.cx = banner.cy = banner.unk30 = banner.v = banner.ay = 0.0f;
        banner.u = 0.84375f;
        banner.w = 0.75f;
        banner.ax = 216.0f;
        banner.bx = -8.0f;
        banner.by = 24.0f;
        banner.x = box->x + w->slide + 8.0f;
        banner.y = 268.0f;
        banner.z = SCALE;
        DrawBanner(&banner);
    }
    njSetQuadTextureFn(1, color);
    rect.uv.u1 = 0.84375f;
    rect.uv.v1 = 0.75f;
    rect.uv.u0 = 0.0f;
    rect.uv.v0 = 0.0f;
    rect.x1 = box->x + 224.0f;
    rect.x0 = rect.x1 - 216.0f;
    rect.y0 = box->y + 104.0f;
    rect.y1 = rect.y0 + 24.0f;
    DrawRect(&rect, SCALE);
    njSetTextureFn(btlFxTexList);
    njSetQuadTextureFn(4, color);
    uv = btlCaptionSlashUv;
    rect.uv = *uv;
    rect.x0 = box->x + 84.0f;
    rect.y0 = box->y + 0.0f;
    rect.x1 = rect.x0 + 12.0f;
    rect.y1 = rect.y0 + 24.0f;
    DrawRect(&rect, 5.0f / 7.0f);
    if (actor->id < 4) {
        rect.y0 = box->y + 0.0f + 24.0f;
        rect.y1 = rect.y0 + 24.0f;
        DrawRect(&rect, 5.0f / 7.0f);
        rect.y0 = box->y + 0.0f + 48.0f;
        rect.y1 = rect.y0 + 24.0f;
        DrawRect(&rect, 5.0f / 7.0f);
        rect.x0 = box->x + 84.0f;
        rect.y0 = box->y + 0.0f + 24.0f;
        BtlDrawNumber(sheet->unk18, -4, &rect, uv - 23, 5.0f / 7.0f);
        rect.x0 += 12.0f;
        BtlDrawNumber(sheet->unk14, 4, &rect, uv - 23, 5.0f / 7.0f);
        rect.x0 = box->x + 84.0f;
        rect.y0 = box->y + 0.0f + 48.0f;
        BtlDrawNumber(sheet->unk20, -4, &rect, uv - 23, 5.0f / 7.0f);
        rect.x0 += 12.0f;
        BtlDrawNumber(sheet->unk1C, 4, &rect, uv - 23, 5.0f / 7.0f);
    }
    rect.x0 = box->x + 84.0f;
    rect.y0 = box->y + 0.0f;
    BtlDrawNumber(sheet->unk10, -4, &rect, uv - 23, 5.0f / 7.0f);
    rect.x0 += 12.0f;
    BtlDrawNumber(sheet->unkC, 4, &rect, uv - 23, 5.0f / 7.0f);
    scale.unk8 = 0;
    scale.unkC = 0;
    scale.sx = 1.0f;
    scale.sy = 1.0f;
    njSetQuadTextureFn(3, color);
    BtlSpriteDraw(&scale, btlCaptionTargetLabel, box->x + 224.0f - 80.0f, box->y + 104.0f - 16.0f, SCALE);
    if (btlUnits[actor->target].id < 4) {
        njSetTextureFn(btlMenuTextures);
        njSetQuadTextureFn(3, color);
        BtlSpriteDraw(&scale, &btlCharNameSprites[btlUnits[actor->target].data->kind], box->x + 224.0f, box->y + 104.0f, SCALE);
    } else {
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, &btlEnemyNameSprites[btlUnits[actor->target].data->foe], box->x + 224.0f, box->y + 104.0f, SCALE);
    }
    njSetTextureFn(btlMenuTextures);
    njSetQuadTextureFn(3, color);
    BtlSpriteDraw(&scale, btlCaptionGaugeLabels, box->x + 4.0f, box->y + 8.0f, SCALE);
    if (actor->id < 4) {
        BtlSpriteDraw(&scale, &btlCaptionGaugeLabels[1], box->x + 4.0f, box->y + 8.0f + 24.0f, SCALE);
        BtlSpriteDraw(&scale, &btlCaptionGaugeLabels[2], box->x + 4.0f, box->y + 8.0f + 48.0f, SCALE);
    }
    if (sheet->bonusE4 != 0) {
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, btlCaptionStatLabel0, box->x + 152.0f, box->y + 0.0f, SCALE);
        njSetQuadTextureFn(3, color);
        if (sheet->bonusE4 >= 0) {
            BtlSpriteDraw(&scale, btlCaptionPlusSprite, box->x + 152.0f + 36.0f, box->y + 0.0f, SCALE);
            BtlSpriteDraw(&scale, btlCaptionPlusSprite - 14 + sheet->bonusE4, box->x + 152.0f + 48.0f, box->y + 0.0f, SCALE);
        } else {
            BtlSpriteDraw(&scale, btlCaptionMinusSprite, box->x + 152.0f + 36.0f, box->y + 0.0f, SCALE);
            BtlSpriteDraw(&scale, btlCaptionMinusSprite - 15 - sheet->bonusE4, box->x + 152.0f + 48.0f, box->y + 0.0f, SCALE);
        }
    }
    if (sheet->bonusE8 != 0) {
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, btlCaptionStatLabel1, box->x + 152.0f + 56.0f, box->y + 0.0f, SCALE);
        njSetQuadTextureFn(3, color);
        if (sheet->bonusE8 >= 0) {
            BtlSpriteDraw(&scale, btlCaptionPlusSprite, box->x + 152.0f + 92.0f, box->y + 0.0f, SCALE);
            BtlSpriteDraw(&scale, btlCaptionPlusSprite - 14 + sheet->bonusE8, box->x + 152.0f + 104.0f, box->y + 0.0f, SCALE);
        } else {
            BtlSpriteDraw(&scale, btlCaptionMinusSprite, box->x + 152.0f + 92.0f, box->y + 0.0f, SCALE);
            BtlSpriteDraw(&scale, btlCaptionMinusSprite - 15 - sheet->bonusE8, box->x + 152.0f + 104.0f, box->y + 0.0f, SCALE);
        }
    }
    if (sheet->bonusEC != 0) {
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, btlCaptionStatLabel2, box->x + 152.0f, box->y + 0.0f + 32.0f, SCALE);
        njSetQuadTextureFn(3, color);
        if (sheet->bonusEC >= 0) {
            BtlSpriteDraw(&scale, btlCaptionPlusSprite, box->x + 152.0f + 36.0f, box->y + 0.0f + 32.0f, SCALE);
            BtlSpriteDraw(
                &scale, btlCaptionPlusSprite - 14 + sheet->bonusEC, box->x + 152.0f + 48.0f, box->y + 0.0f + 32.0f, SCALE);
        } else {
            BtlSpriteDraw(&scale, btlCaptionMinusSprite, box->x + 152.0f + 36.0f, box->y + 0.0f + 32.0f, SCALE);
            BtlSpriteDraw(
                &scale, btlCaptionMinusSprite - 15 - sheet->bonusEC, box->x + 152.0f + 48.0f, box->y + 0.0f + 32.0f, SCALE);
        }
    }
    if (sheet->bonusF0 != 0) {
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, btlCaptionStatLabel3, box->x + 152.0f + 56.0f, box->y + 0.0f + 32.0f, SCALE);
        njSetQuadTextureFn(3, color);
        if (sheet->bonusF0 >= 0) {
            BtlSpriteDraw(&scale, btlCaptionPlusSprite, box->x + 152.0f + 92.0f, box->y + 0.0f + 32.0f, SCALE);
            BtlSpriteDraw(
                &scale, btlCaptionPlusSprite - 14 + sheet->bonusF0, box->x + 152.0f + 104.0f, box->y + 0.0f + 32.0f, SCALE);
        } else {
            BtlSpriteDraw(&scale, btlCaptionMinusSprite, box->x + 152.0f + 92.0f, box->y + 0.0f + 32.0f, SCALE);
            BtlSpriteDraw(
                &scale, btlCaptionMinusSprite - 15 - sheet->bonusF0, box->x + 152.0f + 104.0f, box->y + 0.0f + 32.0f, SCALE);
        }
    }
    njSetQuadTextureFn(1, color);
    off = 0.0f;
    if (sheet->status & 0x91) {
        if (sheet->status & 0x80) {
            BtlSpriteDraw(&scale, btlStatusIconSprites, box->x + 4.0f + 12.0f + off, box->y + 76.0f + 24.0f, SCALE);
        } else if (sheet->status & 0x10) {
            BtlSpriteDraw(&scale, btlStatusSprite10, box->x + 4.0f + 12.0f + off, box->y + 76.0f + 24.0f, SCALE);
        } else if (sheet->status & 1) {
            BtlSpriteDraw(&scale, btlStatusSprite01, box->x + 4.0f + 12.0f + off, box->y + 76.0f + 24.0f, SCALE);
        }
        off += 24.0f;
    }
    if (sheet->status & 6) {
        if (sheet->status & 4) {
            BtlSpriteDraw(&scale, btlStatusSprite04, box->x + 4.0f + 12.0f + off, box->y + 76.0f + 24.0f, SCALE);
        } else if (sheet->status & 2) {
            BtlSpriteDraw(&scale, btlStatusSprite02, box->x + 4.0f + 12.0f + off, box->y + 76.0f + 24.0f, SCALE);
        }
        off += 24.0f;
    }
    if (sheet->status & 8) {
        BtlSpriteDraw(&scale, btlStatusSprite08, box->x + 4.0f + 12.0f + off, box->y + 76.0f + 24.0f, SCALE);
        off += 24.0f;
    }
    if (sheet->status & 0x20) {
        BtlSpriteDraw(&scale, btlStatusSprite20, box->x + 4.0f + 12.0f + off, box->y + 76.0f + 24.0f, SCALE);
        off += 24.0f;
    }
    if (sheet->status & 0x40) {
        BtlSpriteDraw(&scale, btlStatusSprite40, box->x + 4.0f + 12.0f + off, box->y + 76.0f + 24.0f, SCALE);
    }
    if (actor->id < 4) {
        njSetQuadTextureFn(2, color);
        BtlSpriteDraw(&scale, &btlCaptionPortraitSprites[actor->data->kind], box->x + w->slide, 268.0f, SCALE);
    } else if (sheet->charge > 0xFFFF) {
        njSetTextureFn(btlFxTexList);
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, btlCaptionDropStarSprite, box->x + 164.0f, box->y + 60.0f, SCALE);
        if (sheet->charge > 0x1FFFF) {
            BtlSpriteDraw(&scale, btlCaptionDropStarSprite, box->x + 164.0f + 28.0f, box->y + 60.0f, SCALE);
            if (sheet->charge > 0x2FFFF) {
                BtlSpriteDraw(&scale, btlCaptionDropStarSprite, box->x + 164.0f + 56.0f, box->y + 60.0f, SCALE);
            }
        }
    }
    njQuadTextureEndFn();
    if (actor->id < 4) {
        njSetTextureFn(btlMenuTexList);
        v[0].u = v[1].u = 1.0f;
        v[2].u = v[3].u = 0.6f;
        v[4].u = v[5].u = 0.0f;
        v[0].v = v[2].v = v[4].v = 0.0f;
        v[1].v = v[3].v = v[5].v = 1.0f;
        v[0].x = v[1].x = box->x + 128.0f;
        v[2].x = v[3].x = box->x + 128.0f + 51.2f;
        v[4].x = v[5].x = box->x + 128.0f + 128.0f;
        v[0].y = v[2].y = v[4].y = box->y + 0.0f;
        v[1].y = v[3].y = v[5].y = box->y + 0.0f + 128.0f;
        v[0].z = v[1].z = v[2].z = v[3].z = v[4].z = v[5].z = 0.5012531f;
        v[0].color = v[1].color = 0x808080;
        rgba.c.r = 0x80;
        rgba.c.g = 0x80;
        rgba.c.b = 0x80;
        rgba.c.a = box->alpha * 192.0f;
        v[2].color = v[3].color = v[4].color = v[5].color = rgba.word;
        njSetTextureNumFn(actor->id);
        ((void (*)(Vertex *, s32, s32, s32)) * (s32 *)njDrawTextureSlot)(v, 6, njGetTextureNumFn(), 1);
    }
}

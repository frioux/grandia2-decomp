/* The caption window of a unit: opening, naming the action, drawing the sheet of a target. */
#include "common.h"
#include "btl_caption.h"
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
#define DrawBanner ((void (*)(Banner *)) * (s32 *)njDrawQuadTextureExSlot)
#define DrawRect ((void (*)(Rect *, f32)) * (s32 *)njDrawQuadTextureSlot)
#define SCALE 0.625f

typedef struct {
    u8 data[0x30];
} TexInfo;

typedef struct {
    u8 unk0[0x12];
} Name;

typedef struct {
    u8 unk0[0x2];
    u8 name[0x6A];
} Move;

typedef struct {
    u8 name[0x50];
} Item;

typedef struct {
    u8 unk0[0x20];
} Glyph;

typedef struct {
    f32 sy;
    f32 sx;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x10];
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

/* the sheet of an enemy, as far as its name */
typedef struct {
    u8 unk0[0x78];
    s8 nameSprite;
} EnemyNameData;

/* a unit's sheet of numbers, which begins at its name */
typedef struct {
    u8 unk0[0xC];
    s32 maxHealth;
    s32 health;
    s32 maxPoints;
    s32 points;
    s32 maxPoints2;
    s32 points2;
    u8 unk24[0x78];
    s32 status;
    u8 unkA0[0x44];
    s32 boosts[4];
    u8 unkF4[0x38];
    s32 stars;
} UnitSheet;

extern void *BattleAlloc(s32);
extern Move *gPartyMoves;
extern Item *gItems;
extern u8 D_001694C2[];
extern u8 D_001694D4[];
extern u8 D_00169420[];
extern u8 D_00168B20[][0x12];
extern void TextRender(u8 *, s32, s32);
extern void BattleFree(void *);
extern Actor btlUnits[];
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
extern void WindowDraw(Panel *);
extern void BtlDrawNumber(s32, s32, Rect *, Uv *, f32);
extern void BtlSpriteDraw(Scale *, Glyph *, f32, f32, f32);

void BtlCaptionInit(void) {
    btlCaption = 0;
}

/* the colours of a unit's caption: by character for the party */
void ActionPopupSetColours(Panel *panel, Actor *actor) {
    if (actor->index < 4) {
        switch (((MemberData *)actor->data)->character) {
            case 1:
                panel->top[0].color = panel->top[1].color = 0xC0000010;
                panel->bottom[0].color = panel->bottom[1].color = 0x80402080;
                break;
            case 2:
                panel->top[0].color = panel->top[1].color = 0xC00C0C0C;
                panel->bottom[0].color = panel->bottom[1].color = 0x80606060;
                break;
            case 3:
                panel->top[0].color = panel->top[1].color = 0xC0200000;
                panel->bottom[0].color = panel->bottom[1].color = 0x80A03030;
                break;
            case 5:
                panel->top[0].color = panel->top[1].color = 0xC0101000;
                panel->bottom[0].color = panel->bottom[1].color = 0x80808020;
                break;
            case 6:
                panel->top[0].color = panel->top[1].color = 0xC0101000;
                panel->bottom[0].color = panel->bottom[1].color = 0x80806040;
                break;
            case 4:
            case 7:
            default:
                panel->top[0].color = panel->top[1].color = 0xC0002000;
                panel->bottom[0].color = panel->bottom[1].color = 0x8040A020;
                break;
        }
    } else {
        panel->top[0].color = panel->top[1].color = 0xE0000020;
        panel->bottom[0].color = panel->bottom[1].color = 0xA04020A0;
    }
}

/* Makes the popup of an actor, or restarts it for a new one. */
void BtlCaptionShow(Actor *actor, s32 hidden) {
    Caption *popup = btlCaption;

    if (popup == 0) {
        TexInfo info;
        CaptionTexName *name;
        Panel *panel;
        u32 *pixels;
        s32 i;

        btlCaption = BattleAlloc(0x60);
        popup = btlCaption;
        panel = &popup->panel;
        popup->state = 0;
        panel->width = 256.0f;
        panel->height = 128.0f;
        panel->z = -2.0f;
        panel->kind = 0;
        panel->alpha = 0.0f;
        popup->hidden = hidden;
        popup->actor = actor;
        pixels = ((u32 * (*)(s32)) * (s32 *)memAllocSlot)(0x4000);
        *pixels = 0;
        ((void (*)(TexInfo *, u32 *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(&info, pixels, 0x8902, 0x100, 0x20);
        name = popup->names;
        popup->list.names = name;
        popup->list.count = 2;
        for (i = 2; i > 0; i--, name++) {
            ((void (*)(CaptionTexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                name, &info, i + 0x120, 0x40800000);
        }
        ((s32 (*)(CaptionTexList *)) * (s32 *)njLoadTextureSlot)(&popup->list);
        ((void (*)(void *)) * (s32 *)memFreeSlot)(pixels);
    } else if (popup->actor != actor) {
        popup->hidden = hidden;
        popup->actor = actor;
        popup->state = 0;
    }
}

void BtlCaptionClose(void) {
    if (btlCaption != 0) {
        btlCaption->state = 0x20;
    }
}

void BtlCaptionUpdate(void) {
    Caption *popup = btlCaption;
    Panel *panel;
    Actor *actor;
    s32 action;
    f32 ease;

    if (popup == 0) {
        return;
    }
    panel = &popup->panel;
    switch (popup->state) {
    case 0:
        panel->alpha = 0.0f;
        ActionPopupSetColours(panel, popup->actor);
        popup->time = 0;
        popup->state++;
    case 1:
        if (++popup->time >= 4) {
            njSetTexture(&popup->list);
            if (popup->actor->index >= 4) {
                TextRender((u8 *)popup->actor->name, 0, 0x112);
            }
            actor = popup->actor;
            action = actor->life < 0x80 ? actor->queued : actor->life;
            if (actor->index < 4) {
                if ((u32)(action - 0xA0) < 3) {
                    TextRender(gPartyMoves[actor->command].name, 1, 0x12);
                } else if (action == 0xA3) {
                    TextRender(gItems[actor->command].name, 1, 0x12);
                } else if (actor->health <= 0) {
                    TextRender(D_001694C2, 1, 0x12);
                } else {
                    TextRender(D_00168B20[action], 1, 0x12);
                }
            } else {
                if (actor->skill >= 5) {
                    TextRender(D_00169420, 1, 0x12);
                } else if (popup->hidden != 0) {
                    TextRender(D_001694D4, 1, 0x12);
                } else {
                    TextRender((u8 *)&((MemberData *)actor->data)->skills[actor->skill], 1, 0x12);
                }
            }
            popup->state = 0x10;
        }
        break;
    case 0x10:
        popup->state++;
        panel->x = 24.0f;
        popup->time = 0;
    case 0x11:
        if (++popup->time >= 0x11) {
            panel->y = 304.0f;
            panel->alpha = 1.0f;
            popup->state++;
            popup->slide = 0.0f;
        } else {
            ease = njSin(popup->time << 10);
            panel->y = 304.0f - (1.0f - ease) * 64.0f;
            panel->alpha = popup->time * 0.0625f;
            popup->slide = -((0x10 - popup->time) * 8.0f);
        }
        break;
    case 0x20:
        popup->time = 0;
        popup->state++;
    case 0x21:
        if (++popup->time >= 4) {
            njReleaseTexture(&popup->list);
            BattleFree(popup);
            btlCaption = 0;
        }
        break;
    }
}

void BtlCaptionDraw(void) {
    Caption *w;
    Actor *actor;
    UnitSheet *sheet;
    Panel *box;
        Banner banner;
    Rect rect;
    Scale scale;
    Vertex v[6];
    Rgba rgba;
    f32 off;
    s32 color;
    Uv *uv;

    w = btlCaption;
    if (w == 0 || (s32)w->state < 0x10 || (s32)w->state >= 0x20) {
        return;
    }
    color = 0xFFFFFF;
    box = &w->panel;
    WindowDraw(box);
    actor = w->actor;
    color |= (s32)(box->alpha * 255.0f) << 24;
    njSetTextureFn(&w->list);
    sheet = (UnitSheet *)&actor->name;
    njQuadTextureStartFn(1);
    njSetQuadTextureFn(0, color);
    if (actor->index >= 4) {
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
    if (actor->index < 4) {
        rect.y0 = box->y + 0.0f + 24.0f;
        rect.y1 = rect.y0 + 24.0f;
        DrawRect(&rect, 5.0f / 7.0f);
        rect.y0 = box->y + 0.0f + 48.0f;
        rect.y1 = rect.y0 + 24.0f;
        DrawRect(&rect, 5.0f / 7.0f);
        rect.x0 = box->x + 84.0f;
        rect.y0 = box->y + 0.0f + 24.0f;
        BtlDrawNumber(sheet->points, -4, &rect, uv - 23, 5.0f / 7.0f);
        rect.x0 += 12.0f;
        BtlDrawNumber(sheet->maxPoints, 4, &rect, uv - 23, 5.0f / 7.0f);
        rect.x0 = box->x + 84.0f;
        rect.y0 = box->y + 0.0f + 48.0f;
        BtlDrawNumber(sheet->points2, -4, &rect, uv - 23, 5.0f / 7.0f);
        rect.x0 += 12.0f;
        BtlDrawNumber(sheet->maxPoints2, 4, &rect, uv - 23, 5.0f / 7.0f);
    }
    rect.x0 = box->x + 84.0f;
    rect.y0 = box->y + 0.0f;
    BtlDrawNumber(sheet->health, -4, &rect, uv - 23, 5.0f / 7.0f);
    rect.x0 += 12.0f;
    BtlDrawNumber(sheet->maxHealth, 4, &rect, uv - 23, 5.0f / 7.0f);
    scale.unk8 = 0;
    scale.unkC = 0;
    scale.sx = 1.0f;
    scale.sy = 1.0f;
    njSetQuadTextureFn(3, color);
    BtlSpriteDraw(&scale, btlCaptionTargetLabel, box->x + 224.0f - 80.0f, box->y + 104.0f - 16.0f, SCALE);
    if (btlUnits[actor->target].index < 4) {
        njSetTextureFn(btlMenuTextures);
        njSetQuadTextureFn(3, color);
        BtlSpriteDraw(&scale, &btlCharNameSprites[((MemberData *)btlUnits[actor->target].data)->character], box->x + 224.0f, box->y + 104.0f, SCALE);
    } else {
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, &btlEnemyNameSprites[((EnemyNameData *)btlUnits[actor->target].data)->nameSprite], box->x + 224.0f, box->y + 104.0f, SCALE);
    }
    njSetTextureFn(btlMenuTextures);
    njSetQuadTextureFn(3, color);
    BtlSpriteDraw(&scale, btlCaptionGaugeLabels, box->x + 4.0f, box->y + 8.0f, SCALE);
    if (actor->index < 4) {
        BtlSpriteDraw(&scale, &btlCaptionGaugeLabels[1], box->x + 4.0f, box->y + 8.0f + 24.0f, SCALE);
        BtlSpriteDraw(&scale, &btlCaptionGaugeLabels[2], box->x + 4.0f, box->y + 8.0f + 48.0f, SCALE);
    }
    if (sheet->boosts[0] != 0) {
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, btlCaptionStatLabel0, box->x + 152.0f, box->y + 0.0f, SCALE);
        njSetQuadTextureFn(3, color);
        if (sheet->boosts[0] >= 0) {
            BtlSpriteDraw(&scale, btlCaptionPlusSprite, box->x + 152.0f + 36.0f, box->y + 0.0f, SCALE);
            BtlSpriteDraw(&scale, btlCaptionPlusSprite - 14 + sheet->boosts[0], box->x + 152.0f + 48.0f, box->y + 0.0f, SCALE);
        } else {
            BtlSpriteDraw(&scale, btlCaptionMinusSprite, box->x + 152.0f + 36.0f, box->y + 0.0f, SCALE);
            BtlSpriteDraw(&scale, btlCaptionMinusSprite - 15 - sheet->boosts[0], box->x + 152.0f + 48.0f, box->y + 0.0f, SCALE);
        }
    }
    if (sheet->boosts[1] != 0) {
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, btlCaptionStatLabel1, box->x + 152.0f + 56.0f, box->y + 0.0f, SCALE);
        njSetQuadTextureFn(3, color);
        if (sheet->boosts[1] >= 0) {
            BtlSpriteDraw(&scale, btlCaptionPlusSprite, box->x + 152.0f + 92.0f, box->y + 0.0f, SCALE);
            BtlSpriteDraw(&scale, btlCaptionPlusSprite - 14 + sheet->boosts[1], box->x + 152.0f + 104.0f, box->y + 0.0f, SCALE);
        } else {
            BtlSpriteDraw(&scale, btlCaptionMinusSprite, box->x + 152.0f + 92.0f, box->y + 0.0f, SCALE);
            BtlSpriteDraw(&scale, btlCaptionMinusSprite - 15 - sheet->boosts[1], box->x + 152.0f + 104.0f, box->y + 0.0f, SCALE);
        }
    }
    if (sheet->boosts[2] != 0) {
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, btlCaptionStatLabel2, box->x + 152.0f, box->y + 0.0f + 32.0f, SCALE);
        njSetQuadTextureFn(3, color);
        if (sheet->boosts[2] >= 0) {
            BtlSpriteDraw(&scale, btlCaptionPlusSprite, box->x + 152.0f + 36.0f, box->y + 0.0f + 32.0f, SCALE);
            BtlSpriteDraw(
                &scale, btlCaptionPlusSprite - 14 + sheet->boosts[2], box->x + 152.0f + 48.0f, box->y + 0.0f + 32.0f, SCALE);
        } else {
            BtlSpriteDraw(&scale, btlCaptionMinusSprite, box->x + 152.0f + 36.0f, box->y + 0.0f + 32.0f, SCALE);
            BtlSpriteDraw(
                &scale, btlCaptionMinusSprite - 15 - sheet->boosts[2], box->x + 152.0f + 48.0f, box->y + 0.0f + 32.0f, SCALE);
        }
    }
    if (sheet->boosts[3] != 0) {
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, btlCaptionStatLabel3, box->x + 152.0f + 56.0f, box->y + 0.0f + 32.0f, SCALE);
        njSetQuadTextureFn(3, color);
        if (sheet->boosts[3] >= 0) {
            BtlSpriteDraw(&scale, btlCaptionPlusSprite, box->x + 152.0f + 92.0f, box->y + 0.0f + 32.0f, SCALE);
            BtlSpriteDraw(
                &scale, btlCaptionPlusSprite - 14 + sheet->boosts[3], box->x + 152.0f + 104.0f, box->y + 0.0f + 32.0f, SCALE);
        } else {
            BtlSpriteDraw(&scale, btlCaptionMinusSprite, box->x + 152.0f + 92.0f, box->y + 0.0f + 32.0f, SCALE);
            BtlSpriteDraw(
                &scale, btlCaptionMinusSprite - 15 - sheet->boosts[3], box->x + 152.0f + 104.0f, box->y + 0.0f + 32.0f, SCALE);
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
    if (actor->index < 4) {
        njSetQuadTextureFn(2, color);
        BtlSpriteDraw(&scale, &btlCaptionPortraitSprites[((MemberData *)actor->data)->character], box->x + w->slide, 268.0f, SCALE);
    } else if (sheet->stars > 0xFFFF) {
        njSetTextureFn(btlFxTexList);
        njSetQuadTextureFn(1, color);
        BtlSpriteDraw(&scale, btlCaptionDropStarSprite, box->x + 164.0f, box->y + 60.0f, SCALE);
        if (sheet->stars > 0x1FFFF) {
            BtlSpriteDraw(&scale, btlCaptionDropStarSprite, box->x + 164.0f + 28.0f, box->y + 60.0f, SCALE);
            if (sheet->stars > 0x2FFFF) {
                BtlSpriteDraw(&scale, btlCaptionDropStarSprite, box->x + 164.0f + 56.0f, box->y + 60.0f, SCALE);
            }
        }
    }
    njQuadTextureEndFn();
    if (actor->index < 4) {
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
        njSetTextureNumFn(actor->index);
        ((void (*)(Vertex *, s32, s32, s32)) * (s32 *)njDrawTextureSlot)(v, 6, njGetTextureNumFn(), 1);
    }
}

s32 BtlCaptionIsClosed(void) {
    return btlCaption == 0;
}

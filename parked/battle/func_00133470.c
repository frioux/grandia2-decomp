#include "common.h"
#include "slots.h"

/* Parked: score 3605. The turn-order bar, as real C; size matches, constants and s-registers differ. */
#pragma cc 991111-01

typedef struct {
    f32 scaleX, scaleY;
    s32 angle;
    u32 flags;
    u32 colour;
    u8 specular[4];
} Style00133470;

typedef struct {
    f32 f[8];
} Frame00133470;

typedef struct {
    f32 x0, y0, x1, y1;
    f32 u0, v0, u1, v1;
} Quad00133470;

typedef struct {
    s32 id;
    u8 pad4[0x74];
    s8 kind;                    /* +0x78 */
} Info00133470;

typedef struct {
    u8 pad0[0x48];
    s32 state;                  /* +0x48 */
    u8 pad4C[0xC];
    s32 target;                 /* +0x58 */
    u8 pad5C[0x64];
    s32 phase;                  /* +0xC0 */
    f32 time;                   /* +0xC4 */
    u8 padC8[0x58];
    Info00133470 *info;         /* +0x120 */
    u8 pad124[0x130];
} Unit00133470;

typedef struct {
    f32 flash;                  /* +0x0 */
    s32 current;                /* +0x4 */
    s32 mask;                   /* +0x8 */
    u8 padC[8];
    f32 y;                      /* +0x14 */
} Bar00133470;

extern Unit00133470 D_00161B18_[] asm("btlUnits");
extern Bar00133470 btlIpGauge;
extern s32 btlFrameCount;
extern u8 btlFxTexList;
extern u8 *btlMenuTextures;
extern f32 btlUnitBlend[];
extern Frame00133470 btlIpBarSprites[];
extern Frame00133470 btlIpIconFrameSprite;
extern Frame00133470 btlCharNameSprites[];
extern Frame00133470 btlEnemyNameSprites[];
extern void BtlSpriteDraw(Style00133470 *, Frame00133470 *, f32, f32, f32);
extern void BtlSpriteDrawStrip(Style00133470 *, Frame00133470 *, f32, f32, f32);
extern f32 fabsf(f32);

#define SetTexture  (*(void (**)(void *))njSetTextureSlot)
#define SetBlendColour (*(void (**)(u32))njSetQuadTextureColorSlot)
#define SetBlend    (*(void (**)(s32))njTextureFilterModeSlot)
#define DrawQuad    (*(void (**)(Quad00133470 *, f32))njDrawQuadTextureSlot)

static inline void SetQuad(Quad00133470 *q, f32 x0, f32 y0, f32 x1, f32 y1, f32 u, f32 v0, f32 w, f32 v1) {
    q->x0 = x0;
    q->y0 = y0;
    q->x1 = x1;
    q->y1 = y1;
    q->u0 = u;
    q->v0 = v0;
    q->u1 = q->u0 + w;
    q->v1 = v1;
}

void IpTurnBarDraw(void) {
    Quad00133470 quad;
    Style00133470 style;
    Unit00133470 *unit;
    Unit00133470 *other;
    f32 alpha;
    f32 x;
    f32 depth;
    f32 y;
    f32 t;
    s32 i;
    s32 j;
    s32 v;

    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 0xA);
    SetTexture(&btlFxTexList);
    njQuadTextureStart(1);
    njSetQuadTexture(6, 0xFFFFFFFF);
    SetQuad(&quad, 312.0f, btlIpGauge.y + 408.0f - 14.0f, 612.0f, btlIpGauge.y + 408.0f - 14.0f + 7.0f, (f32) (-(btlFrameCount * 2) & 0xFF) * 0.00390625f, 0.75390625f, 4.0f, 0.9921875f);
    DrawQuad(&quad, 0.3846154f);
    y = btlIpGauge.y + 408.0f + 7.0f;
    quad.y0 = y;
    quad.y1 = y + 7.0f;
    DrawQuad(&quad, 0.3846154f);
    y = btlIpGauge.y + 408.0f - 6.0f;
    quad.x0 = 512.0f;
    quad.x1 = 612.0f;
    quad.y0 = y;
    quad.y1 = y + 12.0f;
    quad.u0 = (f32) (btlFrameCount * -5 & 0xFF) * 0.00390625f;
    quad.v0 = 0.50390625f;
    quad.u1 = quad.u0 + 2.0f;
    quad.v1 = 0.7421875f;
    DrawQuad(&quad, 0.3846154f);
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njQuadTextureStart(1);
    njSetQuadTexture(5, 0xFFFFFFFF);
    style.scaleX = style.scaleY = 1.0f;
    style.angle = 0;
    style.flags = 0;
    style.colour = 0xFFFFFFFF;
    BtlSpriteDraw(&style, &btlIpBarSprites[3], 312.0f, btlIpGauge.y + 408.0f, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[4], 312.0f, btlIpGauge.y + 408.0f, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[5], 312.0f, btlIpGauge.y + 408.0f, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[6], 312.0f, btlIpGauge.y + 408.0f, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[7], 312.0f, btlIpGauge.y + 408.0f, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[8], 312.0f, btlIpGauge.y + 408.0f, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[9], 312.0f, btlIpGauge.y + 408.0f, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[0], 496.0f, btlIpGauge.y + 408.0f, 0.3875969f);
    BtlSpriteDraw(&style, &btlIpBarSprites[1], 596.0f, btlIpGauge.y + 408.0f, 0.3875969f);
    BtlSpriteDraw(&style, &btlIpBarSprites[2], 312.0f, btlIpGauge.y + 408.0f, 0.3875969f);
    if (btlIpGauge.flash > 0.0f) {
        njQuadTextureEnd();
        SetBlend(1);
        njQuadTextureStart(1);
        njSetQuadTexture(5, 0xFFFFFFFF);
        t = btlIpGauge.flash;
        style.scaleX = style.scaleY = t * t * 4.0f + 1.0f;
        SetBlendColour((u32) (t * 3221225472.0f) | 0xFFFFFF);
        BtlSpriteDraw(&style, &btlIpBarSprites[0], 496.0f, btlIpGauge.y + 408.0f, 0.4166667f);
        t = btlIpGauge.flash;
        style.scaleX = style.scaleY = t * t * 6.0f + 1.0f;
        SetBlendColour((u32) (t * 1610612736.0f) | 0xFFFFFF);
        BtlSpriteDraw(&style, &btlIpBarSprites[0], 496.0f, btlIpGauge.y + 408.0f, 0.4201681f);
        SetBlendColour(0xFFFFFFFF);
        style.scaleX = style.scaleY = 1.0f;
        njQuadTextureEnd();
        SetBlend(0);
        njQuadTextureStart(1);
    }
    for (i = 0, unit = D_00161B18_; i < 12; i++, unit++) {
        if (unit->state >= 0x40) {
            alpha = 1.0f;
            x = unit->time;
            switch (unit->phase) {
            case 0:
                if (x < 0.0f) {
                    x = 0.0f;
                }
                break;
            case 1:
                if (x < 0.0f) {
                    alpha += x * 0.015625f;
                } else if (300.0f < x) {
                    alpha -= (x - 300.0f) * 0.015625f;
                }
                break;
            case 2:
                if (x < 200.0f) {
                    x = 200.0f;
                }
                break;
            }
            njSetQuadTexture(5, (u32) (alpha * 4278190080.0f) | 0xFFFFFF);
            x += 312.0f;
            if (i < 4) {
                depth = -2.56f;
                if (i == btlIpGauge.current) {
                    depth = -2.3999999f;
                } else if (i == D_00161B18_[btlIpGauge.current].target) {
                    depth = -2.3799999f;
                } else {
                    for (j = 0, other = D_00161B18_; j < 4; j++, other++) {
                        if (other->state >= 0x40 && other->time < unit->time) {
                            depth += 0.02f;
                        }
                    }
                }
                BtlSpriteDraw(&style, &btlIpIconFrameSprite, x, btlIpGauge.y + 408.0f, -1.0f / (depth - 0.01f));
                SetTexture(btlMenuTextures);
                njSetQuadTexture(3, (u32) (alpha * 4278190080.0f) | 0xFFFFFF);
                if (i == btlIpGauge.current) {
                    style.scaleX = style.scaleY = 1.25f - njCos(btlFrameCount << 10) * 0.25f;
                }
                if (btlUnitBlend[i] > 0.0f) {
                    v = btlUnitBlend[i] * 255.0f;
                    style.specular[0] = style.specular[1] = style.specular[2] = v;
                    goto lit;
                } else if (btlIpGauge.current < 4 && (btlIpGauge.mask >> i & 1)) {
                    v = fabsf(njSin(btlFrameCount << 10)) * 240.0f;
                    style.specular[0] = 0;
                    style.specular[1] = 0;
                    style.specular[2] = v;
                lit:
                    njQuadTextureEnd();
                    BtlSpriteDrawStrip(&style, &btlCharNameSprites[unit->info->id], x - 26.0f, btlIpGauge.y + 408.0f + 16.0f, -1.0f / depth);
                    njQuadTextureStart(1);
                } else {
                    BtlSpriteDraw(&style, &btlCharNameSprites[unit->info->id], x - 26.0f, btlIpGauge.y + 408.0f + 16.0f, -1.0f / depth);
                }
                style.scaleX = style.scaleY = 1.0f;
                SetTexture(&btlFxTexList);
            } else {
                depth = -2.56f;
                if (i == D_00161B18_[btlIpGauge.current].target) {
                    depth = -2.3799999f;
                }
                for (j = 4, other = &D_00161B18_[4]; j < 12; j++, other++) {
                    if (other->state >= 0x40 && other->time < unit->time) {
                        depth += 0.02f;
                    }
                }
                style.flags = 2;
                BtlSpriteDraw(&style, &btlIpIconFrameSprite, x, btlIpGauge.y + 408.0f - 40.0f, -1.0f / (depth - 0.01f));
                style.flags = 0;
                njSetQuadTexture(1, (u32) (alpha * 4278190080.0f) | 0xFFFFFF);
                if (btlUnitBlend[i] > 0.0f) {
                    v = btlUnitBlend[i] * 255.0f;
                    style.specular[0] = style.specular[1] = style.specular[2] = v;
                    njQuadTextureEnd();
                    BtlSpriteDrawStrip(&style, &btlEnemyNameSprites[unit->info->kind], x - 26.0f, btlIpGauge.y + 408.0f - 40.0f, -1.0f / depth);
                    njQuadTextureStart(1);
                } else {
                    BtlSpriteDraw(&style, &btlEnemyNameSprites[unit->info->kind], x - 26.0f, btlIpGauge.y + 408.0f - 40.0f, -1.0f / depth);
                }
            }
        }
    }
    btlIpGauge.mask = 0;
    njQuadTextureEnd();
}

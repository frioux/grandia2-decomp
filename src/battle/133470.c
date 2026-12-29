#include "common.h"
#include "slots.h"

/* Parked: score 3605. The turn-order bar, as real C; size matches, constants and s-registers differ. */

typedef struct {
    f32 scaleX, scaleY;
    s32 angle;
    u32 flags;
    u32 colour;
    u8 specular[4];
} SpriteStyle;

typedef struct {
    f32 f[8];
} SpriteFrame;

typedef struct {
    f32 x0, y0, x1, y1;
    f32 u0, v0, u1, v1;
} TexQuad;

typedef struct {
    s32 id;
    u8 pad4[0x74];
    s8 kind; /* +0x78 */
} TurnBarInfo;

typedef struct {
    u8 pad0[0x48];
    s32 state; /* +0x48 */
    u8 pad4C[0xC];
    s32 target; /* +0x58 */
    u8 pad5C[0x64];
    s32 phase; /* +0xC0 */
    f32 time;  /* +0xC4 */
    u8 padC8[0x58];
    TurnBarInfo *info; /* +0x120 */
    u8 pad124[0x130];
} TurnBarUnit;

typedef struct {
    f32 flash;   /* +0x0 */
    s32 current; /* +0x4 */
    s32 mask;    /* +0x8 */
    u8 padC[8];
    f32 y; /* +0x14 */
} TurnBar;

extern TurnBarUnit btlUnits[];
extern TurnBar btlIpGauge;
extern s32 btlFrameCount;
extern u8 btlFxTexList[];
extern u8 *btlMenuTextures;
extern f32 btlUnitBlend[];
extern const SpriteFrame btlIpBarSprites[];
extern const SpriteFrame btlIpIconFrameSprite;
extern const SpriteFrame btlCharNameSprites[];
extern const SpriteFrame btlEnemyNameSprites[];
extern void BtlSpriteDraw(SpriteStyle *, const SpriteFrame *, f32, f32, f32);
extern void BtlSpriteDrawStrip(SpriteStyle *, const SpriteFrame *, f32, f32, f32);
extern f32 fabsf(f32);

#define SetTexture (*(void (**)(void *))njSetTextureSlot)
#define SetBlendColour (*(void (**)(u32))njSetQuadTextureColorSlot)
#define SetBlend (*(void (**)(s32))njTextureFilterModeSlot)
#define DrawQuad (*(void (**)(TexQuad *, f32))njDrawQuadTextureSlot)

/* the line the bar is drawn on; it slides in and out with the gauge */
#define BAR_Y (btlIpGauge.y + 408.0f)

/* The bar along the bottom with every unit at its place in time: the party
 * above the line, the enemies below; the actor and its target in front. */
void IpTurnBarDraw(void) {
    TexQuad quad;
    SpriteStyle style;
    TurnBarUnit *unit;
    f32 alpha;
    f32 x;
    f32 depth;
    s32 i;

    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 0xA);
    SetTexture(btlFxTexList);
    njQuadTextureStart(1);
    njSetQuadTexture(6, 0xFFFFFFFF);
    quad.u0 = (f32)(-(btlFrameCount * 2) & 0xFF) * 0.00390625f;
    quad.u1 = quad.u0 + 4.0f;
    quad.v0 = 0.75390625f;
    quad.v1 = 0.9921875f;
    quad.x0 = 312.0f;
    quad.x1 = 612.0f;
    quad.y0 = BAR_Y - 14.0f;
    quad.y1 = quad.y0 + 7.0f;
    DrawQuad(&quad, 0.3846154f);
    quad.y0 = BAR_Y + 7.0f;
    quad.y1 = quad.y0 + 7.0f;
    DrawQuad(&quad, 0.3846154f);
    quad.u0 = (f32)(btlFrameCount * -5 & 0xFF) * 0.00390625f;
    quad.v0 = 0.50390625f;
    quad.u1 = quad.u0 + 2.0f;
    quad.v1 = 0.7421875f;
    quad.x0 = 512.0f;
    quad.y0 = BAR_Y - 6.0f;
    quad.x1 = 612.0f;
    quad.y1 = quad.y0 + 12.0f;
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
    BtlSpriteDraw(&style, &btlIpBarSprites[3], 312.0f, BAR_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[4], 312.0f, BAR_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[5], 312.0f, BAR_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[6], 312.0f, BAR_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[7], 312.0f, BAR_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[8], 312.0f, BAR_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[9], 312.0f, BAR_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[0], 496.0f, BAR_Y, 0.3875969f);
    BtlSpriteDraw(&style, &btlIpBarSprites[1], 596.0f, BAR_Y, 0.3875969f);
    BtlSpriteDraw(&style, &btlIpBarSprites[2], 312.0f, BAR_Y, 0.3875969f);
    if (btlIpGauge.flash > 0.0f) {
        njQuadTextureEnd();
        SetBlend(1);
        njQuadTextureStart(1);
        njSetQuadTexture(5, 0xFFFFFFFF);
        style.scaleX = style.scaleY = btlIpGauge.flash * btlIpGauge.flash * 4.0f + 1.0f;
        SetBlendColour((u32)(btlIpGauge.flash * 3221225472.0f) | 0xFFFFFF);
        BtlSpriteDraw(&style, &btlIpBarSprites[0], 496.0f, BAR_Y, 0.4166667f);
        style.scaleX = style.scaleY = btlIpGauge.flash * btlIpGauge.flash * 6.0f + 1.0f;
        SetBlendColour((u32)(btlIpGauge.flash * 1610612736.0f) | 0xFFFFFF);
        BtlSpriteDraw(&style, &btlIpBarSprites[0], 496.0f, BAR_Y, 0.4201681f);
        SetBlendColour(0xFFFFFFFF);
        style.scaleX = style.scaleY = 1.0f;
        njQuadTextureEnd();
        SetBlend(0);
        njQuadTextureStart(1);
    }
    for (unit = btlUnits, i = 0; i < 12; i++, unit++) {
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
            njSetQuadTexture(5, (u32)(alpha * 4278190080.0f) | 0xFFFFFF);
            x += 312.0f;
            if (i < 4) {
                depth = -2.56f;
                if (i == btlIpGauge.current) {
                    depth = -2.3999999f;
                } else if (i == btlUnits[btlIpGauge.current].target) {
                    depth = -2.3799999f;
                } else {
                    TurnBarUnit *other;
                    s32 j;

                    for (j = 0, other = btlUnits; j < 4; j++, other++) {
                        if (other->state >= 0x40 && unit->time > other->time) {
                            depth += 0.02f;
                        }
                    }
                }
                BtlSpriteDraw(&style, &btlIpIconFrameSprite, x, BAR_Y, -1.0f / (depth - 0.01f));
                SetTexture(btlMenuTextures);
                njSetQuadTexture(3, (u32)(alpha * 4278190080.0f) | 0xFFFFFF);
                if (i == btlIpGauge.current) {
                    style.scaleX = style.scaleY = 1.25f - njCos(btlFrameCount << 10) * 0.25f;
                }
                if (btlUnitBlend[i] > 0.0f) {
                    style.specular[2] = style.specular[1] = style.specular[0] = btlUnitBlend[i] * 255.0f;
                    njQuadTextureEnd();
                    BtlSpriteDrawStrip(
                        &style, &btlCharNameSprites[unit->info->id], x - 26.0f, BAR_Y + 16.0f, -1.0f / depth);
                    njQuadTextureStart(1);
                } else if (btlIpGauge.current < 4 && (btlIpGauge.mask >> i & 1)) {
                    s32 v = fabsf(njSin(btlFrameCount << 10)) * 240.0f;
                    style.specular[0] = 0;
                    style.specular[1] = 0;
                    style.specular[2] = v;
                    njQuadTextureEnd();
                    BtlSpriteDrawStrip(
                        &style, &btlCharNameSprites[unit->info->id], x - 26.0f, BAR_Y + 16.0f, -1.0f / depth);
                    njQuadTextureStart(1);
                } else {
                    BtlSpriteDraw(&style, &btlCharNameSprites[unit->info->id], x - 26.0f, BAR_Y + 16.0f, -1.0f / depth);
                }
                style.scaleX = style.scaleY = 1.0f;
                SetTexture(btlFxTexList);
            } else {
                TurnBarUnit *other;
                s32 j;

                depth = -2.56f;
                if (i == btlUnits[btlIpGauge.current].target) {
                    depth = -2.3799999f;
                }
                for (j = 4, other = &btlUnits[4]; j < 12; j++, other++) {
                    if (other->state >= 0x40 && unit->time > other->time) {
                        depth += 0.02f;
                    }
                }
                style.flags = 2;
                BtlSpriteDraw(&style, &btlIpIconFrameSprite, x, BAR_Y - 40.0f, -1.0f / (depth - 0.01f));
                style.flags = 0;
                njSetQuadTexture(1, (u32)(alpha * 4278190080.0f) | 0xFFFFFF);
                if (btlUnitBlend[i] > 0.0f) {
                    style.specular[2] = style.specular[1] = style.specular[0] = btlUnitBlend[i] * 255.0f;
                    njQuadTextureEnd();
                    BtlSpriteDrawStrip(
                        &style, &btlEnemyNameSprites[unit->info->kind], x - 26.0f, BAR_Y - 40.0f, -1.0f / depth);
                    njQuadTextureStart(1);
                } else {
                    BtlSpriteDraw(
                        &style, &btlEnemyNameSprites[unit->info->kind], x - 26.0f, BAR_Y - 40.0f, -1.0f / depth);
                }
            }
        }
    }
    btlIpGauge.mask = 0;
    njQuadTextureEnd();
}

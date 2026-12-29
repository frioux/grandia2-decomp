/* Parked: score 140. The order in which the two fade products are built. */
#include "common.h"
#include "slots.h"

typedef struct {
    s32 id;                 /* +0x0 */
    u8 pad4[8];
    f32 alpha;              /* +0xC */
    u8 pad10[0x60];
    f32 size;               /* +0x70 */
} Unit0012D358;

typedef struct {
    u8 pad0[8];
    f32 time;               /* +0x8 */
    u8 padC[4];
} Mark0012D358;

/* BtlSpriteDraw3d's sprite and frame */
typedef struct {
    f32 width, height;
    s32 angle;
    s32 flags;
    u8 pad10[0x10];
} Sprite0012D358;

typedef struct {
    f32 width, height;
    f32 originX, originY;
    f32 u0, v0, u1, v1;
} Frame0012D358;

extern Mark0012D358 fxCastAuras[];
extern Frame0012D358 D_00165D50;
extern s32 btlFxTexList;
extern u32 __fixunssfsi(f32);
extern f32 *UnitPartPosition(s32, s32);
extern void BtlSpriteDraw3d(Sprite0012D358 *, Frame0012D358 *, f32, f32, f32, f32);

#define BLEND(a, b) njColorBlendingMode(a, b)
#define COLOUR(a) njSetQuadTexture(0x11, (__fixunssfsi(a) & 0xFF000000) | 0xFFFFFF)

void FxCastAuraDraw(Unit0012D358 *unit) {
    Mark0012D358 *mark = &fxCastAuras[unit->id];
    Sprite0012D358 sprite;
    f32 *pos;
    f32 rise;
    f32 fade;
    f32 t;
    s32 i;

    if (unit->alpha <= 0.0f) {
        return;
    }
    if (mark->time < 0.2f) {
        return;
    }
    njFogDisable();
    BLEND(0, 8);
    BLEND(1, 0xA);
    (*(void (**)(s32 *)) njSetTextureSlot)(&btlFxTexList);
    njQuadTextureStart(1);
    t = mark->time;
    if (t < 0.4f) {
        COLOUR(((t - 0.2f) * 5.0f) * (unit->alpha * 4278190080.0f));
    } else if (t > 0.8f) {
        COLOUR(unit->alpha * 4278190080.0f * ((1.0f - t) * 5.0f));
    } else {
        COLOUR(unit->alpha * 4278190080.0f);
    }
    pos = UnitPartPosition(unit->id, 1);
    sprite.flags = 0;
    sprite.height = 1.0f;
    sprite.width = 1.0f;
    if (unit->id < 4) {
        D_00165D50.u0 = 0.0f;
        D_00165D50.u1 = 0.49609375f;
    } else {
        D_00165D50.u0 = 0.5f;
        D_00165D50.u1 = 0.99609375f;
    }
    t = mark->time;
    if (t < 0.9f) {
        fade = t * 1.1111112f;
        rise = (unit->size * 0.5f + 150.0f) * (1.0f - fade * fade * fade) + 20.0f;
    } else {
        rise = (1.0f - njSin((s32) ((t - 0.9f) * 10.0f * 16384.0f))) * 20.0f;
    }
    if (mark->time < 0.85f) {
        D_00165D50.height = unit->size * 0.5f + 150.0f + 20.0f - rise;
    } else {
        D_00165D50.height = (unit->size * 0.5f + 150.0f + 20.0f - rise) * njCos((s32) ((mark->time - 0.85f) * 2.0f * 16384.0f));
    }
    sprite.angle = 0;
    D_00165D50.originY = D_00165D50.height + rise + unit->size * 0.2f;
    for (i = 0; i < 7; i++) {
        BtlSpriteDraw3d(&sprite, &D_00165D50, pos[0], pos[1], pos[2], 0.0f);
        sprite.angle += 0x2492;
    }
    sprite.angle = 0x1249;
    D_00165D50.height *= 0.7f;
    D_00165D50.originY = D_00165D50.height + rise + unit->size * 0.2f;
    for (i = 0; i < 7; i++) {
        BtlSpriteDraw3d(&sprite, &D_00165D50, pos[0], pos[1], pos[2], 0.0f);
        sprite.angle += 0x2492;
    }
    njQuadTextureEnd();
    BLEND(0, 8);
    BLEND(1, 6);
    njFogEnable();
}

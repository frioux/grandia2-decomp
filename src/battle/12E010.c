#include "common.h"
#include "slots.h"

extern u32 __fixunssfsi(f32);

typedef struct {
    f32 width;
    f32 height;
    s32 unk8;
    s32 unkC;
    s32 unk10[4];
} Sprite0012E010;

typedef struct {
    s32 used;
    f32 alpha;
    f32 rise;
    f32 size;
} Puff0012E010;

typedef struct {
    s32 id;
    u8 pad4[8];
    f32 fade;               /* +0xC */
    u8 pad10[0x70];
    f32 x, y, z;            /* +0x80 */
} Unit0012E010;

extern f32 fxStatusIconAlpha[];
extern void *btlMenuTextures;
extern s32 btlFrameCount;
extern Puff0012E010 fxStatusIconsFrom1[][8];
extern u8 btlStatusIconSprites[];
extern f32 BtlUnitTop(s32);
extern void BtlSpriteDraw3d(Sprite0012E010 *, void *, f32, f32, f32, f32);

/* Draws the seven bubbles rising over a unit. */
void FxStatusIconsDraw(Unit0012E010 *unit) {
    Sprite0012E010 sprite;
    Puff0012E010 *puff;
    s32 i;
    f32 top;

    if (unit->fade <= 0.0f) {
        return;
    }
    if (fxStatusIconAlpha[unit->id] <= 0.0f) {
        return;
    }
        njQuadTextureStart(1);
        njSetTexture(btlMenuTextures);
        njSetQuadTexture(1, 0xFFFFFFFF);
        sprite.unk8 = 0;
        sprite.unkC = 0;
        puff = fxStatusIconsFrom1[unit->id];
        top = BtlUnitTop(unit->id);
        for (i = 1; i < 8; i++, puff++) {
            if (puff->used != 0) {
                sprite.width = sprite.height = puff->size + puff->size;
                njSetQuadTexture(1, (__fixunssfsi(puff->alpha * 4278190080.0f * unit->fade * fxStatusIconAlpha[unit->id]) & 0xFF000000) | 0xFFFFFF);
                BtlSpriteDraw3d(&sprite, btlStatusIconSprites + i * 0x20, unit->x,
                              top + puff->rise + njSin((btlFrameCount << 10) - i * 0x3000) * 8.0f,
                              unit->z, 0.0f);
            }
        }
        njQuadTextureEnd();
}

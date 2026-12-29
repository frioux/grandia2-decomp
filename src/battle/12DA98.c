#include "common.h"
#include "slots.h"

extern u32 __fixunssfsi(f32);

typedef struct {
    f32 width;
    f32 height;
    s32 unk8;
    s32 unkC;
    s32 unk10[4];
} Sprite0012DA98;

typedef struct {
    f32 size;
    f32 x, y, z;
    f32 rise;               /* +0x10 */
} Mote0012DA98;

typedef struct {
    u8 pad0[0xC];
    Mote0012DA98 *mote;
} Cloud0012DA98;

typedef struct {
    s32 id;
    u8 pad4[8];
    f32 fade;               /* +0xC */
} Unit0012DA98;

extern Cloud0012DA98 fxCastAuras[];
extern u8 btlFxTexList[];
extern u8 fxCastMoteSprite[];
extern void BtlSpriteDraw3d(Sprite0012DA98 *, void *, f32, f32, f32, f32);

/* Draws the thirty-two motes rising around a unit. */
void FxCastMotesDraw(Unit0012DA98 *unit) {
    Sprite0012DA98 sprite;
    Mote0012DA98 *mote;
    Cloud0012DA98 *cloud;
    s32 i;

    cloud = &fxCastAuras[unit->id];
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture(btlFxTexList);
    njQuadTextureStart(1);
    njSetQuadTexture(7, (__fixunssfsi(unit->fade * 4278190080.0f) & 0xFF000000) | 0xFFFFFF);
    mote = cloud->mote;
    sprite.unk8 = 0;
    sprite.unkC = 0;
    for (i = 31; i >= 0; i--, mote++) {
        if (mote->size <= 0.0f) {
            continue;
        }
            if (mote->rise > 120.0f) {
                sprite.width = sprite.height = mote->size * (320.0f - mote->rise) * 0.005f;
            } else {
                sprite.width = sprite.height = mote->size;
            }
            BtlSpriteDraw3d(&sprite, fxCastMoteSprite, mote->x, mote->y + mote->rise, mote->z, 0.0f);
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}

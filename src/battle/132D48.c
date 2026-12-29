#include "common.h"
#include "slots.h"

extern s32 SePlay(s32, s32);

typedef struct {
    u8 pad0[4];
    s32 bounces;
    u8 pad8[8];
    f32 velocity;
    u8 pad14[4];
    f32 height;
} Bouncer;

/* A value that falls, bounces back at a quarter of the speed and comes to
 * rest at 0.1, with sound 9 on the first landing. */
void BtlDropItemUpdate(Bouncer *b) {
    f32 height = b->height;
    f32 velocity = b->velocity;

    if (height != 0.1f || velocity != 0.0f) {
        f32 fallen = velocity - 1.0f;
        f32 next = height + fallen;

        b->velocity = fallen;
        b->height = next;
        if (next <= 0.1f) {
            f32 rebound;

            if (b->bounces == 0) {
                SePlay(9, 0);
                b->bounces++;
            }
            rebound = b->velocity * -0.25f;
            b->velocity = rebound;
            if (rebound <= 1.0f) {
                b->height = 0.1f;
                b->velocity = 0.0f;
            } else {
                b->height = 0.2f - b->height;
            }
        }
    }
}

typedef struct {
    f32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 ambient[3];         /* +0x10, the middle one scales by unk0 */
    f32 unk1C;
    u8 pad20[0x1C];
    f32 direction[3];       /* +0x3C */
} Light00132E38;

typedef struct {
    s32 id;
    u8 pad4[0x10];
    f32 x, y, z;            /* +0x14 */
} Unit00132E38;

typedef struct {
    u8 pad0[8];
    f32 x, y, z;
} Model00132E38;

typedef struct {
    u8 pad0[0x40];
    u32 colour[3];
} View00132E38;

extern Light00132E38 btlLight;
extern Model00132E38 *btlDropItemModels[];
extern u8 btlShadowTexList[];
extern f32 envShadowMatrix[];
extern View00132E38 envStageParam;
extern void *btlDropItemTexList;
extern void DrawViewSet(s32);

/* Draws the model of a unit with the stage's lights, and its shadow. */
void BtlDropItemDraw(Unit00132E38 *unit) {
    f32 direction[4];
    Model00132E38 *model;

    njSetTexture(btlDropItemTexList);
    njCnkSetSimpleLightColor(btlLight.ambient[1], btlLight.ambient[2], btlLight.unk1C);
    njCnkSetSimpleLightIntensity(btlLight.ambient[0] * btlLight.unk0, btlLight.unk8);
    (*(s32 (**)(s32, f32 *, f32 *))njCalcVectorSlot)(0, btlLight.direction, direction);
    njCnkSetSimpleLight(direction[0], direction[1], direction[2]);
    model = btlDropItemModels[unit->id];
    model->x = unit->x;
    model->y = unit->y;
    model->z = unit->z;
    njCnkSimpleDrawObject(model);
    njSetTexture(btlShadowTexList);
    njPushMatrixEx();
    njMultiMatrix(0, envShadowMatrix);
    njCnkSetEasyLightColor((f32)(envStageParam.colour[0] >> 16) * 0.00390625f,
                                          (f32)(envStageParam.colour[1] >> 8) * 0.00390625f,
                                          (f32)envStageParam.colour[2] * 0.00390625f);
    njCnkSetEasyLightIntensity(0.0f, 1.0f);
    njCnkSetEasyLight(0.0f, 0.0f, 1.0f);
    (*(void (**)(Model00132E38 *))njCnkEasyDrawObjectSlot)(btlDropItemModels[unit->id]);
    njPopMatrixEx();
    DrawViewSet(0);
}

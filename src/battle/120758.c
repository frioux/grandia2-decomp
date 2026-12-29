#include "common.h"
#include "slots.h"
#include "battle.h"
#include "btl_actor.h"

typedef struct {
    u8 pad0[0x20];
    void *model;
    void *texture;          /* +0x24 */
} Object001207F8;

typedef struct {
    u8 pad0[8];
    f32 place[3];           /* +0x8 */
    s32 turn[3];            /* +0x14 */
} Model001207F8;

typedef struct {
    f32 fade;
    Object001207F8 *object; /* +0x4 */
    s32 motion;             /* +0x8 */
    f32 frame;              /* +0xC */
    f32 place[3];           /* +0x10 */
    s32 turn[3];            /* +0x1C */
    s32 flags;              /* +0x28 */
    f32 colour[3];          /* +0x2C */
} Ghost001207F8;

extern Ghost001207F8 fxAfterimageSnap;
extern u8 btlShadowTexList[];
extern void DrawViewSet(s32);

void BtlSparksUpdate(void) {
    s32 *var_s0;
    f32 temp_f0;
    f32 temp_f1;
    s32 var_s1;
    var_s1 = 0;
    var_s0 = (s32 *)btlSparks;
    do {
        if ((*((s32 *) (((u8 *) var_s0) + 0))) != 0) {
            (*((s32 (**)(s32)) (((u8 *) var_s0) + 0x18)))(var_s1);
        }
        var_s1 += 1;
        var_s0 += 8;
    }
    while (var_s1 < 0x10);
    temp_f1 = fxAfterimageSnap.fade;
    if (temp_f1 > 0.0f) {
        temp_f0 = temp_f1 - 0.0625f;
        fxAfterimageSnap.fade = temp_f0;
        if (temp_f0 < 0.0f) {
            fxAfterimageSnap.fade = 0.0f;
        }
    }
}

/* Runs the effect slots, then draws the fading copy of an object. */
void BtlSparksDraw(void) {
    f32 colour[4];
    f32 white[4];
    Model001207F8 *model;
    s32 i;
    Ghost001207F8 *ghost;

    for (i = 0; i < 16; i++) {
        if (btlSparks[i].data != NULL) {
            btlSparks[i].update(i);
        }
    }
    if (fxAfterimageSnap.fade > 0.0f) {
        ghost = &fxAfterimageSnap;
        njControl3D(0x920);
        njSetConstantAttr(0xFFFFFFFF, 0x800);
        colour[1] = colour[2] = colour[3] = 0.0f;
        colour[0] = ghost->fade - 1.0f;
        njSetConstantMaterial(colour);
        model = ghost->object->model;
        model->place[0] = ghost->place[0];
        model->turn[0] = ghost->turn[0];
        model->place[1] = ghost->place[1];
        model->turn[1] = ghost->turn[1];
        model->place[2] = ghost->place[2];
        model->turn[2] = ghost->turn[2];
        if (ghost->flags & 2) {
            njSetTexture(btlShadowTexList);
        } else {
            njSetTexture(ghost->object->texture);
        }
        if (ghost->flags & 1) {
            njCnkSetEasyLightColor(ghost->colour[0], ghost->colour[1], ghost->colour[2]);
            njCnkSetEasyLightIntensity(0.0f, 1.0f);
            njCnkSetEasyLight(0.0f, 0.0f, 1.0f);
            njCnkEasyDrawMotion(ghost->object->model, ghost->motion, ghost->frame);
            DrawViewSet(0);
        } else {
            njCnkSetEasyMultiLight(1);
            njCnkSetEasyMultiLightSwitch(1, 0);
            njCnkSetEasyMultiAmbient(ghost->colour[0], ghost->colour[1], ghost->colour[2]);
            njCnkSetEasyMultiLightMatrices();
            njCnkEasyMultiDrawMotion(ghost->object->model, ghost->motion, ghost->frame);
        }
        white[0] = white[1] = white[2] = white[3] = 1.0f;
        njSetConstantMaterial(white);
        njControl3D(0x100);
    }
}

typedef struct {
    f32 life;
    f32 fade;
    f32 x, y, z;            /* +0x8 */
    f32 vx, vy, vz;         /* +0x14 */
} Spark00120A80;

typedef struct {
    s32 state;
    Spark00120A80 sparks[8];
} Burst00120A80;

extern void BattleFree(void *);

#define RANDOM ((f32)syRand() * (1.0f / 32768.0f))

/* Throws out and ages the sparks of one burst, freeing it when all are dead. */
void BtlSparkBurstUpdate(s32 slot) {
    Burst00120A80 *burst = btlSparks[slot].data;
    Spark00120A80 *spark;
    s32 i;
    s32 j;
    Spark00120A80 *other;

    switch (burst->state) {
    case 0:
        for (i = 0, spark = burst->sparks; i < 8; i++, spark++) {
            spark->life = 1.0f;
            spark->fade = 1.0f / 60.0f - RANDOM * (0.3f / 60.0f);
            spark->x = btlSparks[slot].x;
            spark->y = btlSparks[slot].y;
            spark->z = btlSparks[slot].z;
            spark->vx = (RANDOM - 0.5f) * 12.0f;
            spark->vy = RANDOM * 8.0f + 4.0f;
            spark->vz = (RANDOM - 0.5f) * 12.0f;
        }
        burst->state++;
    case 1:
        for (j = 0, other = burst->sparks; j < 8; j++, other++) {
            other->life -= other->fade;
            if (other->life < 0.0f) {
                other->life = 0.0f;
            }
            other->vy -= 0.25f;
            other->x += other->vx * other->life * other->life;
            other->y += other->vy * other->life * other->life;
            other->z += other->vz * other->life * other->life;
        }
        for (j = 0, other = burst->sparks; j < 8; j++, other++) {
            if (other->life > 0.0f) {
                break;
            }
        }
        if (j == 8) {
            BattleFree(btlSparks[slot].data);
            btlSparks[slot].data = NULL;
        }
        break;
    }
}

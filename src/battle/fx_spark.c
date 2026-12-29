/* Bursts of sparks and shards where a blow lands, and the picture of a unit
 * that fades where it was. */
#include "common.h"
#include "slots.h"
#include "btl_env.h"
#include "btl_files.h"
#include "btl_fx.h"
#include "btl_unit.h"

#define BURST_SPARKS 8
#define BURST_SHARDS 12

typedef struct {
    f32 life;               /* 1 to 0 */
    f32 fade;
    NJS_VECTOR p;           /* +0x8 */
    NJS_VECTOR v;           /* +0x14 */
} Spark;

typedef struct {
    s32 state;
    Spark sparks[BURST_SPARKS];
} SparkBurst;

/* a triangle that falls and bounces */
typedef struct {
    f32 life;
    NJS_VECTOR p;           /* +0x4 */
    NJS_VECTOR v;           /* +0x10 */
    s32 angle[3];           /* +0x1C */
    s32 spin[3];            /* +0x28 */
} Shard;

typedef struct {
    s32 state;
    Shard shards[BURST_SHARDS];
} ShardBurst;

/* a unit as it was when the picture was taken */
typedef struct {
    f32 fade;               /* 1 to 0 */
    Actor *unit;
    Motion *motion;         /* +0x8 */
    f32 frame;
    NJS_VECTOR p;           /* +0x10 */
    s32 angle[3];           /* +0x1C */
    s32 flags;              /* +0x28: SNAP_... */
    f32 r, g, b;            /* +0x2C */
} AfterimageSnap;

extern AfterimageSnap fxAfterimageSnap;
extern SpriteFrame btlSparkSprite[];
extern BtlTexList btlShadowTexList;
extern u32 __fixunssfsi(f32);

void BtlSparkBurstUpdate(s32 slot);
void SparkDraw(s32 slot);
void BtlShardBurstUpdate(s32 slot);
void BtlShardBurstDraw(s32 slot);

/* the alpha of a colour, from 0 to 1 */
#define ALPHA(level) (__fixunssfsi((level) * 4278190080.0f) & 0xFF000000)

void BtlSparksInit(void) {
    SparkEffect *effect = btlSparks;
    s32 i;

    for (i = 0; i < SPARK_EFFECTS; i++, effect++) {
        effect->work = NULL;
    }
    fxAfterimageSnap.fade = 0.0f;
}

void SparkSpawn(s32 type, NJS_VECTOR *p, s32 angle) {
    SparkEffect *effect = btlSparks;
    s32 i;
    void **work;

    for (i = 0; i < SPARK_EFFECTS; i++, effect++) {
        if (effect->work == NULL) {
            break;
        }
    }
    if (i >= SPARK_EFFECTS) {
        return;
    }
    effect->type = type;
    effect->p = *p;
    effect->angle = angle;
    switch (type) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        work = BattleAlloc(sizeof(SparkBurst));
        effect->update = BtlSparkBurstUpdate;
        effect->draw = SparkDraw;
        break;
    case SPARK_SHARDS:
        work = BattleAlloc(sizeof(ShardBurst));
        effect->update = BtlShardBurstUpdate;
        effect->draw = BtlShardBurstDraw;
        break;
    default:
        return;
    }
    *work = 0;
    effect->work = work;
}

/* Takes the picture of a unit; the colour is of the light it is drawn in, or
 * with a part above 1 the light around it. */
void FxAfterimageSnapshot(Actor *unit, s32 textured, f32 r, f32 g, f32 b) {
    AfterimageSnap *snap = &fxAfterimageSnap;

    snap->fade = 1.0f;
    snap->motion = unit->motion;
    snap->frame = unit->frame;
    snap->unit = unit;
    snap->p = unit->position;
    snap->angle[0] = unit->angleX;
    snap->angle[1] = unit->angle;
    snap->angle[2] = unit->angleZ;
    if (textured == 0) {
        snap->flags = SNAP_LIT | SNAP_SHADOW;
    } else if (r > 1.0f || g > 1.0f || b > 1.0f) {
        snap->flags = 0;
    } else {
        snap->flags = SNAP_LIT;
    }
    snap->r = r;
    snap->g = g;
    snap->b = b;
}

void BtlSparksUpdate(void) {
    s32 i;

    for (i = 0; i < SPARK_EFFECTS; i++) {
        if (btlSparks[i].work != NULL) {
            btlSparks[i].update(i);
        }
    }
    if (fxAfterimageSnap.fade > 0.0f) {
        fxAfterimageSnap.fade -= 1.0f / 16.0f;
        if (fxAfterimageSnap.fade < 0.0f) {
            fxAfterimageSnap.fade = 0.0f;
        }
    }
}

void BtlSparksDraw(void) {
    f32 color[4];
    f32 white[4];
    NJS_OBJECT *model;
    s32 i;
    AfterimageSnap *snap;

    for (i = 0; i < SPARK_EFFECTS; i++) {
        if (btlSparks[i].work != NULL) {
            btlSparks[i].draw(i);
        }
    }
    if (fxAfterimageSnap.fade > 0.0f) {
        snap = &fxAfterimageSnap;
        njControl3D(0x920);
        njSetConstantAttr(0xFFFFFFFF, 0x800);
        color[1] = color[2] = color[3] = 0.0f;
        color[0] = snap->fade - 1.0f;
        njSetConstantMaterial(color);
        model = snap->unit->model;
        model->pos.x = snap->p.x;
        model->ang[0] = snap->angle[0];
        model->pos.y = snap->p.y;
        model->ang[1] = snap->angle[1];
        model->pos.z = snap->p.z;
        model->ang[2] = snap->angle[2];
        if (snap->flags & SNAP_SHADOW) {
            njSetTexture(&btlShadowTexList);
        } else {
            njSetTexture(snap->unit->texture);
        }
        if (snap->flags & SNAP_LIT) {
            njCnkSetEasyLightColor(snap->r, snap->g, snap->b);
            njCnkSetEasyLightIntensity(0.0f, 1.0f);
            njCnkSetEasyLight(0.0f, 0.0f, 1.0f);
            njCnkEasyDrawMotion(snap->unit->model, snap->motion, snap->frame);
            DrawViewSet(0);
        } else {
            njCnkSetEasyMultiLight(1);
            njCnkSetEasyMultiLightSwitch(1, 0);
            njCnkSetEasyMultiAmbient(snap->r, snap->g, snap->b);
            njCnkSetEasyMultiLightMatrices();
            njCnkEasyMultiDrawMotion(snap->unit->model, snap->motion, snap->frame);
        }
        white[0] = white[1] = white[2] = white[3] = 1.0f;
        njSetConstantMaterial(white);
        njControl3D(0x100);
    }
}

void BtlSparkBurstUpdate(s32 slot) {
    SparkBurst *burst = btlSparks[slot].work;
    Spark *spark;
    Spark *moving;
    s32 i;
    s32 j;

    switch (burst->state) {
    case 0:
        for (i = 0, spark = burst->sparks; i < BURST_SPARKS; i++, spark++) {
            spark->life = 1.0f;
            spark->fade = 1.0f / 60.0f - RANDOM() * (0.3f / 60.0f);
            spark->p.x = btlSparks[slot].p.x;
            spark->p.y = btlSparks[slot].p.y;
            spark->p.z = btlSparks[slot].p.z;
            spark->v.x = (RANDOM() - 0.5f) * 12.0f;
            spark->v.y = RANDOM() * 8.0f + 4.0f;
            spark->v.z = (RANDOM() - 0.5f) * 12.0f;
        }
        burst->state++;
    case 1:
        for (j = 0, moving = burst->sparks; j < BURST_SPARKS; j++, moving++) {
            moving->life -= moving->fade;
            if (moving->life < 0.0f) {
                moving->life = 0.0f;
            }
            moving->v.y -= 0.25f;
            moving->p.x += moving->v.x * moving->life * moving->life;
            moving->p.y += moving->v.y * moving->life * moving->life;
            moving->p.z += moving->v.z * moving->life * moving->life;
        }
        for (j = 0, moving = burst->sparks; j < BURST_SPARKS; j++, moving++) {
            if (moving->life > 0.0f) {
                break;
            }
        }
        if (j == BURST_SPARKS) {
            BattleFree(btlSparks[slot].work);
            btlSparks[slot].work = NULL;
        }
        break;
    }
}

void SparkDraw(s32 slot) {
    SpriteStyle style;
    Spark *spark;
    s32 i;

    njSetTexture(&btlFxTexList);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    style.scaleX = style.scaleY = 1.0f;
    style.angle = 0;
    style.flags = 0;
    spark = ((SparkBurst *)btlSparks[slot].work)->sparks;
    for (i = 0; i < BURST_SPARKS; i++, spark++) {
        njSetQuadTexture(btlSparks[slot].type + 7, ALPHA(spark->life) | 0xFFFFFF);
        BtlSpriteDraw3d(&style, btlSparkSprite, spark->p.x, spark->p.y, spark->p.z, 0.0f);
    }
    njQuadTextureEnd();
}

void BtlShardBurstUpdate(s32 slot) {
    ShardBurst *burst = btlSparks[slot].work;
    Shard *shard;
    Shard *moving;
    s32 i;
    s32 j;

    switch (burst->state) {
    case 0:
        for (i = 0, shard = burst->shards; i < BURST_SHARDS; i++, shard++) {
            shard->p.x = btlSparks[slot].p.x;
            shard->p.y = btlSparks[slot].p.y;
            shard->p.z = btlSparks[slot].p.z;
            shard->v.x = (RANDOM() - 0.5f) * 8.0f;
            shard->v.y = RANDOM() * 16.0f;
            shard->v.z = (RANDOM() - 0.5f) * 8.0f;
            shard->angle[0] = shard->angle[1] = shard->angle[2] = 0;
            shard->spin[0] = (RANDOM() - 0.5f) * 16384.0f;
            shard->spin[1] = (RANDOM() - 0.5f) * 16384.0f;
            shard->spin[2] = (RANDOM() - 0.5f) * 16384.0f;
            shard->life = 1.0f;
        }
        burst->state++;
    case 1:
        for (j = 0, moving = burst->shards; j < BURST_SHARDS; j++, moving++) {
            if (moving->life < 1.0f) {
                moving->life -= 0.015f;
                if (moving->life < 0.0f) {
                    moving->life = 0.0f;
                    continue;
                }
            }
            moving->v.y -= 0.5f;
            moving->p.y += moving->v.y;
            moving->p.x += moving->v.x;
            moving->p.z += moving->v.z;
            moving->angle[0] += moving->spin[0];
            moving->angle[1] += moving->spin[1];
            moving->angle[2] += moving->spin[2];
            if (moving->p.y < 0.0f) {
                moving->p.y = -moving->p.y;
                moving->v.y *= -0.75f;
                if (moving->life >= 1.0f) {
                    moving->life = 0.985f; /* it fades from the first bounce on */
                }
            }
        }
        for (j = 0, moving = burst->shards; j < BURST_SHARDS; j++, moving++) {
            if (moving->life > 0.0f) {
                break;
            }
        }
        if (j == BURST_SHARDS) {
            BattleFree(btlSparks[slot].work);
            btlSparks[slot].work = NULL;
        }
        break;
    }
}

/* Draws the shards, brighter the more they face up, and their shadows. */
void BtlShardBurstDraw(s32 slot) {
    Shard *shard = ((ShardBurst *)btlSparks[slot].work)->shards;
    BtlColorVertex corner[3];
    f32 from[4];
    f32 glow;
    f32 y0, y1, y2;
    u32 color;
    s32 i;

    njDrawPolygon3DExStart(1);
    for (i = 0; i < BURST_SHARDS; i++, shard++) {
        if (shard->life > 0.0f) {
            njPushMatrixEx();
            njUnitMatrix(0);
            njRotateXYZ(0, shard->angle[0], shard->angle[1], shard->angle[2]);
            from[0] = from[1] = 0.0f;
            from[2] = 15.0f;
            njCalcPoint(0, from, &corner[0].x);
            from[0] = 12.975f;
            from[2] = -7.5f;
            njCalcPoint(0, from, &corner[1].x);
            from[0] = -12.975f;
            njCalcPoint(0, from, &corner[2].x);
            ((s32 (*)(void))*(s32 *)njPopMatrixExSlot)(); /* matching quirk: the type */
            y0 = corner[0].y;
            y1 = corner[1].y;
            y2 = corner[2].y;
            glow = fabsf(y0) + fabsf(y1) + fabsf(y2);
            glow = 1.0f - glow / 30.0f;
            if (glow < 0.0f) {
                glow = 0.0f;
            }
            color = (((s32)(glow * 8388608.0f) & 0xFF0000) + 0x7F0000) |
                    (((s32)(glow * 40960.0f) & 0xFF00) + 0x5F00) | ((s32)(glow * 255.0f) & 0xFF);
            color |= ALPHA(shard->life);
            corner[1].color = corner[2].color = corner[0].color = color;
            corner[0].x += shard->p.x;
            corner[0].y = y0 + shard->p.y;
            corner[0].z += shard->p.z;
            corner[1].x += shard->p.x;
            corner[1].y = y1 + shard->p.y;
            corner[1].z += shard->p.z;
            corner[2].x += shard->p.x;
            corner[2].y = y2 + shard->p.y;
            corner[2].z += shard->p.z;
            njDrawPolygon3DExSetData(corner, 3);
            corner[0].y = corner[1].y = corner[2].y = 0.01f;
            corner[1].color = corner[2].color = corner[0].color = corner[0].color & 0xFF000000;
            njDrawPolygon3DExSetData(corner, 3);
        }
    }
    njDrawPolygon3DExEnd();
}

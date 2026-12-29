/* The small effects of the fight: of blows (src/battle/fx_hit.c), sparks and
 * the picture of a unit that fades (fx_spark.c). */
#ifndef BTL_FX_H
#define BTL_FX_H

#include "btl_actor.h"
#include "btl_draw.h"

/* HitEffect.type */
#define HIT_FX_RING 1       /* a critical hit */
#define HIT_FX_SPARKS 2     /* the even ones up to 8 and 5, 7: colours and numbers of sparks */
#define HIT_FX_FLASH 3      /* a spell */

/* a spark of a hit effect */
typedef struct {
    NJS_VECTOR p;
    f32 size;               /* +0xC */
    NJS_VECTOR v;           /* +0x10 */
    s32 angle;              /* +0x1C */
    s32 spin;
} HitSpark;

/* the effect on a unit, one for each (fxHitSlots) */
typedef struct {
    s32 type;               /* 0 none */
    s32 state;
    s32 time;               /* +0x8 */
    s32 light;              /* +0xC: a point light, or -1 */
    HitSpark *sparks;       /* +0x10 */
    f32 level;              /* +0x14: 1 to 0 */
    s32 angle;              /* +0x18: from where the blow came */
    s32 roll;               /* +0x1C: random */
    NJS_VECTOR p;           /* +0x20 */
} HitEffect;

extern HitEffect fxHitSlots[BATTLE_UNITS];

extern void FxHitLoad(void *pack);
extern void FxHitInit(void);
extern void FxHitRelease(void);
extern void FxHitSpawn(s32 type, s32 unit, NJS_VECTOR *p, s32 angle);
extern void FxHitUpdate(void);
extern void FxHitDraw(void);

#define SPARK_EFFECTS 16
/* SparkEffect.type: 1 to 6 bursts by element; */
#define SPARK_SHARDS 8

/* one of the sixteen spark effects (btlSparks) */
typedef struct {
    void *work;             /* a SparkBurst or ShardBurst; NULL: free */
    s32 type;
    NJS_VECTOR p;           /* +0x8 */
    s32 angle;              /* +0x14 */
    void (*update)(s32 slot); /* +0x18 */
    void (*draw)(s32 slot);
} SparkEffect;

extern SparkEffect btlSparks[SPARK_EFFECTS];

/* AfterimageSnap.flags */
#define SNAP_LIT 1          /* one light, its colour given */
#define SNAP_SHADOW 2       /* in the shadow's texture */

extern void BtlSparksInit(void);
extern void SparkSpawn(s32 type, NJS_VECTOR *p, s32 angle);
extern void BtlSparksUpdate(void);
extern void BtlSparksDraw(void);
extern void FxAfterimageSnapshot(Actor *unit, s32 textured, f32 r, f32 g, f32 b);

extern void FxAfterimageStart(Actor *unit, s32 frames, s32 count);
extern void FxAfterimageStop(Actor *unit);
extern void FxAfterimageUpdate(Actor *unit);
extern void FxAfterimageDraw(Actor *unit);

extern void FxUnitInit(void);
extern void FxCastAuraStart(Actor *unit);
extern void FxFailLabelShow(Actor *unit, f32 charge);
extern void FxStoredDamageMarkBurst(Actor *unit);
extern void FxUnitUpdate(Actor *unit);
extern void FxUnitDraw(Actor *unit);

/* a point of a weapon that leaves a trace: in which node, and where in it */
typedef struct {
    NJS_VECTOR offset;
    s32 node;
} TracePoint;

typedef union {
    u32 all;
    struct {
        u8 b, g, r, a;
    } c;
} FxColor;

/* a trace is of the first colour where it is newest */
typedef struct {
    FxColor from;
    FxColor to;
} TraceColors;

extern void FxTraceColoursInit(void);
extern void FxTraceStart(Actor *unit, s32 weapon, TracePoint *points, s32 length, s32 steps);
extern void FxTraceStopAll(s32 unit);
extern void FxTraceSetColors(s32 unit, s32 weapon, u32 from, u32 to);
extern void FxTraceSetColorKind(s32 unit, s32 weapon, s32 kind);
extern void FxTraceSetPoint(s32 unit, TracePoint *point);
extern s32 FxTrailCreate(NJS_VECTOR *source, f32 *alpha, s32 count, s32 sides, f32 radius, f32 endRadius);
extern void PointTrailFree(s32 index);
extern void PointTrailSetColors(s32 index, u32 from, u32 to);
extern void FxTraceUpdate(void);
extern void FxTraceDraw(void);

/* what PtclBtlDustSpawn throws up */
#define DUST_PUFF 1
#define DUST_CLOUD 2        /* larger, and rises */
#define DUST_RING 0x80      /* all around */
#define DUST_SPRAY 0x81     /* back from where a unit is facing */

extern void PtclBtlDustInit(void);
extern void PtclBtlDustRelease(void);
extern void PtclBtlDustSpawn(s32 kind, Actor *unit, f32 x, f32 z);
extern void PtclBtlDustUpdate(void);
extern void PtclBtlDustDraw(void);

extern BtlTexList btlFxTexList;

#endif

/* What surrounds a battle: its lights, the stage, the sky and the fog. */
#ifndef BTL_ENV_H
#define BTL_ENV_H

#include "btl_actor.h"
#include "btl_data.h"

/* The fight to set up (btlStageSetup); the debug menu's ENCOUNT page edits it. */
typedef struct {
    s32 stage;              /* 1 to 0x80 */
    s32 view;               /* +0x4: which of its eight parameter sets */
    s32 advantage;          /* +0x8: 1 the party begins ahead, 2 the enemies */
    s32 unkC;
    u8 party[4];            /* +0x10 */
    u8 enemies[8];          /* +0x14 */
} StageSetup;

typedef struct {
    u32 b : 8, g : 8, r : 8, a : 8;
} FogColor;

/* A light's colour, its strength first */
typedef struct {
    f32 intensity;
    f32 r, g, b;
} LightColor;

/* A stage's parameters: the first pack entry of its archive holds eight */
typedef struct {
    LightColor sun;
    f32 ambient;            /* +0x10: how much of the sun's colour is everywhere */
    NJS_VECTOR direction;   /* +0x14 */
    FogColor fogColor;      /* +0x20 */
    f32 fogNear;
    f32 fogFar;
    f32 flare;              /* +0x2C: strength of the lens flare */
    NJS_VECTOR sunPosition; /* +0x30 */
    u32 shadowAlpha;        /* +0x3C: these four each at its place in a colour */
    u32 shadowRed;
    u32 shadowGreen;
    u32 shadowBlue;
    s32 unk4C;
    f32 skyHorizon;         /* +0x50 */
    s32 skyArchiveEntry;    /* +0x54: none below 0x80 */
} StageParam;

/* PointLight.flags; the low 12 bits are the units it does not light */
#define LIGHT_USED 0x10000
#define LIGHT_STAGE 0x20000 /* it lights the stage too */

#define POINT_LIGHTS 16
#define NO_LIGHT 16         /* in LightPicked.index */

/* One of the sixteen point lights */
typedef struct {
    u32 flags;
    f32 level;              /* +0x4 */
    NJS_VECTOR position;    /* +0x8 */
    LightColor color;       /* +0x14 */
    f32 nearRange;          /* +0x24 */
    f32 farRange;           /* +0x28 */
} PointLight;

/* The light of the fight (btlLight) */
typedef struct {
    f32 level;              /* of the sun, 0 to 1 */
    f32 groundLevel;        /* +0x4: of the ground light */
    f32 ambient;            /* +0x8 */
    f32 dim;                /* +0xC: the ground light's strength, less while the field
                             * is darkened */
    LightColor sun;         /* +0x10 */
    LightColor ground;      /* +0x20: the ambient light on the stage */
    NJS_VECTOR sunPosition; /* +0x30 */
    NJS_VECTOR direction;   /* +0x3C */
    PointLight points[POINT_LIGHTS]; /* +0x48 */
} EnvLight;

/* The point lights that what is drawn next gets, the nearest three, and the
 * light of its own it may have */
typedef struct {
    s32 index[3];
    LightColor own;         /* +0xC */
} LightPicked;

/* LightFade.flags */
#define FADE_ALL_BUT_ACTORS 1
#define FADE_NOT_SKY 0x10

/* The darkening of the field while a unit acts */
typedef struct {
    s32 flags;
    f32 value;
    f32 step;
    f32 floor;
} LightFade;

/* EnvStage.flags */
#define STAGE_SHOWN 1

/* a rectangle on the ground */
typedef struct {
    f32 x0, z0, x1, z1;
} StageBox;

/* one that is turned */
typedef struct {
    s32 unk0;
    s32 angle;
    StageBox box;
    f32 x, z;               /* its middle */
} StageArea;

/* a part of the stage's rim, drawn only when the camera looks that way */
typedef struct {
    s32 yaw;                /* where it begins seen from the middle */
    s32 spread;
    s32 pitch;
    StageArea area;         /* +0xC */
} StageZone;

#define STAGE_GROUND 0
#define STAGE_REST 1        /* its first child has the rim, the second the rest */

/* The stage being drawn */
typedef struct {
    s32 flags;
    NJS_OBJECT *models[2];  /* +0x4: STAGE_GROUND, STAGE_REST */
    BtlTexList textures[2]; /* +0xC: theirs */
    s32 groundCount;        /* +0x1C */
    StageBox *groundBoxes;
    s32 zoneCount;          /* +0x24 */
    StageZone *zones;
    s32 boxCount;           /* +0x2C */
    StageBox *boxes;
    BtlTexList loaded;      /* +0x34: the textures from the stage's second file */
} EnvStage;

extern StageSetup btlStageSetup;
extern s32 btlEnemyAltSet;

extern s32 btlFogTable[];
extern FogColor btlFogRgb;
extern f32 btlFogNear;
extern f32 btlFogFar;
extern s32 btlFogPending;
extern f32 btlFogBrightness;

extern EnvLight btlLight;
extern PointLight btlLightSlots[]; /* btlLight.points */
extern LightPicked btlLightPicked;
extern LightFade btlLightFade;
extern s32 btlLightSlotCount;
extern NJS_VECTOR envShadowLightDir;
extern f32 envShadowMatrix[];

extern StageParam envStageParam;
extern EnvStage envStage;
extern s32 effectTableMisses;

extern void EnvLightReset(void);
extern s32 EnvLightAlloc(s32 flags);
extern void EnvLightFree(s32 index);
extern void EnvLightSetWhite(void);
extern void EnvLightSetPosition(s32 index, f32 x, f32 y, f32 z);
extern void EnvLightSetIntensity(s32 index, f32 level);
extern void EnvLightSetColor(s32 index, f32 intensity, f32 r, f32 g, f32 b);
extern void EnvLightSetRange(s32 index, f32 nearRange, f32 farRange);
extern s32 EnvLightPickNearest(NJS_VECTOR *at, Actor *unit);
extern s32 EnvLightPickForBox(StageBox *box, s32 flags);
extern s32 EnvLightPickForBoxGa(StageBox *box);
extern s32 EnvLightSelectForZoneGa(StageZone *zone, s32 unused);
extern void DrawViewSet(s32 mode);
extern void DrawViewSetBlend(s32 mode, f32 amount);
extern void BtlLightFadeStart(Actor *unit, s32 flags, s32 frames, f32 floor);
extern void EnvLightUpdate(void);

extern void EnvStageLoad(void);
extern void EnvStageRelease(void);
extern void EnvStageSetFlags(s32 flags);
extern void EnvStageUpdate(void);
extern void EnvStageDraw(void);

extern void EnvSkyLoad(void);
extern void EnvSkyInit(void);
extern void EnvSkyRelease(void);
extern void EnvSkySetBrightness(f32 value);

#endif

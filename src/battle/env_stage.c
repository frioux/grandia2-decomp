/* The stage a battle is fought on: loading it, what of it the camera sees, and
 * drawing it in the light of the fight. */
#include "common.h"
#include "slots.h"
#include "btl_camera.h"
#include "btl_env.h"
#include "btl_files.h"
#include "btl_unit.h"

/* the kinds of a chunk of points */
#define CHUNK_POINTS 0x29           /* place and normal */
#define CHUNK_POINTS_COLOR 0x2A     /* and a colour */
#define CHUNK_END 0xFF
#define CHUNK_KIND(chunk) (*(chunk) & 0xFFFF)
#define CHUNK_WORDS(chunk) (*(chunk) >> 16)

/* the textures of the main program */
typedef struct {
    s32 id;
    u8 unk4[0x40];
} LoadedTexture;

#define LOADED_TEXTURES (**(LoadedTexture ***)0x1020BC)
#define LOADED_TEXTURE_COUNT (**(s32 **)0x1020C0)
#define NO_TEXTURE 0x1000

/* a texture as it is before it is loaded (NJS_TEXINFO) */
typedef struct {
    void *file;
    s32 unk4[10];
} TextureInfo;

#define ANGLE_OF(radians) ((s32)((radians) * 65536.0 / 6.283184))
#define DIRECTION(x, z) ANGLE_OF(atan2f(x, z))

extern s32 btlStartMode;
extern void ModelCalcBounds(NJS_OBJECT *model, f32 *min, f32 *max);
extern void BtlUnitMoveStateInit(void);
extern void BtlPathDebugDraw(void);
extern u8 btlDebugFlags;
extern char D_00167BF8[];

/* matching quirk: njUnitVector with its slot read as a number, which orders the
 * read after the stores before it */
#define UNIT_VECTOR(v) (((void (*)(void *))*(s32 *)njUnitVectorSlot)(v))

/* Works out the directions from which a part of the rim would stand between
 * the camera and the fight. */
void EnvStageZoneInit(NJS_OBJECT *part, StageZone *zone) {
    f32 direction[4];
    s32 *chunk;
    u8 *point;
    s32 facing;
    s32 delta;
    s32 low;
    s32 high;
    s32 n;
    f32 top;

    if (njSqrt(part->pos.x * part->pos.x + part->pos.z * part->pos.z) < 1.0f) {
        facing = 0;
    } else {
        facing = DIRECTION(part->pos.x, part->pos.z);
    }
    low = 0x10000;
    top = 0.0f;
    chunk = ((NJS_CNK_MODEL *)part->model)->vlist;
    high = 0;
    if (chunk != NULL) {
        for (;;) {
            if (CHUNK_KIND(chunk) == CHUNK_END) {
                break;
            }
            switch (CHUNK_KIND(chunk)) {
            case CHUNK_POINTS:
            case CHUNK_POINTS_COLOR:
                n = ((s16 *)chunk)[3];
                point = (u8 *)(chunk + 2);
                for (; n > 0; n--) {
                    delta = DIRECTION(((NJS_VECTOR *)point)->x + part->pos.x, ((NJS_VECTOR *)point)->z + part->pos.z);
                    if (((NJS_VECTOR *)point)->y > top) {
                        top = ((NJS_VECTOR *)point)->y;
                    }
                    delta = (delta - facing) & 0xFFFF;
                    point += 0x18;
                    if (CHUNK_KIND(chunk) == CHUNK_POINTS_COLOR) {
                        point += 4;
                    }
                    if (delta > 0x8000) {
                        if (delta < low) {
                            low = delta;
                        }
                    } else if (high < delta) {
                        high = delta;
                    }
                }
                break;
            }
            chunk += CHUNK_WORDS(chunk) + 1;
        }
    }
    zone->spread = ((high - low) & 0xFFFF) + 0x2000;
    zone->yaw = (facing + low - 0x1000) & 0xFFFF;
    direction[0] = part->pos.x;
    direction[1] = part->pos.y + top + 300.0f;
    direction[2] = part->pos.z;
    UNIT_VECTOR(direction);
    zone->pitch = ANGLE_OF(acosf(direction[1]));
}

/* Measures the parts of the stage, for the lights to know which they reach. */
void EnvStageBoundsInit(void) {
    NJS_OBJECT *node;
    StageBox *box;
    StageZone *zone;
    s32 count;
    s32 i;
    s32 j;
    StageArea *area;
    f32 low0[4];
    f32 high0[4];
    f32 low1[4];
    f32 high1[4];
    f32 low2[4];
    f32 high2[4];

    count = 0;
    for (node = envStage.models[STAGE_GROUND]->child; node != NULL; node = node->sibling) {
        count++;
    }
    envStage.groundCount = count;
    envStage.groundBoxes = BattleAlloc(count * sizeof(StageBox));
    count = 0;
    for (node = envStage.models[STAGE_REST]->child->child; node != NULL; node = node->sibling) {
        count++;
    }
    envStage.zoneCount = count;
    if (count > 0) {
        envStage.zones = BattleAlloc(count * sizeof(StageZone));
    }
    count = 0;
    for (node = envStage.models[STAGE_REST]->child->sibling->child; node != NULL; node = node->sibling) {
        count++;
    }
    envStage.boxCount = count;
    if (count > 0) {
        envStage.boxes = BattleAlloc(count * sizeof(StageBox));
    }
    node = envStage.models[STAGE_GROUND]->child;
    box = envStage.groundBoxes;
    for (i = 0; i < envStage.groundCount; i++, node = node->sibling, box++) {
        ModelCalcBounds(node, low0, high0);
        box->x0 = low0[0] + node->pos.x;
        box->z0 = low0[2] + node->pos.z;
        box->x1 = high0[0] + node->pos.x;
        box->z1 = high0[2] + node->pos.z;
    }
    if (envStage.zoneCount > 0) {
        zone = envStage.zones;
        for (j = 0, node = envStage.models[STAGE_REST]->child->child; node != NULL && j < envStage.zoneCount; node = node->sibling) {
            area = &zone->area;
            ModelCalcBounds(node, low1, high1);
            j++;
            area->angle = node->ang[1];
            area->box.x0 = low1[0] * node->scl.x;
            area->box.z0 = low1[2] * node->scl.z;
            area->box.x1 = high1[0] * node->scl.x;
            area->box.z1 = high1[2] * node->scl.z;
            area->x = node->pos.x;
            area->z = node->pos.z;
            EnvStageZoneInit(node, zone);
            zone++;
        }
    }
    if (envStage.boxCount > 0) {
        node = envStage.models[STAGE_REST]->child->sibling->child;
        box = envStage.boxes;
        for (i = 0; i < envStage.boxCount; i++, node = node->sibling, box++) {
            ModelCalcBounds(node, low2, high2);
            box->x0 = low2[0] + node->pos.x;
            box->z0 = low2[2] + node->pos.z;
            box->x1 = high2[0] + node->pos.x;
            box->z1 = high2[2] + node->pos.z;
        }
    }
}

/* The loaded texture with a number, or an empty one; the misses are counted. */
LoadedTexture *EffectTableFind(s32 id) {
    s32 n = LOADED_TEXTURE_COUNT;
    LoadedTexture *p = LOADED_TEXTURES;

    for (; n > 0; n--, p++) {
        if (p->id == id) {
            return p;
        }
    }
    effectTableMisses++;
    n = LOADED_TEXTURE_COUNT;
    p = LOADED_TEXTURES;
    for (; n > 0; n--, p++) {
        if (p->id == NO_TEXTURE) {
            return p;
        }
    }
    return LOADED_TEXTURES;
}

/* matching quirk: the fog's colour is copied as a pointer, which puts its load
 * after those of the fog's distances */
typedef struct {
    u8 unk0[0x20];
    void *fogColor;
} FogParam;

/* Loads the stage: its parameters, its two models with their lists of
 * textures, the textures, and the sky. */
void EnvStageLoad(void) {
    struct {
        s32 first[4];
        s32 *cursor;
        s32 second[3];
    } work;
    u8 *entry;
    TextureInfo *infos;
    TextureInfo *info;
    u32 *found;
    u32 i;
    u32 j;
    u32 id;
    s32 n;
    s32 list;

    if (btlStageSetup.stage <= 0) {
        btlStageSetup.stage = 1;
    }
    if (btlStartMode == 0) {
        if (!ArchiveRead(7, btlStageSetup.stage, btlWorkBuffer)) {
            return;
        }
    }
    entry = PackEntry(btlWorkBuffer, 0);
    envStageParam = *(StageParam *)(entry + btlStageSetup.view * sizeof(StageParam));
    for (list = 0; list < 2; list++) {
        work.cursor = (s32 *)(PackEntry(btlWorkBuffer, list + 1) + 8);
        envStage.textures[list].count = *work.cursor;
        envStage.textures[list].names = BattleAlloc(*work.cursor * sizeof(BtlTexName));
        work.cursor++;
        for (id = 0; id < envStage.textures[list].count; id++) {
            s32 value = *work.cursor;
            work.cursor++;
            envStage.textures[list].names[id].address = value;
        }
        envStage.models[list] = BtlChunkUnpackAlloc((u8 **)&work.cursor);
    }
    if (btlStartMode == 0 || gSpecialBattle >= 0x65) {
        if (!ArchiveRead(8, btlStageSetup.stage, btlWorkBuffer)) {
            return;
        }
        envStage.loaded.count = *(s32 *)btlWorkBuffer;
        envStage.loaded.names = BattleAlloc(*(s32 *)btlWorkBuffer * sizeof(BtlTexName));
        infos = (TextureInfo *)memAlloc(*(s32 *)btlWorkBuffer * sizeof(TextureInfo));
        info = infos;
        {
            BtlTexName *name = envStage.loaded.names;

            for (i = 0; i < envStage.loaded.count; i++) {
                njSetTextureInfo(info, PackEntry(btlWorkBuffer, i), 0, 0, 0);
                found = njLoadPvrHeader(work.first, work.second, info->file);
                if (found != NULL) {
                    found -= 2;
                    *found |= 0x8000;
                }
                njSetTextureName(name, info, 0, 0x40000000);
                name++;
                info++;
            }
        }
        memFree(infos);
        njLoadTexture(&envStage.loaded);
    }
    EnvSkyLoad();
    if (btlAbortStatus >= 0) {
        effectTableMisses = 0;
        for (n = 0; n < 2; n++) {
            for (j = 0; j < envStage.textures[n].count; j++) {
                envStage.textures[n].names[j].address = (u32)EffectTableFind(envStage.textures[n].names[j].address);
            }
        }
        EnvStageBoundsInit();
        BtlUnitMoveStateInit();
        EnvSkyInit();
        envStage.flags = STAGE_SHOWN;
        *(void **)&btlFogRgb = ((FogParam *)&envStageParam)->fogColor;
        btlFogNear = envStageParam.fogNear;
        btlFogFar = envStageParam.fogFar;
    }
}

void EnvStageRelease(void) {
    if (btlStartMode == 0 || gSpecialBattle >= 0x65) {
        njReleaseTexture(&envStage.loaded);
    }
    EnvSkyRelease();
}

void EnvStageSetFlags(s32 flags) {
    envStage.flags = flags;
}

void EnvStageUpdate(void) {
}

/* Draws the ground, each piece with the lights that reach it. */
void EnvStageGroundDraw(NJS_OBJECT *node, StageBox *box) {
    for (;; box++) {
        if (EnvLightPickForBox(box, envStage.flags) == 0) {
            njCnkEasyDrawModel(node->model);
        } else {
            njCnkEasyMultiDrawModel(node->child->model);
        }
        if (node->sibling == NULL) {
            return;
        }
        node = node->sibling;
    }
}

/* Draws what stands on the ground, the same way. */
void EnvStageDrawSiblings(NJS_OBJECT *node, StageBox *box) {
    njPushMatrixEx();
    njTranslate(0, node->pos.x, node->pos.y, node->pos.z);
    njRotateXYZ(0, node->ang[0], node->ang[1], node->ang[2]);
    njScale(0, node->scl.x, node->scl.y, node->scl.z);
    if (EnvLightPickForBoxGa(box) == 0) {
        njCnkEasyDrawModel(node->model);
    } else {
        njCnkGaMultiDrawModel(node->model);
    }
    njPopMatrixEx();
    if (node->sibling != NULL) {
        EnvStageDrawSiblings(node->sibling, box + 1);
    }
}

/* Draws a tree of nodes, with point lights or without. */
void EnvStageDrawTree(s32 lit, NJS_OBJECT *node) {
    njPushMatrixEx();
    njTranslate(0, node->pos.x, node->pos.y, node->pos.z);
    njRotateXYZ(0, node->ang[0], node->ang[1], node->ang[2]);
    njScale(0, node->scl.x, node->scl.y, node->scl.z);
    if (node->model != NULL && !(node->evalflags & 8)) {
        if (lit == 0) {
            njCnkEasyDrawModel(node->model);
        } else {
            njCnkGaMultiDrawModel(node->model);
        }
    }
    if (node->child != NULL) {
        EnvStageDrawTree(lit, node->child);
    }
    njPopMatrixEx();
    if (node->sibling != NULL) {
        EnvStageDrawTree(lit, node->sibling);
    }
}

/* Draws the rim but for the parts between the camera and the fight. */
void EnvStageDrawVisible(NJS_OBJECT *part, StageZone *zone) {
    s32 angle;
    s32 lit;
    s32 pitch;
    s32 yaw;

    angle = (DIRECTION(btlCameraShot.eye.x, btlCameraShot.eye.z) - zone->yaw) & 0xFFFF;
    if (angle <= zone->spread) {
        pitch = DIRECTION(njSqrt(btlCameraShot.eye.x * btlCameraShot.eye.x + btlCameraShot.eye.z * btlCameraShot.eye.z),
                          btlCameraShot.eye.y);
        if (pitch >= zone->pitch) {
            yaw = DIRECTION(btlCameraShot.eye.x - btlCameraShot.target.x, btlCameraShot.eye.z - btlCameraShot.target.z);
            if (((yaw - (zone->yaw + zone->spread / 2) + 0x2800) & 0xFFFF) <= 0x5000) {
                goto next;
            }
        }
    }
    lit = EnvLightSelectForZoneGa(zone, 0);
    njPushMatrixEx();
    njTranslate(0, part->pos.x, part->pos.y, part->pos.z);
    njRotateXYZ(0, part->ang[0], part->ang[1], part->ang[2]);
    njScale(0, part->scl.x, part->scl.y, part->scl.z);
    if (part->model != NULL && !(part->evalflags & 8)) {
        if (lit == 0) {
            njCnkEasyDrawModel(part->model);
        } else {
            njCnkGaMultiDrawModel(part->model);
        }
    }
    if (part->child != NULL) {
        EnvStageDrawTree(lit, part->child);
    }
    njPopMatrixEx();
next:
    if (part->sibling != NULL) {
        EnvStageDrawVisible(part->sibling, zone + 1);
    }
}

/* Draws the stage. */
void EnvStageDraw(void) {
    EnvStage *stage = &envStage;

    if (stage->flags & STAGE_SHOWN) {
        njPushMatrixEx();
        njTranslate(0, 0.0f, -5.0f, 0.0f);
        EnvLightSetWhite();
        njSetTexture(&stage->textures[STAGE_GROUND]);
        EnvStageGroundDraw(stage->models[STAGE_GROUND]->child, stage->groundBoxes);
        njSetTexture(&stage->textures[STAGE_REST]);
        if (stage->models[STAGE_REST]->child->sibling->child != NULL) {
            EnvStageDrawSiblings(stage->models[STAGE_REST]->child->sibling->child, stage->boxes);
        }
        if (stage->models[STAGE_REST]->child->child != NULL) {
            EnvStageDrawVisible(stage->models[STAGE_REST]->child->child, stage->zones);
        }
        njPopMatrixEx();
        if (btlFlags & BTL_SHOW_PATHS) {
            BtlPathDebugDraw();
        }
        DrawViewSet(0);
        if (effectTableMisses > 0 && (btlDebugFlags & 0x40)) {
            njPrint(0x1E0007, D_00167BF8, effectTableMisses);
        }
    }
}

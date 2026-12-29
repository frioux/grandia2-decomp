#include "common.h"
#include "slots.h"

typedef struct Node12BA08 Node12BA08;

struct Node12BA08 {
    u8 pad0[0x2C];
    Node12BA08 *child;
    Node12BA08 *sibling;
};

typedef struct {
    s32 flags;
    Node12BA08 *model;          /* +0x4 */
    Node12BA08 *root;           /* +0x8 */
    u8 motionA[8];              /* +0xC */
    u8 motionB[0xC];            /* +0x14 */
    void *data;                 /* +0x20 */
    s32 unk24;
    s32 indexA;                 /* +0x28 */
    s32 unk2C;
    s32 indexB;                 /* +0x30 */
} Stage12BA08;

extern Stage12BA08 envStage;
extern u32 btlFlags;
extern s32 effectTableMisses;
extern u8 btlDebugFlags;
extern char dbgEnvStageDrawEffectTableMissesText[];
extern void EnvLightSetWhite(void);
extern void EnvStageGroundDraw(Node12BA08 *, void *);
extern void EnvStageDrawSiblings(Node12BA08 *, s32);
extern void EnvStageDrawVisible(Node12BA08 *, s32);
extern void BtlPathDebugDraw(void);
extern void DrawViewSet(s32);

/* Draws the battle's stage. */
void EnvStageDraw(void) {
    Stage12BA08 *stage = &envStage;

    if (stage->flags & 1) {
        njPushMatrixEx();
        njTranslate(0, 0.0f, -5.0f, 0.0f);
        EnvLightSetWhite();
        njSetTexture(stage->motionA);
        EnvStageGroundDraw(stage->model->child, stage->data);
        njSetTexture(stage->motionB);
        if (stage->root->child->sibling->child != NULL) {
            EnvStageDrawSiblings(stage->root->child->sibling->child, stage->indexB);
        }
        if (stage->root->child->child != NULL) {
            EnvStageDrawVisible(stage->root->child->child, stage->indexA);
        }
        njPopMatrixEx();
        if (btlFlags & 0x80000) {
            BtlPathDebugDraw();
        }
        DrawViewSet(0);
        if (effectTableMisses > 0 && (btlDebugFlags & 0x40)) {
            (*(s32 (**)(s32, const char *, ...))njPrintSlot)(0x1E0007, dbgEnvStageDrawEffectTableMissesText, effectTableMisses);
        }
    }
}

typedef struct {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} SdPlayRequest;
typedef struct {
    s32 handle;
    s32 sound;
    f32 position[3];
} SdPlayAtRequest;
typedef struct {
    s32 handle;
    s32 volume;
    s32 time;
} SdVolumeRequest;
typedef struct {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
} SdStreamRequest;
typedef struct {
    s32 unk0;
    s32 bank;
    void *data;
    s32 unkC;
} SdBankRequest;
typedef struct {
    u32 id;
    s32 gone;
    u8 pad8[0x40];
    s32 state;
    u8 pad4C[0xC];
    u32 target;
    u8 pad5C[0x24];
    f32 position[3];
    u8 pad8C[0x1C];
    s32 facing;
    u8 padAC[0x14];
    s32 action;
    u8 padC4[4];
    f32 gauge;
    u8 padCC[0x254 - 0xCC];
} BattleUnit;
extern BattleUnit btlUnits[];
extern u32 btlUnitMask;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct BattleCamera BattleCamera;
typedef struct CameraShot CameraShot;
struct BattleCamera {
    s32 time;
    s32 duration;
    void (*shot)(BattleCamera *, CameraShot *);
    Vec3f from;
    Vec3f fromEye;
    s32 fromPitch;
    s32 fromYaw;
    s32 fromRoll;
    f32 fromDistance;
    f32 x;
    f32 y;
    f32 z;
    Vec3f offset;
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    Vec3f targetStep;
    u8 pad68[0xC];
    s32 pitchStep;
    s32 yawStep;
    s32 unk7C;
    f32 distanceStep;
};
struct CameraShot {
    s32 kind;
    s32 timer;
    s32 step;
    BattleUnit *actor;
    s32 unk10;
    Vec3f target;
    Vec3f offset;
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    s32 fov;
    f32 unk40;
    s32 view;
    s32 viewUnit;
};
extern CameraShot btlCameraShot;
extern BattleCamera btlCamera;

typedef struct {
    u8 bytes[8];
} Name12BB50;
typedef struct {
    u8 pad0[0x20C];
    Name12BB50 *picture;
} Given12BB50;
extern s32 btlStartMode;
extern s32 gSpecialBattle;
extern Given12BB50 *btlHandoff;
extern s32 envSkyArchiveEntry;
extern void *btlWorkBuffer;
extern Name12BB50 envSkyTexList;
extern u8 envSkyTexName[];
extern s32 ArchiveRead(s32, s32, void *);

void EnvSkyLoad(void) {
    s32 header[12];
    if ((btlStartMode != 0) && (gSpecialBattle < 101)) {
        if (btlHandoff->picture != ((void *) 0)) {
            envSkyTexList = *btlHandoff->picture;
            return;
        }
        *((s32 *) (&envSkyTexList)) = 0;
    } else
        if (envSkyArchiveEntry < 0x80) {
        *((s32 *) (&envSkyTexList)) = 0;
    } else
        if (ArchiveRead(8, envSkyArchiveEntry, btlWorkBuffer) != 0) {
        ((void (*)(s32 *, void *, s32, s32, s32)) (*((s32 *) 0x100A18)))(header, btlWorkBuffer, 0, 0, 0);
        ((s32 (*)(u8 *, s32 *, s32, s32)) (*((s32 *) 0x100A20)))(envSkyTexName, header, 0, 0x40000000);
        *((u8 **) (&envSkyTexList)) = envSkyTexName;
        ((s32 *) (&envSkyTexList))[1] = 1;
        ((s32 (*)(Name12BB50 *)) (*((s32 *) 0x10077C)))(&envSkyTexList);
    }
}

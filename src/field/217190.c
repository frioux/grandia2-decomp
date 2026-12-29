#include "common.h"
#include "slots.h"

typedef struct {
    s32 *data;
    s32 count;
    u16 flags;
    u16 info;
} CnkMotion;
typedef struct {
    s32 id;
    CnkMotion *motion;
    void *shape;
} MotionEntry;
typedef struct {
    u8 pad0[4];
    s32 mask;
    f32 unk8[3];
    f32 unk14[3];
    f32 unk20[3];
    void *matrix;
    u8 pad30[2];
    u16 flags;
    u8 pad34[2];
    u8 active;
    u8 alpha;
    s16 motion;
    u8 pad3A[6];
    f32 frame;
    u8 pad44[0x10];
    f32 vec[3];
    f32 time;
    void *extra;
    u8 pad68[4];
    f32 colour[4];
    void *child;
} S217190;
extern u8 gFieldNodeScaleDepth;
extern u8 gModelColorOverride;
extern s8 gFieldNodeCullEnabled;
extern u8 gModelLightMode;
extern s8 gModelPointLightResult;
extern u8 gModelLightDimStep;
extern s8 gModelMotionInterp;
extern u8 gModelMotionElements;
extern s32 gModelMotionData;
extern s32 gModelMotionType;
extern f32 gModelOverrideIntensity;
extern f32 gModelOverrideColorR;
extern f32 gModelOverrideColorG;
extern f32 gModelOverrideColorB;
extern s32 gFieldNodeShapeActive;
extern s32 gDrawObjects;
extern s32 (*gFieldNodeCullFuncs[2])(f32 *, f32);
extern void ChrModelAlphaSet(void);
extern void func_002148B0();
extern void MtxLoad();
extern void MtxTranslateVec();
extern void MtxRotateVec();
extern void MtxScaleV();
extern MotionEntry *ChrModelFindMotion(S217190 *, s32);
extern void FieldNodeDraw(void *);
extern void ModelDrawNode();
extern u8 FldPointLightCollect(f32 *, f32);
extern void FldPointLightApplyChr(void);

void ChrModelDraw(S217190 *obj) {
    MotionEntry *entry;
    CnkMotion *motion;
    void *shape;
    s32 mask;
    u16 flags;
    s32 found;
    s32 mode;

    mask = obj->mask;
    if ((mask & 8) || obj->active == 0) {
        return;
    }
    {
        ChrModelAlphaSet();
        func_002148B0(obj->matrix);
        flags = obj->flags;
        njPushMatrixEx();
        gModelLightDimStep = obj->alpha;
        gModelLightMode = (obj->flags >> 3) & 3;
        gModelColorOverride = 0;
        if (flags & 0x40) {
            gModelColorOverride = 1;
            gModelOverrideIntensity = obj->colour[0];
            gModelOverrideColorR = obj->colour[1];
            gModelOverrideColorG = obj->colour[2];
            gModelOverrideColorB = obj->colour[3];
        }
        if (obj->extra != NULL) {
            njSetTexture(obj->extra);
        }
        if (flags & 0x80) {
            MtxLoad(obj->child);
        }
        if (!(mask & 1)) {
            MtxTranslateVec(obj->unk8);
        }
        if (!(mask & 2)) {
            MtxRotateVec(obj->unk14);
        }
        if (!(mask & 4)) {
            gFieldNodeScaleDepth = 1;
            MtxScaleV(obj->unk20);
        }
        found = 0;
        if (flags & 0x400) {
            entry = ChrModelFindMotion(obj, obj->motion);
            if (entry != NULL) {
                found = 1;
                motion = entry->motion;
                shape = entry->shape;
            }
        }
        do {
            if (flags & 2) {
                mode = 2;
            draw:
                gDrawObjects++;
                gFieldNodeCullEnabled = 1;
                if (mode == 2) {
                    gFieldNodeCullEnabled = 0;
                }
                gModelPointLightResult = FldPointLightCollect(obj->vec, obj->time);
                FldPointLightApplyChr();
                func_002148B0(obj->matrix);
                if (!found) {
                    FieldNodeDraw(obj->matrix);
                    goto out;
                }
                gModelMotionData = (s32) motion->data;
                gModelMotionType = motion->flags;
                gModelMotionElements = motion->info & 0xF;
                gModelMotionInterp = (motion->info >> 6) & 3;
                (*(void (**)(void *, f32)) njSetCnkMotionSlot)(motion, obj->frame);
                gFieldNodeShapeActive = 0;
                if (shape != NULL) {
                    gFieldNodeShapeActive = 1;
                    (*(void (**)(void *, f32, s32)) njCnkSetShapeMotionSlot)(shape, obj->frame, 0x29);
                }
                ModelDrawNode(obj->matrix);
            } else if (!(obj->time <= 0.0f)) {
                mode = gFieldNodeCullFuncs[gFieldNodeScaleDepth & 1](obj->vec, obj->time);
                if (mode != 0)
                    goto draw;
            }
        } while (0);
    out:;
        njPopMatrixEx();
        gFieldNodeScaleDepth = 0;
    }
}

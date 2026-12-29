#include "common.h"
#include "slots.h"

typedef struct {
    u16 *type;
    s32 unk4;
    f32 position[3];
    f32 radius;
} DrawObject;

extern s8 gModelColorOverride;
extern u8 gModelLightMode;
extern s8 gModelPointLightResult;
extern s8 gModelPointLightsApplied;
extern s8 gModelDrawLightMode;
extern s8 gModelLightKind;
extern s16 gFieldNodeDrawMode;
extern s16 gModelSpecularLevel;
extern s16 gModelSpecularMode;
extern f32 gFldLightAmbientIntensity;
extern void *gModelLightList;
extern f32 gModelOverrideIntensity;
extern f32 gModelOverrideColorR;
extern f32 gModelOverrideColorG;
extern f32 gModelOverrideColorB;
extern s32 gModelLightingOn;
extern void (*gFldDrawModelFuncPtr)(DrawObject *);
extern void (*gFieldModelDrawFuncs[])(DrawObject *);
extern void ModelDrawModeBegin(DrawObject *, s32);
extern s32 ModelDrawModeEnd(DrawObject *, s32);
extern s32 FldPointLightCollect(f32 *, f32);
extern void FldPointLightApplyToModel(s32, s32);

void ModelDrawChunks(DrawObject *obj) {
    s32 type;
    s32 keep;

    type = (obj->type != NULL) ? *obj->type : 0;
    do { /* matching quirk */
        gModelDrawLightMode = gModelLightMode;
        keep = 0;
        gModelLightingOn = 0;
        gModelSpecularLevel = 0;
        gModelSpecularMode = 0;
        if (gModelColorOverride == 0) {
            if (gModelDrawLightMode == 3) {
                gModelLightKind = 0;
                goto out;
            }
            gModelLightingOn = 1;
            gModelLightKind = 0;
            if (gModelLightList != NULL) {
                gModelLightKind = 1;
            }
            if (type == 0x2A) {
                gModelLightKind = 4;
                gModelDrawLightMode = 2;
                keep = 1;
                func_0025DD50(1);
            }
        } else {
            njCnkSetEasyLightIntensity(0.0f, gModelOverrideIntensity + gFldLightAmbientIntensity);
            njCnkSetEasyLightColor(gModelOverrideColorR, gModelOverrideColorG, gModelOverrideColorB);
            gFieldNodeDrawMode = 0;
            gModelLightKind = 0;
        }
    } while (0);
out:
    if (gFieldNodeDrawMode & 2) {
        ModelDrawModeBegin(obj, keep);
    }
    do { /* matching quirk */
        if (gModelLightingOn != 0) {
            if (gModelDrawLightMode != 0) {
                gModelPointLightResult = FldPointLightCollect(obj->position, obj->radius);
                FldPointLightApplyToModel(gModelLightKind, gModelDrawLightMode);
                gModelPointLightsApplied = 1;
            } else if (gModelPointLightsApplied != 0) {
                FldPointLightApplyToModel(gModelLightKind, 0);
                gModelPointLightsApplied = 0;
            }
            if (gModelLightList != NULL) {
                gModelLightKind |= 1;
            } else {
                gModelLightKind &= 0xFE;
            }
        }
        gFldDrawModelFuncPtr = gFieldModelDrawFuncs[gModelLightKind];
        gFldDrawModelFuncPtr(obj);
    } while (0);
    if (gModelLightingOn == 0) {
        gModelPointLightsApplied = 1;
    }

    if (gModelSpecularLevel != 0) {
        gModelPointLightsApplied = 1;
    }

    if (gFieldNodeDrawMode & 2) {
        ModelDrawModeEnd(obj, keep);
    }
}

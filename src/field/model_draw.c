/*
 * Drawing a model's chunks: the draw modes, billboards, scrolling textures and
 * triangle counts.
 */

#include "common.h"
#include "slots.h"

#pragma cc 991111-01

typedef struct {
    u16 *type;
    s32 unk4;
    f32 position[3];
    f32 radius;
} DrawObject;

typedef struct {
    u8 pad0[0x6];
    s16 unk6;
} S21AE70_temp_a0;

typedef struct {
    s32 unk0;
    s16 *code;
} S234540;

extern s32 gProfileOn;
extern u8 *gFieldWorkBuffer;
extern s32 gFieldModelDrawFuncs[8];
extern u8 *gFieldModelDrawBuffer;
extern u8 *gFieldModelDrawBuffer2;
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
extern s32 FldPointLightCollect(f32 *, f32);
extern void FldPointLightApplyToModel(s32, s32);
extern f32 gFldLightColorR;
extern f32 gFldLightColorG;
extern f32 gFldLightColorB;
extern s32 FogIsOn(void);
extern f32 gModelBillboardPos[4];
extern s32 gCamAnglePitch;
extern u8 *gFieldNodeCurrent;
extern void MtxTransformFull(f32 *, f32 *);
extern void MtxTranslateVec(f32 *);
extern void MtxRotate(s32, s32, s32);
extern void MtxScaleV(u8 *);

void ModelDrawModeEnd(s32 arg0, s32 arg1);
void ModelDrawModeBegin(void *obj, s32 keep);
void ModelApplyBillboard(s32 flat);

void ProfileSetOn(s32 value) {
    gProfileOn = value;
}

s32 ProfileIsOn(void) {
    return gProfileOn;
}

void FieldModelDrawFuncsInit(void) {
    gFieldModelDrawFuncs[0] = *(s32 *)njCnkEasyDrawModelSlot;
    gFieldModelDrawBuffer = gFieldWorkBuffer;
    gFieldModelDrawBuffer2 = gFieldWorkBuffer + 0x8000;
    gFieldModelDrawFuncs[1] = *(s32 *)njCnkEasyMultiDrawModelSlot;
    gFieldModelDrawFuncs[2] = *(s32 *)njCnkSimpleDrawModelSlot;
    gFieldModelDrawFuncs[3] = *(s32 *)njCnkSimpleMultiDrawModelSlot;
    gFieldModelDrawFuncs[5] = gFieldModelDrawFuncs[4] = *(s32 *)njCnkGaMultiDrawModelSlot;
    gFieldModelDrawFuncs[7] = gFieldModelDrawFuncs[6] = *(s32 *)njCnkDrawModelSlot;
}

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

void ModelDrawModeEnd(s32 arg0, s32 arg1) {
    s32 flags = gFieldNodeDrawMode;

    if (flags & 8) {
        njPopMatrixEx();
    }
    if (flags & 0x20) {
        if (FogIsOn() != 0) {
            njFogEnable();
        }
        if (arg1 != 0) {
            njCnkSetGaMultiAmbient(gFldLightAmbientIntensity * gFldLightColorR, gFldLightAmbientIntensity * gFldLightColorG, gFldLightAmbientIntensity * gFldLightColorB);
        }
    }
}

void ModelDrawModeBegin(void *obj, s32 keep) {
    s32 flags = (s16)*(u16 *)&gFieldNodeDrawMode;

    if (flags & 8) {
        {
            u32 flat = flags & 0x10;

            ModelApplyBillboard(flat > 0);
        }
    }
    if (flags & 4) {
        func_0025DD50(0);
    }
    if (flags & 0x300) {
        gModelLightKind = (((flags >> 8) & 3) - 1) << 1;
    }
    if (flags & 0x20) {
        switch (gModelLightKind >> 1) {
        case 0:
            njCnkSetEasyLightIntensity(0.0f, 1.0f);
            njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
            break;
        case 1:
            njCnkSetSimpleLight(0.0f, 0.0f, 0.0f);
            njCnkSetSimpleLightIntensity(0.0f, 1.0f);
            njCnkSetSimpleLightColor(1.0f, 1.0f, 1.0f);
            break;
        case 2:
            njCnkSetGaMultiAmbient(1.0f, 1.0f, 1.0f);
            njCnkSetGaMultiLightSwitch(0, 0);
            njCnkSetGaMultiSpotLightSwitch(0, 0);
            break;
        }
        gModelLightKind &= 6;
        njFogDisable();
        gModelLightingOn = 0;
    } else if (flags & 0x40) {
        if (keep != 0) {
            njCnkSetGaMultiLightSwitch(0, 0);
            njCnkSetGaMultiSpotLightSwitch(0, 0);
            gModelLightKind = 4;
        } else {
            njCnkSetEasyLightIntensity(0.0f, gFldLightAmbientIntensity);
            njCnkSetEasyLightColor(gFldLightColorR, gFldLightColorG, gFldLightColorB);
            gModelLightKind = 0;
        }
        gModelLightingOn = 0;
    } else {
        if (flags & 0xC00) {
            s32 mode = (flags >> 10) & 2;

            gModelDrawLightMode = mode;
            if (mode != 0) {
                gModelLightKind |= 1;
            }
        }
        if (flags & 0x3000) {
            gModelSpecularLevel = (flags >> 12) & 3;
            gModelPointLightsApplied = 1;
        }
        if (flags & 0xC000) {
            gModelSpecularMode = (flags >> 14) & 3;
        }
    }
}

void ModelApplyBillboard(s32 flat) {
    f32 *v = gModelBillboardPos;
    f32 x;
    f32 y;
    f32 z;
    s32 yaw;
    s32 pitch;

    njPushMatrixEx();
    gModelBillboardPos[0] = 0.0f;
    v[3] = 1.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    MtxTransformFull(v, v);
    njUnitMatrix(0);
    MtxTranslateVec(v);
    x = gModelBillboardPos[0];
    y = v[1];
    z = v[2];
    MtxRotate(0x8000, 0, 0);
    if (flat != 0) {
        yaw = asinf(-x / sqrtf(x * x + z * z)) * 65536.0 / 6.283184;
        MtxRotate(gCamAnglePitch, 0, 0);
        MtxRotate(0, yaw, 0);
    } else {
        yaw = asinf(-x / sqrtf(x * x + z * z)) * 65536.0 / 6.283184;
        pitch = asinf(y / sqrtf(x * x + y * y + z * z)) * 65536.0 / 6.283184;
        MtxRotate(-pitch, 0, 0);
        MtxRotate(0, yaw, 0);
    }
    MtxScaleV(gFieldNodeCurrent + 0x24);
}

s16 func_0021AE70(void **arg0) {
    S21AE70_temp_a0 *temp_a0;

    if ((arg0 == 0) || (temp_a0 = *arg0, (temp_a0 == 0))) {
        return 0;
    }
    return temp_a0->unk6;
}

/* moves the texture coordinates of a chunk list by (dx, dy) */
void ModelUvScroll(s16 *p, f32 dx, f32 dy) {
    s32 code;
    s32 scale;
    s32 x;
    s32 y;
    s32 n;
    s8 mode;
    s32 i;
    s32 j;
    s32 large;
    s32 count;
    u16 head;
    if (p == NULL) {
        return;
    }
    while ((code = *p++) != 0xFF) {
        code &= 0xFF;
        if (code < 8) {
            continue;
        }
        if (code < 0x10) {
            p++;
            continue;
        }
        if (code < 0x40) {
            p += *p + 1;
            continue;
        }
        do {
            if (code == 0x40)
                return;
            if (code == 0x41) {
                scale = 0x100;
                break;
            }
            if (code == 0x42) {
                large = 0x400; /* matching quirk */
                scale = large;
            }
        } while (0);
        *(u16 *) (p - 1) |= 0x8000;
        x = dx * scale;
        y = dy * scale;
        p++;
        head = *(u16 *) p++;
        n = head & 0x3FFF;
        mode = head >> 14;
        if (p[2] > (10 * scale)) {
            x -= 10 * scale;
        }
        if (p[2] < (-10 * scale)) {
            x += 10 * scale;
        }
        if (p[3] > (10 * scale)) {
            y -= 10 * scale;
        }
        if (p[3] < (-10 * scale)) {
            y += 10 * scale;
        }
        for (i = 0; i < n; i++) {
            count = -*p;
            if (*p >= 0) {
                count = *p;
            }
            p += 2;
            *(u16 *) p += x;
            p++;
            *(u16 *) p += y;
            p += 2;
            *(u16 *) p += x;
            p++;
            *(u16 *) p += y;
            p++;
            for (j = 2; j < count; j++) {
                p++;
                *(u16 *) p += x;
                p++;
                *(u16 *) p += y;
                p++;
                p += mode;
            }
        }
    }
}

/* how many triangles the strips of a chunk list make */
s32 ModelChunkTriCount(S234540 *model) {
    s16 *p;
    s32 total;
    s32 code;
    s32 count;
    s32 i;
    s32 mode;
    s32 type;
    s32 n;
    u16 head;

    if (model == NULL) {
        return 0;
    }
    p = model->code;
    if (p == NULL) {
        return 0;
    }
    total = 0;
    while ((code = *p++) != 0xFF) {
        code &= 0xFF;
        if (code < 8) {
            continue;
        }
        if (code < 0x10) {
            p++;
            continue;
        }
        if (code < 0x40) {
            p += *p + 1;
            continue;
        }
        if (code == 0x40) {
            type = 1;
        }
        if (code == 0x41 || code == 0x42) {
            type = 3;
        }
        p++;
        head = *(u16 *) p++;
        count = head & 0x3FFF;
        mode = head >> 14;
        for (i = 0; i < count; i++) {
            n = -*p;
            if (*p >= 0) {
                n = *p;
            }
            p++;
            total += n - 2;
            p += (n - 2) * (type + mode) + type * 2;
        }
    }
    return total;
}

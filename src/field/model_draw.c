/*
 * Drawing a model's chunks: the draw modes, billboards, scrolling textures and
 * triangle counts.
 */

#include "common.h"
#include "field_matrix.h"
#include "field_node.h"
#include "field_screen.h"
#include "ninja.h"
#include "slots.h"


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
extern void (*gFldDrawModelFuncPtr)(FieldNodeModel *);
extern s32 FldPointLightCollect(f32 *, f32);
extern void FldPointLightApplyToModel(s32, s32);
extern f32 gFldLightColorR;
extern f32 gFldLightColorG;
extern f32 gFldLightColorB;
extern f32 gModelBillboardPos[4];
extern s32 gCamAnglePitch;
extern FieldNode *gFieldNodeCurrent;

void ModelDrawModeEnd(FieldNodeModel *model, s32 keep);
void ModelDrawModeBegin(FieldNodeModel *model, s32 keep);
void ModelApplyBillboard(s32 flat);

void ProfileSetOn(s32 value) {
    gProfileOn = value;
}

s32 ProfileIsOn(void) {
    return gProfileOn;
}

/* the library's function for each light kind; bit 0 of the kind: with point lights */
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

/* draws a node's model, lit as its model, its node and the point lights near it say */
void ModelDrawChunks(FieldNodeModel *model) {
    s32 type;
    s32 keep;

    type = (model->vlist != NULL) ? *(u16 *) model->vlist : 0;
    do { /* matching quirk: this one and the next give the registers; none of 576 shapes with if and else did */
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
            if (type == NJD_CV_VN_D8) {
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
    if (gFieldNodeDrawMode & NODE_MODE_ON) {
        ModelDrawModeBegin(model, keep);
    }
    do { /* matching quirk: see above */
        if (gModelLightingOn != 0) {
            if (gModelDrawLightMode != 0) {
                gModelPointLightResult = FldPointLightCollect(model->centre, model->radius);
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
        gFldDrawModelFuncPtr(model);
    } while (0);
    if (gModelLightingOn == 0) {
        gModelPointLightsApplied = 1;
    }

    if (gModelSpecularLevel != 0) {
        gModelPointLightsApplied = 1;
    }

    if (gFieldNodeDrawMode & NODE_MODE_ON) {
        ModelDrawModeEnd(model, keep);
    }
}

void ModelDrawModeEnd(FieldNodeModel *model, s32 keep) {
    s32 flags = gFieldNodeDrawMode;

    if (flags & NODE_MODE_BILLBOARD) {
        njPopMatrixEx();
    }
    if (flags & NODE_MODE_UNLIT) {
        if (FogIsOn() != 0) {
            njFogEnable();
        }
        if (keep != 0) {
            njCnkSetGaMultiAmbient(gFldLightAmbientIntensity * gFldLightColorR, gFldLightAmbientIntensity * gFldLightColorG, gFldLightAmbientIntensity * gFldLightColorB);
        }
    }
}

void ModelDrawModeBegin(FieldNodeModel *model, s32 keep) {
    s32 flags = gFieldNodeDrawMode;

    if (flags & NODE_MODE_BILLBOARD) {
        u32 flat = flags & NODE_MODE_CAMERA_PITCH;

        ModelApplyBillboard(flat > 0);
    }
    if (flags & NODE_MODE_4) {
        func_0025DD50(0);
    }
    if (flags & 0x300) {
        gModelLightKind = (NODE_MODE_LIGHT(flags) - 1) << 1;
    }
    if (flags & NODE_MODE_UNLIT) {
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
    } else if (flags & NODE_MODE_FLAT_LIGHT) {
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
        if (flags & NODE_MODE_POINT_LIGHTS) {
            s32 mode = (flags >> 10) & 2;

            gModelDrawLightMode = mode;
            if (mode != 0) {
                gModelLightKind |= 1;
            }
        }
        if (flags & 0x3000) {
            gModelSpecularLevel = NODE_MODE_SPECULAR_LEVEL(flags);
            gModelPointLightsApplied = 1;
        }
        if (flags & 0xC000) {
            gModelSpecularMode = NODE_MODE_SPECULAR_MODE(flags);
        }
    }
}

/* turns the current matrix to the camera; flat: only about the upright axis, tilted as the camera is */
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
    MtxScaleV(gFieldNodeCurrent->scale);
}

/* how many vertices a model has; nothing calls it */
s16 ModelVertexCount(FieldNodeModel *model) {
    VertexChunk *vertices;

    if (model == NULL || (vertices = (VertexChunk *) model->vlist) == NULL) {
        return 0;
    }
    return vertices->count;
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
    while ((code = *p++) != NJD_ENDOFF) {
        code &= 0xFF;
        if (code < NJD_TINYOFF) {
            continue;
        }
        if (code < NJD_MATOFF) {
            p++;
            continue;
        }
        if (code < NJD_STRIPOFF) {
            p += *p + 1;
            continue;
        }
        do {
            if (code == NJD_CS)
                return;
            if (code == NJD_CS_UVN) {
                scale = 0x100;
                break;
            }
            if (code == NJD_CS_UVH) {
                large = 0x400; /* matching quirk: a variable of its own, or it changes registers with 0x42 */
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
s32 ModelChunkTriCount(FieldNodeModel *model) {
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
    p = model->plist;
    if (p == NULL) {
        return 0;
    }
    total = 0;
    while ((code = *p++) != NJD_ENDOFF) {
        code &= 0xFF;
        if (code < NJD_TINYOFF) {
            continue;
        }
        if (code < NJD_MATOFF) {
            p++;
            continue;
        }
        if (code < NJD_STRIPOFF) {
            p += *p + 1;
            continue;
        }
        if (code == NJD_CS) {
            type = 1;
        }
        if (code == NJD_CS_UVN || code == NJD_CS_UVH) {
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

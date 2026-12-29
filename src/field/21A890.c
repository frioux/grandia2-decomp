#include "common.h"
#include "slots.h"

extern s16 gFieldNodeDrawMode;
extern f32 gFldLightAmbientIntensity;
extern f32 gFldLightColorR;
extern f32 gFldLightColorG;
extern f32 gFldLightColorB;
extern s32 FogIsOn(void);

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

extern s16 gModelSpecularLevel;
extern s16 gModelSpecularMode;
extern s8 gModelPointLightsApplied;
extern s8 gModelDrawLightMode;
extern s8 gModelLightKind;
extern s32 gModelLightingOn;
extern void ModelApplyBillboard(s32);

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

/* score 710 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

typedef struct  {
    u16 *type;
    u8 pad4[4];
    f32 at[3];
    f32 extra;
} S21A5E8;
extern s8 D_0023AF11;
extern u8 D_0023AF13;
extern s8 D_0023AF14;
extern s8 D_0023AF17;
extern s8 D_0023AF18;
extern s8 gModelLightKind;
extern s16 gFieldNodeDrawMode;
extern s16 gModelSpecularLevel;
extern s16 gModelSpecularMode;
extern f32 gFldLightAmbientIntensity;
extern s32 gModelLightList;
extern f32 D_0023AF6C;
extern f32 D_0023AF70;
extern f32 D_0023AF74;
extern f32 D_0023AF78;
extern s32 D_0023AFE8;
extern void (*gFldDrawModelFuncPtr)(S21A5E8 *);
extern void (*gFieldModelDrawFuncs[])(S21A5E8 *);
extern void ModelDrawModeBegin(S21A5E8 *, s32);
extern void ModelDrawModeEnd(S21A5E8 *, s32);
extern s32 FldPointLightCollect(f32 *, f32);
extern void FldPointLightApplyToModel(s32, s32);

unsigned int ModelDrawChunks(S21A5E8 *obj) {
    f32 new_var;
    s32 type;
    int keep;
    type = (obj->type != 0) ? (*obj->type) : (0);
    D_0023AF18 = D_0023AF13;
    gModelSpecularLevel = (D_0023AFE8 = (keep = (gModelSpecularMode = 0)));
    if (D_0023AF11 == 0) {
        do {
            if (D_0023AF18 != 3) {
                D_0023AFE8 = 1;
                gModelLightKind = 0;
                if (gModelLightList != 0) {
                    gModelLightKind = 1;
                }
                keep = 0x2A;
                if (type == keep) {
                    gModelLightKind = 4;
                    keep = 1;
                    D_0023AF18 = 2;
                    func_0025DD50(1);
                }
            } else {
                gModelLightKind = 0;
            }
        }
        while (0);
    } else {
        njCnkSetEasyLightIntensity(0.0f, D_0023AF6C + gFldLightAmbientIntensity);
        new_var = D_0023AF70;
        njCnkSetEasyLightColor(new_var, D_0023AF74, D_0023AF78);
        gFieldNodeDrawMode = 0;
        gModelLightKind = 0;
    }
    do {
        if (gFieldNodeDrawMode & 2) {
            ModelDrawModeBegin(obj, keep);
        }
    }
    while (0);
    if (D_0023AFE8 != 0) {
        if (D_0023AF18 != 0) {
            D_0023AF14 = FldPointLightCollect(obj->at, obj->extra);
            FldPointLightApplyToModel(gModelLightKind, D_0023AF18);
            D_0023AF17 = 1;
        } else
            if (D_0023AF17 != 0) {
            FldPointLightApplyToModel(gModelLightKind, 0);
            D_0023AF17 = 0;
        }
        if (gModelLightList != 0) {
            gModelLightKind |= 1;
        } else {
            gModelLightKind &= 0xFE;
        }
    }
    gFldDrawModelFuncPtr = gFieldModelDrawFuncs[gModelLightKind];
    gFieldModelDrawFuncs[gModelLightKind](obj);
    if (D_0023AFE8 == 0) {
        D_0023AF17 = 1;
    }
    do {
        if (gModelSpecularLevel != 0) {
            D_0023AF17 = 1;
        }
    }
    while (0);
    if (gFieldNodeDrawMode & 2) {
        ModelDrawModeEnd(obj, keep);
    }
}

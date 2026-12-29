#include "common.h"
#include "slots.h"

typedef struct {
    u16 *type;
    s32 unk4;
    f32 position[3];
    f32 radius;
} DrawObject;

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
extern void *gModelLightList;
extern f32 D_0023AF6C;
extern f32 D_0023AF70;
extern f32 D_0023AF74;
extern f32 D_0023AF78;
extern s32 D_0023AFE8;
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
        D_0023AF18 = D_0023AF13;
        keep = 0;
        D_0023AFE8 = 0;
        gModelSpecularLevel = 0;
        gModelSpecularMode = 0;
        if (D_0023AF11 == 0) {
            if (D_0023AF18 == 3) {
                gModelLightKind = 0;
                goto out;
            }
            D_0023AFE8 = 1;
            gModelLightKind = 0;
            if (gModelLightList != NULL) {
                gModelLightKind = 1;
            }
            if (type == 0x2A) {
                gModelLightKind = 4;
                D_0023AF18 = 2;
                keep = 1;
                func_0025DD50(1);
            }
        } else {
            njCnkSetEasyLightIntensity(0.0f, D_0023AF6C + gFldLightAmbientIntensity);
            njCnkSetEasyLightColor(D_0023AF70, D_0023AF74, D_0023AF78);
            gFieldNodeDrawMode = 0;
            gModelLightKind = 0;
        }
    } while (0);
out:
    if (gFieldNodeDrawMode & 2) {
        ModelDrawModeBegin(obj, keep);
    }
    do { /* matching quirk */
        if (D_0023AFE8 != 0) {
            if (D_0023AF18 != 0) {
                D_0023AF14 = FldPointLightCollect(obj->position, obj->radius);
                FldPointLightApplyToModel(gModelLightKind, D_0023AF18);
                D_0023AF17 = 1;
            } else if (D_0023AF17 != 0) {
                FldPointLightApplyToModel(gModelLightKind, 0);
                D_0023AF17 = 0;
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
    if (D_0023AFE8 == 0) {
        D_0023AF17 = 1;
    }

    if (gModelSpecularLevel != 0) {
        D_0023AF17 = 1;
    }

    if (gFieldNodeDrawMode & 2) {
        ModelDrawModeEnd(obj, keep);
    }
}

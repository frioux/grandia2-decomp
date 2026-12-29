/* Ninja chunk models: their lights (easy, simple and multi), and motion
 * of the nodes. */
#include "common.h"
#include "ninja.h"

extern char D_003FBFD0[];
extern void scePrintf(char *);
extern char D_003FBFE8[];
extern char D_003FC000[];
extern char D_003FC018[];
extern char D_003FC030[];
extern void thMotionNodeMatrix(s32);
extern s32 njCnkMotionNode;
extern char D_003FC048[];
extern char D_003FC068[];
extern char D_003FC080[];
extern char D_003FC098[];
extern f32 D_002E71B8;
extern f32 D_002E71BC;
extern f32 D_002E71C0;
extern s32 njCnkShapeMotion;
extern f32 njCnkShapeFrame;
extern s32 njCnkShapeMotionArg;
extern f32 njCnkEasyLightX;
extern f32 njCnkEasyLightY;
extern f32 njCnkEasyLightZ;
extern f32 njCnkEasyLightColorR;
extern f32 njCnkEasyLightColorG;
extern f32 njCnkEasyLightColorB;
extern f32 njCnkEasyLightIntensity;
extern f32 njCnkEasyLightAmbientIntensity;
extern f32 njCnkEasyMultiAmbientR;
extern f32 njCnkEasyMultiAmbientG;
extern f32 njCnkEasyMultiAmbientB;
extern s32 njCnkEasyMultiLightNum;
extern NjMultiLight njCnkMultiLights[];
extern u32 njCnkEasyMultiLightMask;
extern f32 njCnkEasyMultiLightVecX, njCnkEasyMultiLightVecY, njCnkEasyMultiLightVecZ;
extern f32 njCnkEasyMultiLightVecZ;
extern f32 njCnkEasyMultiLightViewVecX, njCnkEasyMultiLightViewVecY, njCnkEasyMultiLightViewVecZ;
extern void njCalcVector(f32 *, NJS_VECTOR *, NJS_VECTOR *);
extern void njCalcPoint(f32 *, NJS_VECTOR *, NJS_VECTOR *);
extern f32 njCnkEasyMultiLightVecX;
extern f32 njCnkEasyMultiLightVecY;
extern char D_003FC0B0[];
extern f32 njCnkSimpleLightX;
extern f32 njCnkSimpleLightY;
extern f32 njCnkSimpleLightZ;
extern f32 njCnkSimpleLightColorR;
extern f32 njCnkSimpleLightColorG;
extern f32 njCnkSimpleLightColorB;
extern f32 njCnkSimpleLightIntensity;
extern f32 njCnkSimpleLightAmbientIntensity;
extern f32 njCnkSimpleMultiAmbientR, njCnkSimpleMultiAmbientG, njCnkSimpleMultiAmbientB;
extern s32 njCnkSimpleMultiLightNum;
extern NjMultiLight njCnkSimpleMultiLights[];
extern s32 njCnkSimpleMultiLightMask;
extern f32 njCnkSimpleMultiLightVecX, njCnkSimpleMultiLightVecY, njCnkSimpleMultiLightVecZ;
extern f32 njCnkSimpleMultiLightVecZ;
extern f32 njCnkSimpleMultiLightViewVecX, njCnkSimpleMultiLightViewVecY, njCnkSimpleMultiLightViewVecZ;
extern f32 njCnkSimpleMultiLightVecX;
extern f32 njCnkSimpleMultiLightVecY;

s32 func_002573F8(void) {
    return 0;
}

void njCnkMotionQuaternion(void) {
    scePrintf(D_003FBFD0);
}

void njCnkMotionRotateXYZ(void) {
    scePrintf(D_003FBFE8);
}

void njCnkMotionRotateZXY(void) {
    scePrintf(D_003FC000);
}

void njCnkMotionScale(void) {
    scePrintf(D_003FC018);
}

void njCnkMotionTransform(void) {
    scePrintf(D_003FC030);
}

void njCnkMotionTransformXYZ(s32 arg0) {
    s32 var_a0;

    var_a0 = arg0;
    if (var_a0 == 0) {
        var_a0 = njCurrentMatrix;
    }
    thMotionNodeMatrix(var_a0);
    njCnkMotionNode += 1;
}

void njCnkMotionTransformZXY(void) {
    scePrintf(D_003FC048);
}

void njCnkMotionTranslate(void) {
    scePrintf(D_003FC068);
}

void njCnkPreLightModel(void) {
    scePrintf(D_003FC080);
}

void njCnkPreLightObject(void) {
    scePrintf(D_003FC098);
}

void func_002574C8(f32 fparg0, f32 fparg1, f32 fparg2) {
    D_002E71B8 = fparg0;
    D_002E71BC = fparg1;
    D_002E71C0 = fparg2;
}

void njCnkSetShapeMotion(s32 arg0, s32 arg1, f32 fparg0) {
    njCnkShapeMotion = arg0;
    njCnkShapeFrame = fparg0;
    njCnkShapeMotionArg = arg1;
}

void njCnkSetEasyLight(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkEasyLightX = fparg0;
    njCnkEasyLightY = fparg1;
    njCnkEasyLightZ = fparg2;
}

void njCnkSetEasyLightColor(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkEasyLightColorR = fparg0;
    njCnkEasyLightColorG = fparg1;
    njCnkEasyLightColorB = fparg2;
}

void njCnkSetEasyLightIntensity(f32 fparg0, f32 fparg1) {
    njCnkEasyLightIntensity = fparg0;
    njCnkEasyLightAmbientIntensity = fparg1;
}

void njCnkSetEasyMultiAmbient(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkEasyMultiAmbientR = fparg0;
    njCnkEasyMultiAmbientG = fparg1;
    njCnkEasyMultiAmbientB = fparg2;
}

void njCnkSetEasyMultiLight(s32 value) {
    njCnkEasyMultiLightNum = value;
}

void njCnkSetEasyMultiLightColor(s32 i, f32 x, f32 y, f32 z) {
    s32 j;

    if (i == 0) {
        for (j = 1; j < 7; j++) {
            njCnkMultiLights[j].color[0] = x;
            njCnkMultiLights[j].color[1] = y;
            njCnkMultiLights[j].color[2] = z;
        }
    } else {
        njCnkMultiLights[i].color[0] = x;
        njCnkMultiLights[i].color[1] = y;
        njCnkMultiLights[i].color[2] = z;
    }
}

void njCnkSetEasyMultiLightMatrices(void) {
    NJS_VECTOR v;
    NJS_VECTOR w;
    NjMultiLight *e;
    s32 i;

    if (njCnkEasyMultiLightMask & 1) {
        v.x = njCnkEasyMultiLightVecX;
        v.y = njCnkEasyMultiLightVecY;
        v.z = njCnkEasyMultiLightVecZ;
        njCalcVector(0, &v, &v);
        njCnkEasyMultiLightViewVecX = v.x;
        njCnkEasyMultiLightViewVecY = v.y;
        njCnkEasyMultiLightViewVecZ = v.z;
    } else {
        njCnkEasyMultiLightViewVecX = njCnkEasyMultiLightVecX;
        njCnkEasyMultiLightViewVecY = njCnkEasyMultiLightVecY;
        njCnkEasyMultiLightViewVecZ = njCnkEasyMultiLightVecZ;
    }
    for (i = 2; i < 7; i++) {
        e = &njCnkMultiLights[i];
        if (e->flags & 1) {
            w.x = e->pos.x;
            w.y = e->pos.y;
            w.z = e->pos.z;
            njCalcPoint(0, &w, &w);
            e->viewPos.x = w.x;
            e->viewPos.y = w.y;
            e->viewPos.z = w.z;
        } else {
            e->viewPos.x = e->pos.x;
            e->viewPos.y = e->pos.y;
            e->viewPos.z = e->pos.z;
        }
    }
}

void njCnkSetEasyMultiLightPoint(s32 i, f32 x, f32 y, f32 z) {
    s32 j;

    if (i == 0) {
        for (j = 2; j < 7; j++) {
            njCnkMultiLights[j].pos.x = x;
            njCnkMultiLights[j].pos.y = y;
            njCnkMultiLights[j].pos.z = z;
        }
    } else {
        njCnkMultiLights[i].pos.x = x;
        njCnkMultiLights[i].pos.y = y;
        njCnkMultiLights[i].pos.z = z;
    }
}

void njCnkSetEasyMultiLightRange(s32 i, f32 x, f32 y) {
    s32 j;

    if (i == 0) {
        for (j = 2; j < 7; j++) {
            njCnkMultiLights[j].near = x;
            njCnkMultiLights[j].far = y;
        }
    } else {
        njCnkMultiLights[i].near = x;
        njCnkMultiLights[i].far = y;
    }
}

void njCnkSetEasyMultiLightSwitch(s32 n, s32 on) {
    s32 i;

    if (n == 0) {
        for (i = 1; i < 7; i++) {
            if (on == 1) {
                njCnkMultiLights[i].flags |= 1;
            } else {
                njCnkMultiLights[i].flags &= ~1;
            }
        }
    } else if (on == 1) {
        njCnkMultiLights[n].flags |= 1;
    } else {
        njCnkMultiLights[n].flags &= ~1;
    }
}

void njCnkSetEasyMultiLightVector(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkEasyMultiLightVecX = fparg0;
    njCnkEasyMultiLightVecY = fparg1;
    njCnkEasyMultiLightVecZ = fparg2;
}

void func_002578D0(void) {
}

void func_002578D8(void) {
}

void njCnkSetMotionCallback(void) {
    scePrintf(D_003FC0B0);
}

void njCnkSetSimpleLight(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkSimpleLightX = fparg0;
    njCnkSimpleLightY = fparg1;
    njCnkSimpleLightZ = fparg2;
}

void njCnkSetSimpleLightColor(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkSimpleLightColorR = fparg0;
    njCnkSimpleLightColorG = fparg1;
    njCnkSimpleLightColorB = fparg2;
}

void njCnkSetSimpleLightIntensity(f32 fparg0, f32 fparg1) {
    njCnkSimpleLightIntensity = fparg0;
    njCnkSimpleLightAmbientIntensity = fparg1;
}

void njCnkSetSimpleMultiAmbient(f32 a, f32 unused, f32 b) {
    njCnkSimpleMultiAmbientR = a;
    njCnkSimpleMultiAmbientG = b;
    njCnkSimpleMultiAmbientB = b;
}

void njCnkSetSimpleMultiLight(s32 value) {
    njCnkSimpleMultiLightNum = value;
}

void njCnkSetSimpleMultiLightColor(s32 index, f32 x, f32 y, f32 z) {
    njCnkSimpleMultiLights[index].color[0] = x;
    njCnkSimpleMultiLights[index].color[1] = y;
    njCnkSimpleMultiLights[index].color[2] = z;
}

void njCnkSetSimpleMultiLightMatrices(void) {
    NJS_VECTOR v;
    NJS_VECTOR w;
    NjMultiLight *e;
    s32 i;

    if (njCnkSimpleMultiLightMask != 0) {
        v.x = njCnkSimpleMultiLightVecX;
        v.y = njCnkSimpleMultiLightVecY;
        v.z = njCnkSimpleMultiLightVecZ;
        njCalcVector(0, &v, &v);
        njCnkSimpleMultiLightViewVecX = v.x;
        njCnkSimpleMultiLightViewVecY = v.y;
        njCnkSimpleMultiLightViewVecZ = v.z;
    } else {
        njCnkSimpleMultiLightViewVecX = njCnkSimpleMultiLightVecX;
        njCnkSimpleMultiLightViewVecY = njCnkSimpleMultiLightVecY;
        njCnkSimpleMultiLightViewVecZ = njCnkSimpleMultiLightVecZ;
    }
    for (i = 2; i < 7; i++) {
        e = &njCnkSimpleMultiLights[i];
        if (e->flags != 0) {
            w.x = e->pos.x;
            w.y = e->pos.y;
            w.z = e->pos.z;
            njCalcPoint(0, &w, &w);
            e->viewPos.x = w.x;
            e->viewPos.y = w.y;
            e->viewPos.z = w.z;
        } else {
            e->viewPos.x = e->pos.x;
            e->viewPos.y = e->pos.y;
            e->viewPos.z = e->pos.z;
        }
    }
}

void njCnkSetSimpleMultiLightPoint(s32 index, f32 x, f32 y, f32 z) {
    njCnkSimpleMultiLights[index].pos.x = x;
    njCnkSimpleMultiLights[index].pos.y = y;
    njCnkSimpleMultiLights[index].pos.z = z;
}

void njCnkSetSimpleMultiLightRange(s32 index, f32 a, f32 b) {
    njCnkSimpleMultiLights[index].near = a;
    njCnkSimpleMultiLights[index].far = b;
}

void njCnkSetSimpleMultiLightSwitch(s32 index, s32 value) {
    njCnkSimpleMultiLights[index].flags = value;
}

void njCnkSetSimpleMultiLightVector(f32 fparg0, f32 fparg1, f32 fparg2) {
    njCnkSimpleMultiLightVecX = fparg0;
    njCnkSimpleMultiLightVecY = fparg1;
    njCnkSimpleMultiLightVecZ = fparg2;
}

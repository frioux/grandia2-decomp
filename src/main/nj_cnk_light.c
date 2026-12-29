/* Ninja chunk models: their lights (easy, simple and multi), and motion
 * of the nodes. */
#include "ninja.h"

extern void scePrintf(const char *format, ...);
extern void thMotionNodeMatrix(NJS_MATRIX *matrix);
extern s32 njCnkMotionNode;
extern f32 D_002E71B8, D_002E71BC, D_002E71C0;
extern void *njCnkShapeMotion;
extern f32 njCnkShapeFrame;
extern void *njCnkShapeMotionArg;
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
extern f32 njCnkEasyMultiLightViewVecX, njCnkEasyMultiLightViewVecY, njCnkEasyMultiLightViewVecZ;
extern void njCalcVector(NJS_MATRIX *, NJS_VECTOR *, NJS_VECTOR *);
extern void njCalcPoint(NJS_MATRIX *, NJS_VECTOR *, NJS_VECTOR *);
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
extern f32 njCnkSimpleMultiLightViewVecX, njCnkSimpleMultiLightViewVecY, njCnkSimpleMultiLightViewVecZ;

s32 func_002573F8(void) {
    return 0;
}

void njCnkMotionQuaternion(void) {
    scePrintf(STR_003FBFD0);
}

void njCnkMotionRotateXYZ(void) {
    scePrintf(STR_003FBFE8);
}

void njCnkMotionRotateZXY(void) {
    scePrintf(STR_003FC000);
}

void njCnkMotionScale(void) {
    scePrintf(STR_003FC018);
}

void njCnkMotionTransform(void) {
    scePrintf(STR_003FC030);
}

void njCnkMotionTransformXYZ(NJS_MATRIX *matrix) {
    if (matrix == 0) {
        matrix = (NJS_MATRIX *)njCurrentMatrix;
    }
    thMotionNodeMatrix(matrix);
    njCnkMotionNode += 1;
}

void njCnkMotionTransformZXY(void) {
    scePrintf(STR_003FC048);
}

void njCnkMotionTranslate(void) {
    scePrintf(STR_003FC068);
}

void njCnkPreLightModel(void) {
    scePrintf(STR_003FC080);
}

void njCnkPreLightObject(void) {
    scePrintf(STR_003FC098);
}

void func_002574C8(f32 r, f32 g, f32 b) {
    D_002E71B8 = r;
    D_002E71BC = g;
    D_002E71C0 = b;
}

void njCnkSetShapeMotion(void *motion, void *arg, f32 frame) {
    njCnkShapeMotion = motion;
    njCnkShapeFrame = frame;
    njCnkShapeMotionArg = arg;
}

void njCnkSetEasyLight(f32 x, f32 y, f32 z) {
    njCnkEasyLightX = x;
    njCnkEasyLightY = y;
    njCnkEasyLightZ = z;
}

void njCnkSetEasyLightColor(f32 r, f32 g, f32 b) {
    njCnkEasyLightColorR = r;
    njCnkEasyLightColorG = g;
    njCnkEasyLightColorB = b;
}

void njCnkSetEasyLightIntensity(f32 intensity, f32 ambient) {
    njCnkEasyLightIntensity = intensity;
    njCnkEasyLightAmbientIntensity = ambient;
}

void njCnkSetEasyMultiAmbient(f32 r, f32 g, f32 b) {
    njCnkEasyMultiAmbientR = r;
    njCnkEasyMultiAmbientG = g;
    njCnkEasyMultiAmbientB = b;
}

void njCnkSetEasyMultiLight(s32 num) {
    njCnkEasyMultiLightNum = num;
}

void njCnkSetEasyMultiLightColor(s32 n, f32 r, f32 g, f32 b) {
    s32 j;

    if (n == 0) {
        for (j = 1; j < 7; j++) {
            njCnkMultiLights[j].color[0] = r;
            njCnkMultiLights[j].color[1] = g;
            njCnkMultiLights[j].color[2] = b;
        }
    } else {
        njCnkMultiLights[n].color[0] = r;
        njCnkMultiLights[n].color[1] = g;
        njCnkMultiLights[n].color[2] = b;
    }
}

/* puts the lights into view space; light 1 is the parallel one */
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

void njCnkSetEasyMultiLightPoint(s32 n, f32 x, f32 y, f32 z) {
    s32 j;

    if (n == 0) {
        for (j = 2; j < 7; j++) {
            njCnkMultiLights[j].pos.x = x;
            njCnkMultiLights[j].pos.y = y;
            njCnkMultiLights[j].pos.z = z;
        }
    } else {
        njCnkMultiLights[n].pos.x = x;
        njCnkMultiLights[n].pos.y = y;
        njCnkMultiLights[n].pos.z = z;
    }
}

void njCnkSetEasyMultiLightRange(s32 n, f32 nrange, f32 frange) {
    s32 j;

    if (n == 0) {
        for (j = 2; j < 7; j++) {
            njCnkMultiLights[j].near = nrange;
            njCnkMultiLights[j].far = frange;
        }
    } else {
        njCnkMultiLights[n].near = nrange;
        njCnkMultiLights[n].far = frange;
    }
}

void njCnkSetEasyMultiLightSwitch(s32 n, s32 flag) {
    s32 i;

    if (n == 0) {
        for (i = 1; i < 7; i++) {
            if (flag == 1) {
                njCnkMultiLights[i].flags |= 1;
            } else {
                njCnkMultiLights[i].flags &= ~1;
            }
        }
    } else if (flag == 1) {
        njCnkMultiLights[n].flags |= 1;
    } else {
        njCnkMultiLights[n].flags &= ~1;
    }
}

void njCnkSetEasyMultiLightVector(f32 x, f32 y, f32 z) {
    njCnkEasyMultiLightVecX = x;
    njCnkEasyMultiLightVecY = y;
    njCnkEasyMultiLightVecZ = z;
}

void func_002578D0(void) {
}

void func_002578D8(void) {
}

void njCnkSetMotionCallback(void) {
    scePrintf(STR_003FC0B0);
}

void njCnkSetSimpleLight(f32 x, f32 y, f32 z) {
    njCnkSimpleLightX = x;
    njCnkSimpleLightY = y;
    njCnkSimpleLightZ = z;
}

void njCnkSetSimpleLightColor(f32 r, f32 g, f32 b) {
    njCnkSimpleLightColorR = r;
    njCnkSimpleLightColorG = g;
    njCnkSimpleLightColorB = b;
}

void njCnkSetSimpleLightIntensity(f32 intensity, f32 ambient) {
    njCnkSimpleLightIntensity = intensity;
    njCnkSimpleLightAmbientIntensity = ambient;
}

/* green is given the blue value, as the disc has it */
void njCnkSetSimpleMultiAmbient(f32 r, f32 g, f32 b) {
    njCnkSimpleMultiAmbientR = r;
    njCnkSimpleMultiAmbientG = b;
    njCnkSimpleMultiAmbientB = b;
}

void njCnkSetSimpleMultiLight(s32 num) {
    njCnkSimpleMultiLightNum = num;
}

void njCnkSetSimpleMultiLightColor(s32 n, f32 r, f32 g, f32 b) {
    njCnkSimpleMultiLights[n].color[0] = r;
    njCnkSimpleMultiLights[n].color[1] = g;
    njCnkSimpleMultiLights[n].color[2] = b;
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

void njCnkSetSimpleMultiLightPoint(s32 n, f32 x, f32 y, f32 z) {
    njCnkSimpleMultiLights[n].pos.x = x;
    njCnkSimpleMultiLights[n].pos.y = y;
    njCnkSimpleMultiLights[n].pos.z = z;
}

void njCnkSetSimpleMultiLightRange(s32 n, f32 nrange, f32 frange) {
    njCnkSimpleMultiLights[n].near = nrange;
    njCnkSimpleMultiLights[n].far = frange;
}

void njCnkSetSimpleMultiLightSwitch(s32 n, s32 flag) {
    njCnkSimpleMultiLights[n].flags = flag;
}

void njCnkSetSimpleMultiLightVector(f32 x, f32 y, f32 z) {
    njCnkSimpleMultiLightVecX = x;
    njCnkSimpleMultiLightVecY = y;
    njCnkSimpleMultiLightVecZ = z;
}

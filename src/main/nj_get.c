/* Ninja's njGet...: reading back the current state. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

extern char D_003FC4B0[];
extern void scePrintf(char *);
extern char D_003FC4C0[];
extern char D_003FC4D8[];
extern s32 thMotionGetValue();
extern char D_003FC4F0[];
extern char D_003FC508[];
extern char D_003FC520[];
extern void *njCurrentMatrix;
extern void thMtxCopy(void *, void *);
extern char D_003FC538[];
extern char D_003FC550[];
extern char D_003FC568[];
extern char D_003FC580[];
extern char D_003FC598[];
extern char D_003FC5B0[];
extern char D_003FC5C8[];
extern s32 njPolygonCullingMode;
extern s32 njCheapShadowMode;
extern u8 njBlendSrcMode;
extern u8 njBlendDstMode;
extern s32 njTexFilterMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern s32 D_002E8470;
extern u8 njTexShadingMode;
extern u8 njMipmapAdjustValue;
extern u8 njSuperSample;
extern void thTexSetFormat(s32, s32, u16, u16);
extern u8 njTextureLoadStatus[];
extern s32 njCurrentTextureNum;
extern s32 *thTexListGetNum(s32);
extern char D_003FC5E0[];
extern char D_003FC5F8[];
extern s32 njVertexBuffer;
extern s32 njVertexBufferSize;

void njGetAction(void) {
    scePrintf(D_003FC4B0);
}

void njGetCameraAction(void) {
    scePrintf(D_003FC4C0);
}

void njGetCameraMotion(void) {
    scePrintf(D_003FC4D8);
}

void njGetCnkMotionQuaternion(f32 *out, s32 b) {
    f32 t[4];

    if (thMotionGetValue(0x2000, t, b) != 0) {
        out[0] = t[0];
        out[1] = t[1];
        out[2] = t[2];
        out[3] = t[3];
    } else {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        out[3] = 0.0f;
    }
}

void njGetCnkMotionRotate(s32 *out, s32 b) {
    s32 t[3];
    thMotionGetValue(2, t, b);
    out[0] = t[0];
    out[1] = t[1];
    out[2] = t[2];
}

void njGetCnkMotionScale(void *arg0, s32 arg1) {
    if (thMotionGetValue(4, arg0, arg1) == 0) {
        *((f32 *) (((u8 *) arg0) + 0)) = 1.0f;
        *((f32 *) (((u8 *) arg0) + 4)) = 1.0f;
        *((f32 *) (((u8 *) arg0) + 8)) = 1.0f;
    }
}

void njGetCnkMotionPosition(s32 a, s32 b) {
    thMotionGetValue(1, a, b);
}

void njGetDrawMotion(void) {
    scePrintf(D_003FC4F0);
}

void njGetLightAction(void) {
    scePrintf(D_003FC508);
}

void njGetLightMotion(void) {
    scePrintf(D_003FC520);
}

void njGetMatrix(void *a) {
    thMtxCopy(a, njCurrentMatrix);
}

void njGetMotionRotate(void) {
    scePrintf(D_003FC538);
}

void njGetMotionScale(void) {
    scePrintf(D_003FC550);
}

void njGetMotionTranslate(void) {
    scePrintf(D_003FC568);
}

void njGetPaletteData(void) {
    scePrintf(D_003FC580);
}

void njGetPaletteMode(void) {
    scePrintf(D_003FC598);
}

void njGetPeripheral(void) {
    scePrintf(D_003FC5B0);
}

void njGetPlaneNormal(Vec *tri, Vec *normal) {
    Vec a;
    Vec b;
    f32 normalX;
    a.x = tri[1].x - tri[0].x;
    a.y = tri[1].y - tri[0].y;
    a.z = tri[1].z;
    a.z = a.z - tri[0].z; /* two statements are needed to match */
    b.x = tri[2].x - tri[0].x;
    b.y = tri[2].y - tri[0].y;
    b.z = tri[2].z - tri[0].z;
    normalX = (a.y * b.z) - (a.z * b.y);
    normal->y = (a.z * b.x) - (a.x * b.z);
    normal->z = (a.x * b.y) - (a.y * b.x);
    normal->x = normalX;
}

void njGetPlaneNormal2(void) {
    scePrintf(D_003FC5C8);
}

void njGetSystemAttr(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0) = (s32) njTexFilterMode;
    *(s32 *)((u8 *)(arg0) + 4) = (s32) njTexClamp;
    *(s32 *)((u8 *)(arg0) + 8) = (s32) njTexFlip;
    *(s32 *)((u8 *)(arg0) + 0xC) = (s32) njPolygonCullingMode;
    *(s32 *)((u8 *)(arg0) + 0x10) = (s32) njCheapShadowMode;
    *(u8 *)((u8 *)(arg0) + 0x14) = (u8) njMipmapAdjustValue;
    *(u8 *)((u8 *)(arg0) + 0x15) = (u8) njSuperSample;
    *(u8 *)((u8 *)(arg0) + 0x16) = (u8) njBlendSrcMode;
    *(u8 *)((u8 *)(arg0) + 0x17) = (u8) njBlendDstMode;
    *(u8 *)((u8 *)(arg0) + 0x18) = (u8) D_002E8470;
    *(u8 *)((u8 *)(arg0) + 0x19) = (u8) njTexShadingMode;
}

void sysPerfStatsGet(void) {
}

s32 thTexSlotSetFormat(s32 arg0, void *arg1) {
    thTexSetFormat(arg0 + 0x18, *(s32 *)((u8 *)(arg1) + 0), *(u16 *)((u8 *)(arg1) + 4), *(u16 *)((u8 *)(arg1) + 6));
    return 1;
}

u8 *njGetTextureLoadStatus(void) {
    return njTextureLoadStatus;
}

u32 njGetTextureNum(void) {
    s32 *p = thTexListGetNum(njCurrentTextureNum);

    if (p != 0) {
        return *p;
    }
    return -1;
}

void njGetTranslation(void) {
    scePrintf(D_003FC5E0);
}

void njHermiteSpline(void) {
    scePrintf(D_003FC5F8);
}

void func_002594B0(s32 value) {
    D_002E8470 = value;
}

void njInit3D(s32 arg0, s32 arg1) {
    njVertexBuffer = arg0;
    njVertexBufferSize = arg1;
}

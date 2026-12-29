/* Ninja's njGet...: reading back the current state. */
#include "common.h"
#include "ninja.h"

extern void scePrintf(char *);
extern s32 thMotionGetValue();
extern void thMtxCopy(void *, void *);
extern s32 njPolygonCullingMode;
extern s32 njCheapShadowMode;
extern u8 njBlendSrcMode;
extern u8 njBlendDstMode;
extern s32 njTexFilterMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern s32 njSystemAttr18;
extern u8 njTexShadingMode;
extern u8 njMipmapAdjustValue;
extern u8 njSuperSample;
extern void thTexSetFormat(s32, s32, u16, u16);
extern u8 njTextureLoadStatus[];
extern s32 njCurrentTextureNum;
extern s32 *thTexListGetNum(s32);
extern s32 njVertexBuffer;
extern s32 njVertexBufferSize;

void njGetAction(void) {
    scePrintf(STR_003FC4B0);
}

void njGetCameraAction(void) {
    scePrintf(STR_003FC4C0);
}

void njGetCameraMotion(void) {
    scePrintf(STR_003FC4D8);
}

void njGetCnkMotionQuaternion(f32 *out, s32 node) {
    f32 t[4];

    if (thMotionGetValue(0x2000, t, node) != 0) {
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

void njGetCnkMotionRotate(Angle *out, s32 node) {
    Angle t[3];

    thMotionGetValue(2, t, node);
    out[0] = t[0];
    out[1] = t[1];
    out[2] = t[2];
}

void njGetCnkMotionScale(NJS_VECTOR *scale, s32 node) {
    if (thMotionGetValue(4, scale, node) == 0) {
        scale->x = 1.0f;
        scale->y = 1.0f;
        scale->z = 1.0f;
    }
}

void njGetCnkMotionPosition(NJS_POINT3 *position, s32 node) {
    thMotionGetValue(1, position, node);
}

void njGetDrawMotion(void) {
    scePrintf(STR_003FC4F0);
}

void njGetLightAction(void) {
    scePrintf(STR_003FC508);
}

void njGetLightMotion(void) {
    scePrintf(STR_003FC520);
}

void njGetMatrix(NJS_MATRIX *md) {
    thMtxCopy(md, njCurrentMatrix);
}

void njGetMotionRotate(void) {
    scePrintf(STR_003FC538);
}

void njGetMotionScale(void) {
    scePrintf(STR_003FC550);
}

void njGetMotionTranslate(void) {
    scePrintf(STR_003FC568);
}

void njGetPaletteData(void) {
    scePrintf(STR_003FC580);
}

void njGetPaletteMode(void) {
    scePrintf(STR_003FC598);
}

void njGetPeripheral(void) {
    scePrintf(STR_003FC5B0);
}

/* the normal of a triangle's plane, not a unit one */
void njGetPlaneNormal(NJS_POINT3 *tri, NJS_VECTOR *normal) {
    NJS_VECTOR a;
    NJS_VECTOR b;
    f32 normalX;

    a.x = tri[1].x - tri[0].x;
    a.y = tri[1].y - tri[0].y;
    a.z = tri[1].z;
    a.z = a.z - tri[0].z; /* matching quirk: two statements */
    b.x = tri[2].x - tri[0].x;
    b.y = tri[2].y - tri[0].y;
    b.z = tri[2].z - tri[0].z;
    normalX = (a.y * b.z) - (a.z * b.y);
    normal->y = (a.z * b.x) - (a.x * b.z);
    normal->z = (a.x * b.y) - (a.y * b.x);
    normal->x = normalX;
}

void njGetPlaneNormal2(void) {
    scePrintf(STR_003FC5C8);
}

/* matching quirk: stored by byte offset; as members of NjSystemAttr the
 * compiler moves the stores past the loads */
void njGetSystemAttr(void *attr) {
    *(s32 *)((u8 *)(attr) + 0) = (s32) njTexFilterMode;
    *(s32 *)((u8 *)(attr) + 4) = (s32) njTexClamp;
    *(s32 *)((u8 *)(attr) + 8) = (s32) njTexFlip;
    *(s32 *)((u8 *)(attr) + 0xC) = (s32) njPolygonCullingMode;
    *(s32 *)((u8 *)(attr) + 0x10) = (s32) njCheapShadowMode;
    *(u8 *)((u8 *)(attr) + 0x14) = (u8) njMipmapAdjustValue;
    *(u8 *)((u8 *)(attr) + 0x15) = (u8) njSuperSample;
    *(u8 *)((u8 *)(attr) + 0x16) = (u8) njBlendSrcMode;
    *(u8 *)((u8 *)(attr) + 0x17) = (u8) njBlendDstMode;
    *(u8 *)((u8 *)(attr) + 0x18) = (u8) njSystemAttr18;
    *(u8 *)((u8 *)(attr) + 0x19) = (u8) njTexShadingMode;
}

void sysPerfStatsGet(void) {
}

typedef struct {
    s32 type;
    u16 width, height;
} TexSlotFormat;

s32 thTexSlotSetFormat(s32 slot, TexSlotFormat *format) {
    thTexSetFormat(slot + 0x18, format->type, format->width, format->height);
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
    scePrintf(STR_003FC5E0);
}

void njHermiteSpline(void) {
    scePrintf(STR_003FC5F8);
}

void func_002594B0(s32 value) {
    njSystemAttr18 = value;
}

void njInit3D(s32 buffer, s32 size) {
    njVertexBuffer = buffer;
    njVertexBufferSize = size;
}

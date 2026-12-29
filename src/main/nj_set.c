/* Ninja's njSet...: lights, fog, textures, callbacks and other state. */
#include "nj_sprite.h"
#include "common.h"
#include "ninja.h"

typedef struct {
    u8 unk0[0x20];
    f32 a;
    f32 b;
} S;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V;

typedef struct {
    u32 format;
    u16 width;
    u16 height;
} PvrHeader;

typedef struct {
    u32 *texture;
    u32 attr;
    u32 gbix;
} Entry;

typedef struct {
    u8 unk0[0x14];
    u32 *texture;
    u8 unk18[0x1C];
    s32 unk34;
} Slot;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} E;

typedef struct {
    f32 m[16];
} Matrix;

typedef struct {
    NJS_VECTOR pos;
    NJS_VECTOR vec;
    s32 roll;
    s32 ang;
    f32 cx;
    f32 cy;
} Camera;

extern s32 njCheapShadowSet;
extern s32 njCheapShadowMode;
extern s32 njCnkBlendMode;
extern s32 njCnkMotion;
extern f32 njCnkMotionFrame;
extern s32 njCnkMotionNode;
extern void scePrintf(const char *format, ...);
extern s32 njConstantAttrAnd;
extern s32 njConstantAttrOr;
extern V njConstantMaterial;
extern u32 njConstantMaterialPacked;
extern s32 thDrawFrameCallback;
extern s32 thFadeColor;
extern s32 njFogColor;
extern f32 njFogTable[];
extern f32 thFogTableEnd;
extern f32 thFogTableStart;
extern void vifDirectSend(void *, s32);
extern void thMtxCopy(s32);
extern u32 *thTexListGetNum();
extern s32 *thTexMemListGet();
extern s32 njPaletteMode;
extern void thSetPaletteData(s32, s32, s32, s32);
extern s32 njCurrentTextureNum;
extern u32 njQuadColor;
extern u32 njQuadGbix;
extern s32 D_002E7510;
extern f32 njScreen[];
extern void thScreenPacketUpdate(void);
extern s32 njPolygonCullingMode;
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 njTexFilterMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern s32 D_002E8470;
extern s32 njTexShadingMode;
extern s32 njMipmapAdjustValue;
extern s32 njSuperSample;
extern NJS_TEXLIST *njCurrentTexList;
extern void thTexSetFormat();
extern u8 *njLoadPvrHeader(PvrHeader *, u32 *, u8 *);
extern void thTexInfoCopy(u32 *, u32 **);
extern NJS_TEXLIST njSingleTexList;
extern E njSingleTexName;
extern s32 thTexMemListFind(void);
extern void (*njVSyncCallback)(void);
extern s32 njVSyncHandlerId;
extern void njVSyncHandler(void);
extern s32 AddIntcHandler(s32, void (*)(void), s32);
extern s32 RemoveIntcHandler(s32, s32);
extern s32 njVertexBuffer;
extern s32 D_002E6C38;
extern f32 sinf(f32);
extern f32 sqrtf(f32);
f32 njTan(s32);
extern f32 tanf(f32);
extern void gsSetClearColor(s32, s32, s32, s32);
extern Matrix njViewMatrix;
extern Matrix njCameraMatrix;
extern Matrix *njMatrixStack;
extern f32 njCameraScreenX;
extern f32 njCameraScreenY;
extern f32 njAspectX;
extern s32 njMatrixStackDepth;
extern Matrix njIdentityMatrix;
extern void njMultiMatrix(Matrix *, Matrix *);
extern void njScale(Matrix *, f32, f32, f32);

void njSetBorderColor(u32 color) {
    gsSetClearColor((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF, color >> 24);
}

/* what Ninja calls njSetCamera: the view matrix from the eye, the direction and the roll */
void njSetCamera(Camera *c) {
    f32 s, co;
    f32 d, h, len;
    f32 sx, cx;
    f32 sy, cy;
    f32 *m = njCameraMatrix.m;

    s = njSin(-c->roll);
    co = njCos(-c->roll);
    d = c->vec.x * c->vec.x + c->vec.z * c->vec.z;
    h = sqrtf(d);
    len = 1.0f / sqrtf(c->vec.y * c->vec.y + d);
    cx = h * len;
    sx = c->vec.y * len;
    if (d > 0.000001f) {
        f32 t = 1.0f / sqrtf(d);

        cy = c->vec.z * t;
        sy = -c->vec.x * t;
    } else {
        sy = 0.0f;
        cy = 1.0f;
    }
    njCurrentMatrix = njMatrixStack->m;
    njMatrixStackDepth = 1;
    m[6] = sx;
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[0] = co * cy - s * sx * sy;
    m[1] = s * cy + co * sx * sy;
    m[2] = -cx * sy;
    m[4] = -s * cx;
    m[5] = co * cx;
    m[8] = co * sy + s * sx * cy;
    m[9] = s * sy - co * sx * cy;
    m[10] = cx * cy;
    m[12] = -c->pos.x * m[0] + -c->pos.y * m[4] + -c->pos.z * m[8];
    m[13] = -c->pos.x * m[1] + -c->pos.y * m[5] + -c->pos.z * m[9];
    m[14] = -c->pos.x * m[2] + -c->pos.y * m[6] + -c->pos.z * m[10];
    m[15] = 1.0f;
    *njMatrixStack = njIdentityMatrix;
    njScale(njMatrixStack, -1.0f, -1.0f, 1.0f);
    njMultiMatrix(njMatrixStack, &njCameraMatrix);
    njViewMatrix = *njMatrixStack;
    njScreen[0] = njScreen[1] / njAspectX / (njTan(c->ang / 2) * 2.0f);
    njCameraScreenX = -c->cx;
    njCameraScreenY = -c->cy;
    thScreenPacketUpdate();
}

void njSetCameraAngle(u8 *p, s32 value) {
    *(s32 *)(p + 0x1C) = value;
}

void njSetCameraDepth(S *s, f32 a, f32 b) {
    s->b = b;
    s->a = a;
    if (s->a < -65535.0f) {
        s->a = -65535.0f;
    } else if (-1.0f < s->a) {
        s->a = -1.0f;
    }
    if (s->b < -65535.0f) {
        s->b = -65535.0f;
    } else if (-1.0f < s->b) {
        s->b = -1.0f;
    }
}

void njSetCheapShadowMode(s32 arg0) {
    njCheapShadowSet = 1;
    njCheapShadowMode = arg0;
}

void njSetCnkBlendMode(s32 value) {
    njCnkBlendMode = value;
}

void njCnkStartMotion(s32 arg0, f32 fparg0) {
    njCnkMotion = arg0;
    njCnkMotionFrame = fparg0;
    njCnkMotionNode = 0;
}

void njSetCnkMotion(s32 arg0, f32 fparg0) {
    njCnkMotion = arg0;
    njCnkMotionFrame = fparg0;
    njCnkMotionNode = 0;
}

void njCnkNextMotionNode(void) {
    njCnkMotionNode += 1;
}

void njSetColorClamp(void) {
    scePrintf(STR_003FCE78);
}

void njSetConstantAttr(s32 arg0, s32 arg1) {
    njConstantAttrAnd = arg0;
    njConstantAttrOr = arg1;
}

void njSetConstantMaterial(V *v) {
    njConstantMaterialPacked = ((u8)(v->x * 100.0f) << 24) | ((u8)(v->y * 100.0f) << 16) | ((u8)(v->z * 100.0f) << 8) | (u8)(v->w * 100.0f);
    njConstantMaterial.x = v->x;
    njConstantMaterial.y = v->y;
    njConstantMaterial.z = v->z;
    njConstantMaterial.w = v->w;
}

void njSetCurrentMotion(void) {
    scePrintf(STR_003FCE90);
}

void njSetDepthQueue(void) {
    scePrintf(STR_003FCEA8);
}

void njSetEORCallBackFunction(void) {
    scePrintf(STR_003FCEC0);
}

void thSetDrawFrameCallback(s32 value) {
    thDrawFrameCallback = value;
}

void njSetEasyLight(void) {
    scePrintf(STR_003FCEE0);
}

void njSetEasyLightColor(void) {
    scePrintf(STR_003FCEF0);
}

void njSetEasyLightIntensity(void) {
    scePrintf(STR_003FCF08);
}

void thSetFadeColor(s32 value) {
    thFadeColor = value;
}

void njSetFogColor(u32 arg0) {
    njFogColor = ((arg0 & 0xFF) << 0x10) | (arg0 & 0xFF00) | ((arg0 >> 0x10) & 0xFF);
}

void njSetFogDensity(void) {
}

void njSetFogTable(f32 *table) {
    u64 packet[4];
    s32 start;
    s32 end;
    s32 i;
    s32 j;
    for (i = 0; i < 128; i++) {
        njFogTable[i] = table[i];
    }
    start = 0;
    end = 0;
    for (i = 0; i < 128; i++) {
        if (njFogTable[i] > 0.0f) {
            start = i;
            break;
        }
    }
    if (i != 128) {
        for (j = i; j < 128; j++) {
            if (njFogTable[j] <= 0.0f) {
                end = j;
                break;
            }
        }
        if (j == 128) {
            for (j = 127; j > start; j--) {
                if (njFogTable[j] != njFogTable[127]) {
                    end = j + 1;
                    break;
                }
            }
        }
    }
    if (end == 0 && start == 0) {
        thFogTableEnd = 0.0f;
        thFogTableStart = 0.0f;
    } else {
        if (njFogTable[end] == 0.0f) {
            end--;
        }
        thFogTableEnd = end * 511.9921875f;
        thFogTableStart = start * 511.9921875f;
    }
    packet[0] = 0x1000000000008001UL;
    packet[1] = 0xE;
    packet[3] = 0x3D;
    ((u32 *) packet)[4] = njFogColor;
    vifDirectSend(packet, 2);
}

void njSetLight(void) {
    scePrintf(STR_003FCF28);
}

void njSetLightAlpha(void) {
    scePrintf(STR_003FCF38);
}

void njSetLightAngle(void) {
    scePrintf(STR_003FCF50);
}

void njSetLightColor(void) {
    scePrintf(STR_003FCF68);
}

void njSetLightDirection(void) {
    scePrintf(STR_003FCF80);
}

void njSetLightIntensity(void) {
    scePrintf(STR_003FCF98);
}

void njSetLightLocation(void) {
    scePrintf(STR_003FCFB0);
}

void njSetLightRange(void) {
    scePrintf(STR_003FCFC8);
}

void njSetMatrix(s32 arg0) {
    s32 var_a0;

    var_a0 = arg0;
    if (var_a0 == 0) {
        var_a0 = (s32)njCurrentMatrix;
    }
    thMtxCopy(var_a0);
}

void njSetMotionCallback(void) {
    scePrintf(STR_003FCFE0);
}

void njSetNextMotionNode(void) {
    scePrintf(STR_003FCFF8);
}

void njSetPaletteBankNum(s32 a, s32 value) {
    *(s32 *)((u8 *)thTexListGetNum(a) + 4) = value;
}

void njSetPaletteBankNumG(s32 number, s32 bank) {
    s32 *entry = thTexMemListGet(number);

    if (entry != 0) {
        entry[1] = bank;
    } else {
        scePrintf(STR_003FD010, number);
        while (1) {
        }
    }
}

void njSetPaletteData(s32 a, s32 b, s32 c) {
    thSetPaletteData(njPaletteMode, a, b, c);
}

void njSetPaletteMode(s32 value) {
    njPaletteMode = value;
}

void func_0025D020(void) {
}

void njSetPvmTextureList(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 var_a2;
    s32 var_a3;
    void *var_a1;
    var_a1 = arg1;
    var_a2 = arg2;
    var_a3 = arg3;
    *((void **) (((u8 *) arg0) + 0)) = var_a1;
    *((s32 *) (((u8 *) arg0) + 4)) = var_a3;
    if (var_a3 > 0) {
        do {
            *((s32 *) (((u8 *) var_a1) + 0)) = var_a2;
            var_a3 -= 1;
            *((s32 *) (((u8 *) var_a1) + 4)) = 0;
            var_a2 += 0x1C;
            *((s32 *) (((u8 *) var_a1) + 8)) = 0;
            var_a1 += 0xC;
        }
        while (var_a3 != 0);
    }
}

void njSetQuadTexture(s32 tex, u32 color) {
    u32 *p = thTexListGetNum(tex);
    s32 first;

    njCurrentTextureNum = tex;
    if (p == 0) {
        scePrintf(STR_003FD050, tex);
        for (;;) {
        }
    }
    first = *p;
    njQuadColor = ((color >> 1) & 0xFF000000) | (color & 0xFFFFFF);
    njQuadGbix = first;
}

void njSetQuadTextureColor(u32 arg0) {
    njQuadColor = ((arg0 >> 1) & 0xFF000000) | (arg0 & 0xFFFFFF);
}

void njSetQuadTextureG(s32 arg0, u32 arg1) {
    njQuadGbix = arg0;
    njQuadColor = ((arg1 >> 1) & 0xFF000000) | (arg1 & 0xFFFFFF);
}

void func_0025D158(s32 value) {
    D_002E7510 = value;
}

void njSetScreen(f32 *src) {
    njScreen[0] = src[0];
    njScreen[3] = src[3];
    njScreen[4] = src[4];
    thScreenPacketUpdate();
}

void njSetScreenDist(f32 a) {
    njScreen[0] = a;
    thScreenPacketUpdate();
}

void njSetSizeYUV420(void) {
    scePrintf(STR_003FD080);
}

void njSetSystemAttr(void *arg0) {
    njTexFilterMode = *(s32 *)((u8 *)(arg0) + 0);
    njTexClamp = *(s32 *)((u8 *)(arg0) + 4);
    njTexFlip = *(s32 *)((u8 *)(arg0) + 8);
    njPolygonCullingMode = *(s32 *)((u8 *)(arg0) + 0xC);
    njCheapShadowMode = *(s32 *)((u8 *)(arg0) + 0x10);
    njMipmapAdjustValue = (s32) *(s8 *)((u8 *)(arg0) + 0x14);
    njSuperSample = (s32) *(s8 *)((u8 *)(arg0) + 0x15);
    njBlendSrcMode = (s32) *(s8 *)((u8 *)(arg0) + 0x16);
    njBlendDstMode = (s32) *(s8 *)((u8 *)(arg0) + 0x17);
    D_002E8470 = (s32) *(s8 *)((u8 *)(arg0) + 0x18);
    njTexShadingMode = (s32) *(s8 *)((u8 *)(arg0) + 0x19);
}

void njSetTexture(s32 value) {
    njCurrentTexList = value;
}

void njSetTextureInfo(s32 *out, s32 first, s32 b, s32 c, s32 d) {
    *out = first;
    thTexSetFormat(out + 1, b, c, d);
}

void func_0025D260(void) {
}

void njSetTextureName(Entry *entry, u32 *data, u32 gbix, u32 attr) {
    PvrHeader header;
    u32 number[4];
    u8 *pixels = (u8 *)data;
    s32 loaded = 0;

    entry->texture = data;
    entry->attr = attr;
    if (attr & 0x40000000) {
        pixels = njLoadPvrHeader(&header, number, (u8 *)*data);
        if (pixels != 0) {
            loaded = 1;
            *data = (u32)pixels;
            thTexSetFormat(data + 1, header.format, header.width, header.height);
            entry->gbix = number[0];
        }
    }
    if (attr & 0x800000) {
        entry->gbix = gbix;
    }
    if (loaded) {
        Slot *slot = thTexMemListGet(entry->gbix);

        u32 *texture = entry->texture;

        entry->attr |= 0x800000;
        if (slot != 0) {
            thTexInfoCopy(texture, &slot->texture);
            slot->texture = (u32 *)pixels;
            slot->unk34 = 0;
            entry->texture = 0;
        }
    }
}

s32 njSetTextureNum(u32 n) {
    if (njCurrentTexList == 0) {
    fail:
        return -1;
    }
    if (njCurrentTexList->nbTexture < n) {
        goto fail;
    }
    njCurrentTextureNum = n;
    return 1;
}

s32 njSetTextureNumG(void) {
    s32 entry = thTexMemListFind();

    if (entry == 0) {
        return -1;
    }
    njSingleTexList.textures = &njSingleTexName;
    njSingleTexName.unk8 = entry;
    njSingleTexList.nbTexture = 1;
    njCurrentTextureNum = 0;
    njCurrentTexList = &njSingleTexList;
    return 1;
}

void func_0025D3F8(void) {
}

void njSetTexturePath(void) {
    scePrintf(STR_003FD098);
}

void njSetUserLight(void) {
    scePrintf(STR_003FD0B0);
}

static inline void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

/* int with no value: with void the -1 lands in another register */
s32 njSetVSyncFunction(void (*handler)(void)) {
    if (handler != 0) {
        disable();
        if (njVSyncCallback == 0) {
            njVSyncHandlerId = AddIntcHandler(2, njVSyncHandler, 0);
        }
        njVSyncCallback = handler;
        __asm__ volatile("ei");
    } else {
        disable();
        RemoveIntcHandler(2, njVSyncHandlerId);
        njVSyncCallback = 0;
        njVSyncHandlerId = -1;
        __asm__ volatile("ei");
    }
}

void njSetVertexBuffer(void) {
    scePrintf(STR_003FD0C0, njVertexBuffer);
}

void njSetWaitVsyncCount(void) {
    scePrintf(STR_003FD0D8);
}

void func_0025D518(s32 value) {
    D_002E6C38 = value;
}

f32 njSin(s32 x) {
    return sinf(x * 6.283184 / 65536.0);
}

void njSpecularMode(void) {
    scePrintf(STR_003FD0F8);
}

f32 njSqrt(f32 x) {
    return sqrtf(x);
}

void njStopDisplay(void) {
    scePrintf(STR_003FD108);
}

void njSubMatrix(void) {
    scePrintf(STR_003FD118);
}

void njSubVector(void) {
    scePrintf(STR_003FD128);
}

void njSuperSampleMode(s32 value) {
    njSuperSample = value;
}

f32 njTan(s32 x) {
    return tanf(x * 6.283184 / 65536.0);
}

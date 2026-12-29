/* Ninja's njSet...: lights, fog, textures, callbacks and other state. */
#include "ninja.h"

typedef struct {
    u32 format;
    u16 width;
    u16 height;
} PvrHeader;

/* a whole matrix, for copying one */
typedef struct {
    NJS_MATRIX m;
} MatrixCopy;

/* bytes of each NJS_TEXNAME's part of njSetPvmTextureList's buffer */
#define PVM_NAME_SIZE 0x1C

/* the fog table has 128 entries over this range of 1/w */
#define NJD_FOG_STEP 511.9921875f

extern s32 njCheapShadowSet;
extern s32 njCheapShadowMode;
extern s32 njCnkBlendMode;
extern s32 njCnkMotion;
extern f32 njCnkMotionFrame;
extern s32 njCnkMotionNode;
extern void scePrintf(const char *format, ...);
extern s32 njConstantAttrAnd;
extern s32 njConstantAttrOr;
extern NJS_ARGB njConstantMaterial;
extern u32 njConstantMaterialPacked;
extern s32 thDrawFrameCallback;
extern s32 thFadeColor;
extern s32 njFogColor;
extern f32 njFogTable[];
extern f32 thFogTableEnd;
extern f32 thFogTableStart;
extern void vifDirectSend(void *, s32);
extern void thMtxCopy(NJS_MATRIX *md, NJS_MATRIX *ms);
extern NJS_TEXMEMLIST *thTexListGetNum();
extern NJS_TEXMEMLIST *thTexMemListGet();
extern s32 njPaletteMode;
extern void thSetPaletteData(s32, s32, s32, s32);
extern s32 njCurrentTextureNum;
extern u32 njQuadColor;
extern u32 njQuadGbix;
extern s32 D_002E7510;
extern NJS_SCREEN njScreen;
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
extern void thTexInfoCopy(NJS_TEXINFO *from, NJS_TEXINFO *to);
extern NJS_TEXLIST njSingleTexList;
extern NJS_TEXNAME njSingleTexName;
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
f32 njTan(Angle);
extern f32 tanf(f32);
extern void gsSetClearColor(s32, s32, s32, s32);
extern MatrixCopy njViewMatrix;
extern MatrixCopy njCameraMatrix;
extern MatrixCopy *njMatrixStack;
extern f32 njCameraScreenX;
extern f32 njCameraScreenY;
extern f32 njAspectX;
extern s32 njMatrixStackDepth;
extern MatrixCopy njIdentityMatrix;
extern void njMultiMatrix(NJS_MATRIX *m, NJS_MATRIX *m2);
extern void njScale(NJS_MATRIX *m, f32 x, f32 y, f32 z);

void njSetBorderColor(u32 color) {
    gsSetClearColor((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF, color >> 24);
}

/* what Ninja calls njSetCamera: the view matrix from the eye, the direction and the roll */
void njSetCamera(NJS_CAMERA *c) {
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
    njScale((NJS_MATRIX *)njMatrixStack, -1.0f, -1.0f, 1.0f);
    njMultiMatrix((NJS_MATRIX *)njMatrixStack, (NJS_MATRIX *)&njCameraMatrix);
    njViewMatrix = *njMatrixStack;
    njScreen.dist = njScreen.w / njAspectX / (njTan(c->ang / 2) * 2.0f);
    njCameraScreenX = -c->nclip;
    njCameraScreenY = -c->fclip;
    thScreenPacketUpdate();
}

void njSetCameraAngle(NJS_CAMERA *camera, Angle ang) {
    camera->ang = ang;
}

/* both kept in -65535 to -1 */
void njSetCameraDepth(NJS_CAMERA *camera, f32 nclip, f32 fclip) {
    camera->fclip = fclip;
    camera->nclip = nclip;
    if (camera->nclip < -65535.0f) {
        camera->nclip = -65535.0f;
    } else if (-1.0f < camera->nclip) {
        camera->nclip = -1.0f;
    }
    if (camera->fclip < -65535.0f) {
        camera->fclip = -65535.0f;
    } else if (-1.0f < camera->fclip) {
        camera->fclip = -1.0f;
    }
}

void njSetCheapShadowMode(s32 mode) {
    njCheapShadowSet = 1;
    njCheapShadowMode = mode;
}

void njSetCnkBlendMode(s32 value) {
    njCnkBlendMode = value;
}

void njCnkStartMotion(void *motion, f32 frame) {
    njCnkMotion = (s32)motion;
    njCnkMotionFrame = frame;
    njCnkMotionNode = 0;
}

void njSetCnkMotion(void *motion, f32 frame) {
    njCnkMotion = (s32)motion;
    njCnkMotionFrame = frame;
    njCnkMotionNode = 0;
}

void njCnkNextMotionNode(void) {
    njCnkMotionNode += 1;
}

void njSetColorClamp(void) {
    scePrintf(STR_003FCE78);
}

void njSetConstantAttr(s32 and, s32 or) {
    njConstantAttrAnd = and;
    njConstantAttrOr = or;
}

/* also packed into a word, in hundredths */
void njSetConstantMaterial(NJS_ARGB *material) {
    njConstantMaterialPacked = ((u8)(material->a * 100.0f) << 24) | ((u8)(material->r * 100.0f) << 16) | ((u8)(material->g * 100.0f) << 8) | (u8)(material->b * 100.0f);
    njConstantMaterial.a = material->a;
    njConstantMaterial.r = material->r;
    njConstantMaterial.g = material->g;
    njConstantMaterial.b = material->b;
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

/* stored with red and blue exchanged, as the GS wants it */
void njSetFogColor(u32 c) {
    njFogColor = ((c & 0xFF) << 0x10) | (c & 0xFF00) | ((c >> 0x10) & 0xFF);
}

void njSetFogDensity(void) {
}

/* finds where the fog starts and ends, and gives the GS its colour */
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
        thFogTableEnd = end * NJD_FOG_STEP;
        thFogTableStart = start * NJD_FOG_STEP;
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

void njSetMatrix(NJS_MATRIX *md, NJS_MATRIX *ms) {
    if (md == 0) {
        md = (NJS_MATRIX *)njCurrentMatrix;
    }
    thMtxCopy(md, ms);
}

void njSetMotionCallback(void) {
    scePrintf(STR_003FCFE0);
}

void njSetNextMotionNode(void) {
    scePrintf(STR_003FCFF8);
}

void njSetPaletteBankNum(s32 number, s32 bank) {
    thTexListGetNum(number)->bank = bank;
}

void njSetPaletteBankNumG(s32 number, s32 bank) {
    NJS_TEXMEMLIST *entry = thTexMemListGet(number);

    if (entry != 0) {
        entry->bank = bank;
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

void njSetPvmTextureList(NJS_TEXLIST *texlist, NJS_TEXNAME *texname, s32 buffer, s32 num) {
    texlist->textures = texname;
    texlist->nbTexture = num;
    if (num > 0) {
        do {
            texname->filename = (void *)buffer;
            num--;
            texname->attr = 0;
            buffer += PVM_NAME_SIZE;
            texname->texaddr = 0;
            texname++;
        } while (num != 0);
    }
}

void njSetQuadTexture(s32 tex, u32 color) {
    NJS_TEXMEMLIST *p = thTexListGetNum(tex);
    s32 first;

    njCurrentTextureNum = tex;
    if (p == 0) {
        scePrintf(STR_003FD050, tex);
        for (;;) {
        }
    }
    first = p->globalIndex;
    njQuadColor = ((color >> 1) & 0xFF000000) | (color & 0xFFFFFF);
    njQuadGbix = first;
}

/* the alpha is halved: the GS has 0x80 for opaque */
void njSetQuadTextureColor(u32 color) {
    njQuadColor = ((color >> 1) & 0xFF000000) | (color & 0xFFFFFF);
}

void njSetQuadTextureG(s32 globalIndex, u32 color) {
    njQuadGbix = globalIndex;
    njQuadColor = ((color >> 1) & 0xFF000000) | (color & 0xFFFFFF);
}

void func_0025D158(s32 value) {
    D_002E7510 = value;
}

void njSetScreen(NJS_SCREEN *screen) {
    njScreen.dist = screen->dist;
    njScreen.cx = screen->cx;
    njScreen.cy = screen->cy;
    thScreenPacketUpdate();
}

void njSetScreenDist(f32 dist) {
    njScreen.dist = dist;
    thScreenPacketUpdate();
}

void njSetSizeYUV420(void) {
    scePrintf(STR_003FD080);
}

/* matching quirk: read by byte offset, as njGetSystemAttr writes */
void njSetSystemAttr(void *attr) {
    njTexFilterMode = *(s32 *)((u8 *)(attr) + 0);
    njTexClamp = *(s32 *)((u8 *)(attr) + 4);
    njTexFlip = *(s32 *)((u8 *)(attr) + 8);
    njPolygonCullingMode = *(s32 *)((u8 *)(attr) + 0xC);
    njCheapShadowMode = *(s32 *)((u8 *)(attr) + 0x10);
    njMipmapAdjustValue = (s32) *(s8 *)((u8 *)(attr) + 0x14);
    njSuperSample = (s32) *(s8 *)((u8 *)(attr) + 0x15);
    njBlendSrcMode = (s32) *(s8 *)((u8 *)(attr) + 0x16);
    njBlendDstMode = (s32) *(s8 *)((u8 *)(attr) + 0x17);
    D_002E8470 = (s32) *(s8 *)((u8 *)(attr) + 0x18);
    njTexShadingMode = (s32) *(s8 *)((u8 *)(attr) + 0x19);
}

void njSetTexture(NJS_TEXLIST *texlist) {
    njCurrentTexList = texlist;
}

void njSetTextureInfo(NJS_TEXINFO *info, void *texture, s32 type, s32 width, s32 height) {
    info->texaddr = texture;
    thTexSetFormat(&info->texsurface, type, width, height);
}

void func_0025D260(void) {
}

/* A name's file is a texture in memory: an NJS_TEXINFO (attr says so) or a
 * file's image.  It is loaded at once. */
void njSetTextureName(NJS_TEXNAME *texname, void *filename, u32 globalIndex, u32 attr) {
    PvrHeader header;
    u32 number[4];
    u8 *pixels = filename;
    s32 loaded = 0;

    texname->filename = filename;
    texname->attr = attr;
    if (attr & NJD_TEXATTR_TYPE_MEMORY) {
        NJS_TEXINFO *info = filename;

        pixels = njLoadPvrHeader(&header, number, info->texaddr);
        if (pixels != 0) {
            loaded = 1;
            info->texaddr = pixels;
            thTexSetFormat(&info->texsurface, header.format, header.width, header.height);
            texname->texaddr = number[0];
        }
    }
    if (attr & NJD_TEXATTR_GLOBALINDEX) {
        texname->texaddr = globalIndex;
    }
    if (loaded) {
        NJS_TEXMEMLIST *slot = thTexMemListGet(texname->texaddr);
        NJS_TEXINFO *info = texname->filename;

        texname->attr |= NJD_TEXATTR_GLOBALINDEX;
        if (slot != 0) {
            thTexInfoCopy(info, &slot->texinfo);
            slot->texinfo.texaddr = pixels;
            slot->texinfo.texsurface.pSurface = 0;
            texname->filename = 0;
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
    njSingleTexName.texaddr = entry;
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

f32 njSin(Angle ang) {
    return sinf(ang * 6.283184 / 65536.0);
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

f32 njTan(Angle ang) {
    return tanf(ang * 6.283184 / 65536.0);
}

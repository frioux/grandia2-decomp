/* The renderer: the screen and vertex packets sent to the VU. */
#include "common.h"

#define PUT(V, A)                              \
    {                                          \
        u64 *p = (u64 *)&thPacketBuffer[n];    \
        p[0] = (V);                            \
        p[1] = (A);                            \
    }                                          \
    n++
#define PUTR(V, A)                             \
    {                                          \
        u64 *p = (u64 *)&thPacketBuffer[n];    \
        p[1] = (A);                            \
        p[0] = (V);                            \
    }                                          \
    n++

typedef struct {
    u8 unk0[0x34];
    s32 loaded;
} Tex;

typedef union {
    struct {
        u64 value;
        u64 address;
    } reg;
    u32 w[4];
    f32 f[4];
} Qword;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} VertexTex;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Vertex;

typedef struct {
    f32 scale;
    f32 unk4;
    f32 unk8;
    f32 cx;
    f32 cy;
} Screen;

typedef f32 Matrix[4][4];

typedef struct {
    f32 v[7];
} E;

typedef struct {
    f32 color[4];
    f32 dir[3];
    f32 power;
} Source;

typedef struct {
    f32 x;
    f32 y;
    f32 fov;
    f32 far;
    f32 zoom;
    f32 cx;
    f32 cy;
} View;

extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern Screen njScreen;
extern Qword thPacketBuffer[];
extern Tex *thPacketTexId;
extern u32 thPacketClutId;
extern s32 thTexBindFlags(s32, s32, s32);
extern s32 thTexBind(Tex *, Qword *, s32 *, u32, s32);
extern void th_alphablend(Qword *);
extern u64 gsGetZbufPage(void);
extern s32 thFloatToFixed4(f32);
extern void vifDirectSend(Qword *, s32);
extern void scePrintf(const char *format, ...);
extern f32 thClipHalfSize[2];
void njUnitMatrix(Matrix);
void njMultiMatrix(Matrix, Matrix);
extern s32 thScreenPacketCount;
extern E thScreenPackets[];
extern f32 njAspectX;
extern f32 njAspectY;
extern f32 njCameraScreenX;
extern f32 njCameraScreenY;
extern char D_003FE020[];
extern Source thEasyLightPackets[];
extern s32 thEasyLightPacketCount;
extern f32 njCnkEasyLightColorR;
extern f32 njCnkEasyLightColorG;
extern f32 njCnkEasyLightColorB;
extern f32 njCnkEasyLightX;
extern f32 njCnkEasyLightY;
extern f32 njCnkEasyLightZ;
extern f32 njCnkEasyLightIntensity;
extern f32 njCnkEasyLightAmbientIntensity;
extern f32 njCnkSimpleLightColorR;
extern f32 njCnkSimpleLightColorG;
extern f32 njCnkSimpleLightColorB;
extern f32 njCnkSimpleLightX;
extern f32 njCnkSimpleLightY;
extern f32 njCnkSimpleLightZ;
extern f32 njCnkSimpleLightIntensity;
extern f32 njCnkSimpleLightAmbientIntensity;
extern char D_003FE058[];
extern s32 thCurrentScreenPacket;
extern f32 thViewScreenMatrix[];
extern f32 thClipMatrix[];
extern f32 thWindowMatrix[];
extern void vifUnpackBegin(void);
extern void njTransposeMatrix(f32 *);
extern void vifUnpackAddQwords(void *, s32);
extern void vifUnpackEnd(s32);

/* Draw count vertices of a polygon in screen space as one GIF packet. */
void __th_MakePolygonPacket(Tex *tex, void *vertices, s32 count, s32 flags, u32 clut) {
    s32 n;
    s32 textured, blend;
    s32 regs;
    s32 trans, filter, src, dst;
    s32 reload;
    s32 i;
    s32 type;
    s32 prim;
    u64 mask, zbuf, zbp, tag, primTag;
    f32 x, y, z, u, v;
    u32 color;
    s32 r, g, b, a;

    textured = 1;
    n = 0;
    blend = 0;
    trans = flags >> 1;
    trans &= 1;
    filter = flags >> 10;
    filter &= 1;
    src = (u32)flags >> 28;
    dst = (flags >> 24) & 0xF;
    if (src != njBlendSrcMode || dst != njBlendDstMode) {
        njBlendSrcMode = src;
        njBlendDstMode = dst;
    }
    if (tex != 0) {
        if (tex != thPacketTexId) {
            thPacketTexId = tex;
            thPacketClutId = clut;
            reload = 0;
        } else if (tex->loaded == 0) {
            reload = 1;
            if (clut != 0xFFFFFFFF) {
                if (thPacketClutId != clut) {
                    reload = 0;
                }
            }
            thPacketClutId = clut;
        } else {
            reload = -1;
        }
        if (reload != -1) {
            if (thTexBind(tex, thPacketBuffer, &n, clut, thTexBindFlags(trans, filter, reload)) == 0) {
                return;
            }
        }
    } else {
        textured = 0;
    }
    regs = 4;
    if (trans) {
        regs = 5;
        blend = 1;
    }
    if (flags & 0x1840) {
        regs++;
    }
    PUT(regs | (1UL << 60), 0xE);
    PUTR(0x5000D, 0x47);
    PUTR(1, 0x1A);
    th_alphablend(&thPacketBuffer[n]);
    n++;
    if (trans) {
        PUTR(0, 0x4A);
        mask = 1;
    } else {
        mask = 0;
    }
    {
        u64 *p = (u64 *)&thPacketBuffer[n];

        p[1] = 0x4E;
    }
    zbp = gsGetZbufPage();
    zbuf = (mask << 32) | 0x3A000000;
    {
        u64 *p = (u64 *)&thPacketBuffer[n];

        p[0] = zbp | zbuf;
    }
    n++;
    if (flags & 0x40) {
        PUTR(0, 8);
    } else if (flags & 0x1800) {
        s32 cu, cv;

        if (flags & 0x800) {
            cu = 1;
        } else {
            cu = 0;
        }
        if (flags & 0x1000) {
            cv = 1;
        } else {
            cv = 0;
        }
        PUT(cu | (cv << 2), 8);
    }
    if (flags & 1) {
        type = 5;
    } else if (flags & 4) {
        type = 6;
    } else if (flags & 8) {
        type = 1;
    } else if (flags & 0x10) {
        type = 2;
    } else if (flags & 0x20) {
        type = 3;
    } else {
        type = 4;
    }
    prim = type | (1 << 3) | (textured << 4) | (blend << 6);
    tag = (3UL << 60) | (count | 0x8000);
    primTag = ((u64)prim << 47) | (1UL << 46);
    i = 0;
    tag |= primTag;
    {
        Qword *p = thPacketBuffer;

        p[n].reg.value = tag;
        p[n].reg.address = 0x512;
        n++;
    }
    for (; i < count; i++) {
        if (textured) {
            x = ((VertexTex *)vertices)[i].x;
            y = ((VertexTex *)vertices)[i].y;
            z = ((VertexTex *)vertices)[i].z;
            u = ((VertexTex *)vertices)[i].u;
            v = ((VertexTex *)vertices)[i].v;
            color = ((VertexTex *)vertices)[i].color;
        } else {
            x = ((Vertex *)vertices)[i].x;
            y = ((Vertex *)vertices)[i].y;
            z = ((Vertex *)vertices)[i].z;
            u = 0.0f;
            v = 0.0f;
            color = ((Vertex *)vertices)[i].color;
        }
        thPacketBuffer[n].f[0] = u;
        thPacketBuffer[n].f[1] = v;
        thPacketBuffer[n].f[2] = 1.0f;
        thPacketBuffer[n].f[3] = 1.0f;
        n++;
        if (textured) {
            r = (color >> 17) & 0x7F;
            g = (color >> 9) & 0x7F;
            a = color >> 24;
            b = (color >> 1) & 0x7F;
            if (a == 0x80) {
                a = 0x7F;
            } else {
                a &= 0x7F;
            }
        } else {
            r = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            b = color & 0xFF;
            a = color >> 25;
        }
        thPacketBuffer[n].w[0] = r;
        thPacketBuffer[n].w[1] = g;
        thPacketBuffer[n].w[2] = b;
        thPacketBuffer[n].w[3] = a;
        n++;
        thPacketBuffer[n].w[0] = thFloatToFixed4(x + (njDisplayOffsetX + 2048.0f - 640.0f + njScreen.cx));
        thPacketBuffer[n].w[1] = thFloatToFixed4(y + (njDisplayOffsetY + 2048.0f - 480.0f + njScreen.cy));
        thPacketBuffer[n].w[2] = (u32)z;
        thPacketBuffer[n].w[3] = 1;
        n++;
    }
    if (n > 3000) {
        scePrintf(STR_003FDFE8, n, 3000);
        while (1) {
        }
    }
    vifDirectSend(thPacketBuffer, n);
}

/* the view-screen matrix and the two matrices used for clipping */
void thMakeViewMatrices(Matrix screen, Matrix clip, Matrix window, f32 scrz, f32 ax, f32 ay, f32 cx, f32 cy,
                   f32 zmin, f32 zmax, f32 nearz, f32 farz) {
    Matrix mt;
    f32 az;
    f32 cz;
    f32 gx;
    f32 gy;

    az = farz * nearz * (-zmin + zmax) / (-nearz + farz);
    cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
    njUnitMatrix(screen);
    screen[1][1] = screen[0][0] = scrz;
    screen[2][2] = 0.0f;
    screen[3][3] = 0.0f;
    screen[2][3] = screen[3][2] = 1.0f;
    njUnitMatrix(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[0][3] = cx;
    mt[1][3] = cy;
    mt[2][3] = cz;
    njMultiMatrix(screen, mt);
    gx = nearz * thClipHalfSize[0] / scrz;
    gy = nearz * thClipHalfSize[1] / scrz;
    njUnitMatrix(clip);
    clip[3][3] = 0.0f;
    clip[3][2] = 1.0f;
    clip[2][2] = (farz + nearz) / (farz - nearz);
    clip[2][3] = farz * nearz * -2.0f / (farz - nearz);
    clip[1][1] = (nearz + nearz) / (gy + gy);
    clip[0][0] = (nearz + nearz) / (gx + gx);
    njUnitMatrix(window);
    window[0][3] = cx;
    window[1][3] = cy;
    window[3][3] = 1.0f;
    window[0][0] = scrz * ax * gx / nearz;
    window[1][1] = scrz * ay * gy / nearz;
    window[2][2] = (-zmax + zmin) * 0.5f;
    window[2][3] = (zmax + zmin) * 0.5f;
}

E *__th_get_pkt_screen_idx(void) {
    E *e = thScreenPackets;
    s32 i;
    E **slot; /* the odd return is needed to match */
    for (i = 0; i < thScreenPacketCount; i++, e++) {
        if (e->v[0] == njAspectX && e->v[1] == njAspectY && e->v[2] == njCameraScreenX && e->v[3] == njCameraScreenY
            && e->v[4] == njScreen.scale && e->v[5] == njScreen.cx && e->v[6] == njScreen.cy) {
            return e;
        }
    }
    if (thScreenPacketCount + 1 >= 0xA) {
        scePrintf(D_003FE020);
        for (;;) {
        }
    }
    i = thScreenPacketCount++;
    e = &thScreenPackets[i];
    e->v[0] = njAspectX;
    e->v[1] = njAspectY;
    e->v[2] = njCameraScreenX;
    e->v[3] = njCameraScreenY;
    e->v[4] = njScreen.scale;
    e->v[5] = njScreen.cx;
    e->v[6] = njScreen.cy;
    return *(slot = &e);
}

Source *__th_get_pkt_light_e_idx(s32 kind) {
    Source *source;
    s32 i;
    source = thEasyLightPackets;
    if (kind == 0x16) {
        for (i = 0; i < thEasyLightPacketCount; i++, source++) {
            if ((((((((source->color[0] == njCnkEasyLightX) && (source->color[1] == njCnkEasyLightY)) && (source->color[2] == njCnkEasyLightZ)) && (source->color[3] == njCnkEasyLightIntensity)) && (source->power == njCnkEasyLightAmbientIntensity)) && (source->dir[0] == njCnkEasyLightColorR)) && (source->dir[1] == njCnkEasyLightColorG)) && (source->dir[2] == njCnkEasyLightColorB)) {
                return source;
            }
        }
    } else
        if (kind == 0x1E) {
        for (i = 0; i < thEasyLightPacketCount; i++, source++) {
            if ((((((((source->color[0] == njCnkSimpleLightX) && (source->color[1] == njCnkSimpleLightY)) && (source->color[2] == njCnkSimpleLightZ)) && (source->color[3] == njCnkSimpleLightIntensity)) && (source->power == njCnkSimpleLightAmbientIntensity)) && (source->dir[0] == njCnkSimpleLightColorR)) && (source->dir[1] == njCnkSimpleLightColorG)) && (source->dir[2] == njCnkSimpleLightColorB)) {
                return source;
            }
        }
    }
    if (thEasyLightPacketCount >= 20) {
        scePrintf(D_003FE058);
        return thEasyLightPackets;
    }
    i = thEasyLightPacketCount++;
    source = &thEasyLightPackets[i];
    if (kind == 0x16) {
        source->color[0] = njCnkEasyLightX;
        source->color[1] = njCnkEasyLightY;
        source->color[2] = njCnkEasyLightZ;
        source->color[3] = njCnkEasyLightIntensity;
        source->power = njCnkEasyLightAmbientIntensity;
        source->dir[0] = njCnkEasyLightColorR;
        source->dir[1] = njCnkEasyLightColorG;
        source->dir[2] = njCnkEasyLightColorB;
    } else
        if (kind == 0x1E) {
        source->color[0] = njCnkSimpleLightX;
        source->color[1] = njCnkSimpleLightY;
        source->color[2] = njCnkSimpleLightZ;
        source->color[3] = njCnkSimpleLightIntensity;
        source->power = njCnkSimpleLightAmbientIntensity;
        source->dir[0] = njCnkSimpleLightColorR;
        source->dir[1] = njCnkSimpleLightColorG;
        source->dir[2] = njCnkSimpleLightColorB;
    }
    return source;
}

void thScreenPacketUpdate(void) {
    thCurrentScreenPacket = ((s32 (*)())__th_get_pkt_screen_idx)();
}

/* Clamp the view's settings and send its three matrices. */
void thScreenPacketSend(View *v) {
    if (v->fov == 2.0f) {
        v->fov = 350.0f;
    }
    if ((v->fov == 1.0f && v->far == 60000.0f) || (v->fov == 5.0f && v->far == 45000.0f)) {
        v->far = 45000.0f;
        v->fov = 5.0f;
    } else if (v->zoom < 900.0f && v->zoom > 200.0f) {
        if (v->fov <= 100.0f) {
            v->fov = 20.0f;
        }
    } else if (v->fov > 400.0f) {
        v->fov = 400.0f;
    }
    thMakeViewMatrices(thViewScreenMatrix, thClipMatrix, thWindowMatrix, v->zoom, v->x, v->y,
                  njDisplayOffsetX + 2048.0f - 320.0f + v->cx, njDisplayOffsetY + 2048.0f - 240.0f + v->cy,
                  1.0f, 65500.0f, v->fov, v->far);
    vifUnpackBegin();
    njTransposeMatrix(thViewScreenMatrix);
    vifUnpackAddQwords(thViewScreenMatrix, 4);
    njTransposeMatrix(thClipMatrix);
    vifUnpackAddQwords(thClipMatrix, 4);
    njTransposeMatrix(thWindowMatrix);
    vifUnpackAddQwords(thWindowMatrix, 4);
    vifUnpackEnd(0x6C);
}

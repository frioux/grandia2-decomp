#include "common.h"

typedef struct {
    u8 pad0[0x34];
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
    f32 x, y, z;
    f32 u, v;
    u32 color;
} VertexTex;
typedef struct {
    f32 x, y, z;
    u32 color;
} Vertex;
typedef struct {
    s32 unk0, unk4, unk8;
    f32 cx, cy;
} Screen;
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
extern void scePrintf(char *, ...);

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

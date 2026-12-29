/* Ninja's 2D and 3D drawing: lines, polygons, textured quads and sprites. */
#include "common.h"
#include "nj_sprite.h"

/* the two corners njDrawQuadTexture takes, with their part of the texture */
typedef struct {
    f32 x1, y1, x2, y2;
    f32 u1, v1, u2, v2;
} NJS_QUAD_TEXTURE;

/* the form njDrawQuadTextureEx takes: a corner and two edges */
typedef struct {
    f32 x, y, z;
    f32 w, h;       /* the first edge */
    f32 dx, dy;     /* the second */
    f32 unk1C;
    f32 u, v;
    f32 uw, vh;
    f32 uo, vo;
} NJS_QUAD_TEXTURE_EX;

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 color;
} Vertex;

typedef struct {
    u16 u;
    u16 texture;
} Cell;

typedef struct {
    s32 unk0;
    s32 unk4;
    u32 *texture;
} TexRef;

typedef struct {
    TexRef *textures;
    u32 count;
} TexRefs;

typedef struct {
    u16 unk0;
    u16 height;
    u16 width;
    u16 unk6;
    s32 unk8;
    TexRefs *refs;
    Cell *cells;
    u8 unk14[0x44];
    u32 attr;
} Sheet;

typedef struct {
    NJS_SPRITE *sprite;
    f32 z;
    u32 attr;
} SpriteEntry;

typedef struct {
    NJS_SPRITE *sprite;
    f32 depth;
    s32 attr;
} Arg;

typedef struct {
    u8 unk0[0x44];
} Entry;

typedef struct {
    u8 unk0[0xC];
    void *unkC;
} O;

extern void njDrawPrimitive2D(s32 type, s32 points, s32 count, s32 attr, f32 priority);
extern char D_003FC368[];
extern void scePrintf(const char *format, ...);
extern char D_003FC378[];
extern void __th_PolygonEntry();
extern char D_003FC388[];
extern char D_003FC3A0[];
extern u32 njDrawFlags;
extern void thPolygon3DEntry(s32, s32);
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern u32 njQuadGbix;
extern u32 njQuadColor;
extern f32 thInvDepth2D(f32);
extern s32 thTexMemListFind(s32);
extern f32 thViewScreenMatrix[];
extern char D_003FC3B8[];
extern char D_003FC3D0[];
extern char D_003FC3E8[];
extern void thSprite3DEntry(s32, s32, Arg *, NJS_TEXLIST *);
extern void thPolygon3DTextureEntry(s32, s32, s32, s32);
extern s32 thTexListGetNum(s32);
extern s32 njCurrentTextureNum;
extern void thPolygon3DTextureHEntry();
extern s32 thTexListFind(s32);
extern Entry *njTexMemList;
extern void thPolygon3DPoint3ColEntry(O *, void *);

void njDrawLine2D(s32 points, s32 count, s32 attr, f32 priority) {
    njDrawPrimitive2D(5, points, count, attr, priority);
}

void njDrawLine3D(s32 points, s32 count, s32 attr) {
    njDrawPrimitive2D(7, points, count, attr, 0.0f);
}

void njDrawPoint2D(void) {
    scePrintf(D_003FC368);
}

void njDrawPoint3D(void) {
    scePrintf(D_003FC378);
}

void njDrawPolygon(s32 a, s32 b, s32 c) {
    __th_PolygonEntry(0, 1, a, b, c != 0 ? 2 : 0);
}

void njDrawPolygon2D(s32 a, s32 b, s32 c, f32 priority) {
    s32 type = 3;

    if (!(c & 0x20)) {
        type = 0xC;
        c |= 2;
        c &= 0x7FFFFFFF;
    }
    njDrawPrimitive2D(type, a, b, c, priority);
}

void njDrawPolygon3D(void) {
    scePrintf(D_003FC388);
}

void njDrawPolygon3DEx(void) {
    scePrintf(D_003FC3A0);
}

void njDrawPolygon3DExEnd(void) {
    njDrawFlags &= 0xFFFFFFEF;
}

void njDrawPolygon3DExSetData(s32 a, s32 b) {
    thPolygon3DEntry(b, a);
}

void njDrawPolygon3DExStart(s32 arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v0 = njDrawFlags;
    temp_v1 = temp_v0 | 0x10;
    njDrawFlags = temp_v1;
    if (arg0 != 0) {
        njDrawFlags = temp_v0 | 0x30;
        return;
    }
    njDrawFlags = temp_v1 & 0xFFFFFFDF;
}

void njDrawQuadTexture(NJS_QUAD_TEXTURE *r, f32 z) {
    s32 entry = 0;
    f32 ox = ((f32) njDisplayOffsetX) + 2048.0f;
    f32 oy;
    u32 color;
    Vertex v[2];
    if (((r->x1 + ox) < 0.0f) || ((r->x2 + ox) > 4095.9375f)) {
        return;
    }
    oy = ((f32) njDisplayOffsetY) + 2048.0f;
    if (((r->y1 + oy) < 0.0f) || ((r->y2 + oy) > 4095.9375f)) {
        return;
    }
    if ((r->x1 < 0.0f) && (r->x2 < 0.0f)) {
        return;
    }
    if ((r->y1 < 0.0f) && (r->y2 < 0.0f)) {
        return;
    }
    if ((r->x1 > 640.0f) && (r->x2 > 640.0f)) {
        return;
    }
    if ((r->y1 > 480.0f) && (r->y2 > 480.0f)) {
        return;
    }
    z = thInvDepth2D(z);
    color = njQuadColor;
    v[0].x = r->x1;
    v[0].y = r->y1;
    v[0].z = z;
    v[0].u = r->u1;
    v[0].v = r->v1;
    v[0].color = color;
    v[1].x = r->x2;
    v[1].y = r->y2;
    v[1].z = z;
    v[1].u = r->u2;
    v[1].v = r->v2;
    v[1].color = color;
    if (njQuadGbix != 0xFFFFFFFF) {
        entry = thTexMemListFind(njQuadGbix);
    }
    {
        s32 blend = njDrawFlags & 2;
        if (entry != 0) {
            __th_PolygonEntry(entry, 4, v, 2, blend);
        }
    }
}

f32 thProjectDepth(f32 x, f32 y, f32 z) {
    f32 *m = thViewScreenMatrix;

    return (m[2] * x + m[6] * y + m[10] * z + m[14]) / (m[3] * x + m[7] * y + m[11] * z + m[15]);
}

void thDrawQuadTextureProjected(NJS_QUAD_TEXTURE *r, f32 depth) {
    Vertex v[2];
    s32 texture = 0;
    f32 ox = njDisplayOffsetX + 2048.0f;
    f32 oy;
    f32 z;
    s32 temp_new;
    if (((r->x1 + ox) < 0.0f) || ((r->x2 + ox) > 4095.9375f)) {
        return;
    }
    oy = njDisplayOffsetY + 2048.0f;
    if (((r->y1 + oy) < 0.0f) || ((r->y2 + oy) > 4095.9375f)) {
        return;
    }
    if ((r->x1 < 0.0f) && (r->x2 < 0.0f)) {
        return;
    }
    if ((r->y1 < 0.0f) && (r->y2 < 0.0f)) {
        return;
    }
    if ((r->x1 > 640.0f) && (r->x2 > 640.0f)) {
        return;
    }
    if ((r->y1 > 480.0f) && (r->y2 > 480.0f)) {
        return;
    }
    v[0].x = r->x1;
    v[0].y = r->y1;
    z = thInvDepth2D(depth);
    v[0].z = z;
    v[0].u = r->u1;
    v[0].v = r->v1;
    v[0].color = njQuadColor;
    v[1].x = r->x2;
    v[1].y = r->y2;
    v[1].z = thProjectDepth(r->x1, r->y1, 1.0f / depth);
    v[1].u = r->u2;
    v[1].v = r->v2;
    v[1].color = njQuadColor;
    if (njQuadGbix != (-1)) {
        texture = thTexMemListFind(njQuadGbix);
    }
    temp_new = njDrawFlags & 2;
    if (texture != 0) {
        __th_PolygonEntry(texture, 4, v, 2, temp_new);
    }
}

/* Draw a textured quad in screen coordinates, unless none of it shows. */
void njDrawQuadTextureEx(NJS_QUAD_TEXTURE_EX *s) {
    Vertex q[4];
    f32 ox = (f32)njDisplayOffsetX + 2048.0f;
    f32 x = s->x;
    f32 y = s->y;
    f32 x1 = x + s->w;
    f32 y1 = y + s->h;
    f32 x2 = x1 + s->dx;
    f32 y2 = y1 + s->dy;
    f32 oy;
    f32 z;
    s32 entry = 0;

    if (x + ox < 0.0f || x2 + ox > 4095.9375f) {
        return;
    }
    oy = (f32)njDisplayOffsetY + 2048.0f;
    if (y + oy < 0.0f || y2 + oy > 4095.9375f) {
        return;
    }
    if (x < 0.0f && x2 < 0.0f) {
        return;
    }
    if (y < 0.0f && y2 < 0.0f) {
        return;
    }
    if (x > 640.0f && x2 > 640.0f) {
        return;
    }
    if (y > 480.0f && y2 > 480.0f) {
        return;
    }
    z = thInvDepth2D(s->z);
    q[0].x = s->x;
    q[0].y = s->y;
    q[0].z = z;
    q[0].u = s->u;
    q[0].v = s->v;
    q[0].color = njQuadColor;
    q[1].x = s->x + s->w;
    q[1].y = s->y + s->h;
    q[1].z = z;
    q[1].u = s->u + s->uw;
    q[1].v = s->v + s->vh;
    q[1].color = njQuadColor;
    q[2].x = s->x + s->dx;
    q[2].y = s->y + s->dy;
    q[2].z = z;
    q[2].u = s->u + s->uo;
    q[2].v = s->v + s->vo;
    q[2].color = njQuadColor;
    q[3].x = s->x + s->w + s->dx;
    q[3].y = s->y + s->h + s->dy;
    q[3].z = z;
    q[3].u = s->u + s->uw + s->uo;
    q[3].v = s->v + s->vh + s->vo;
    q[3].color = njQuadColor;
    if (njQuadGbix != -1) {
        entry = thTexMemListFind(njQuadGbix);
    }
    if (entry != 0) {
        __th_PolygonEntry(entry, 10, q, 4, njDrawFlags & 2);
    }
}

void njDrawScroll(Sheet *sheet) {
    u32 i;
    s32 j;
    s32 flags;

    flags = 0;
    if ((sheet->attr & 0x2100000) != 0) flags |= 2;
    for (i = 0; i < sheet->refs->count; i++) {
        for (j = 0; j < sheet->width * sheet->height; j++) {
            if (sheet->cells[j].texture == i) {
                __th_PolygonEntry(sheet->refs->textures[i].texture, 9, sheet, i, flags);
                break;
            }
        }
    }
}

void njDrawShapeMotion(void) {
    scePrintf(D_003FC3B8);
}

void njDrawShapeMotionLink(void) {
    scePrintf(D_003FC3D0);
}

void njDrawSprite2D(NJS_SPRITE *sprite, s32 i, u32 attr, f32 z) {
    SpriteEntry p;
    NJS_TEXANIM *anim = sprite->tanim + i;
    s32 n = anim->texid;
    s32 tex = sprite->tlist->textures[n].texaddr;

    if (tex == 0) {
        scePrintf(D_003FC3E8, n, sprite->tlist->nbTexture, sprite->tlist->textures[n].filename);
        for (;;) {
        }
    }
    p.sprite = sprite;
    p.attr = attr;
    p.z = z;
    __th_PolygonEntry(tex, 6, &p, i, (attr & 0x20) ? 2 : 0);
}

void njDrawSprite3D(NJS_SPRITE *sprite, s32 index, s32 attr) {
    Arg arg;
    f32 depth = sprite->p.z;
    NJS_TEXANIM *anim = &sprite->tanim[index];
    s32 tex = sprite->tlist->textures[anim->texid].texaddr;

    arg.depth = depth;
    arg.sprite = sprite;
    arg.attr = attr;
    thSprite3DEntry(tex, index, &arg, sprite->tlist);
}

void njDrawTexture(s32 a, s32 b, s32 id, s32 c) {
    s32 entry = thTexMemListFind(id);

    if (entry != 0) {
        __th_PolygonEntry(entry, 2, a, b, c != 0 ? 2 : 0);
    }
}

void njDrawTexture3D(s32 arg0, s32 arg1, s32 arg2) {
    thPolygon3DTextureEntry(thTexListGetNum(njCurrentTextureNum), arg1, arg0, arg2);
}

void njDrawTexture3DExEnd(void) {
    njDrawFlags &= 0xFFFFFFFB;
}

void njDrawTexture3DExSetData(s32 arg0, s32 arg1) {
    thPolygon3DTextureEntry(thTexListGetNum(njCurrentTextureNum), arg1, arg0, ((s32) njDrawFlags >> 3) & 1);
}

void njDrawTexture3DExStart(s32 arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v0 = njDrawFlags;
    temp_v1 = temp_v0 | 4;
    njDrawFlags = temp_v1;
    if (arg0 != 0) {
        njDrawFlags = temp_v0 | 0xC;
        return;
    }
    njDrawFlags = temp_v1 & 0xFFFFFFF7;
}

void njDrawTexture3DH(s32 arg0, s32 arg1, s32 arg2) {
    thPolygon3DTextureHEntry(thTexListGetNum(njCurrentTextureNum), arg1, arg0, arg2);
}

void njDrawTexture3DHExEnd(void) {
    njDrawFlags &= 0xFFFFFFBF;
}

void njDrawTexture3DHExSetData(s32 a, s32 b) {
    thPolygon3DTextureHEntry(thTexListGetNum(njCurrentTextureNum), b, a, ((u64)njDrawFlags >> 7) & 1);
}

void njDrawTexture3DHExStart(s32 arg0) {
    s32 temp_a1;
    s32 temp_v1;

    temp_v1 = njDrawFlags;
    temp_a1 = temp_v1 | 0x40;
    njDrawFlags = temp_a1;
    if (arg0 == 1) {
        njDrawFlags = temp_v1 | 0xC0;
        return;
    }
    njDrawFlags = temp_a1 & 0xFFFFFF7F;
}

void thDrawPolygonByGbix(s32 a, s32 b, s32 id, s32 c) {
    s32 entry = thTexListFind(id);

    if (entry != 0) {
        __th_PolygonEntry(entry, 0xB, a, b, c != 0 ? 2 : 0);
    }
}

void njDrawTextureNum(s32 a, s32 b, s32 index, s32 c) {
    __th_PolygonEntry(&njTexMemList[index], 2, a, b, c != 0 ? 2 : 0);
}

void njDrawTriangle2D(s32 a, s32 b, s32 c, f32 priority) {
    njDrawPrimitive2D(8, a, b, c, priority);
}

void njDrawTriangle3D(O *o) {
    thPolygon3DPoint3ColEntry(o, o->unkC);
}

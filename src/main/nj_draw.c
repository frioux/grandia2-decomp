/* Ninja's 2D and 3D drawing: lines, polygons, textured quads and sprites. */
#include "ninja.h"

/* njDrawFlags */
#define NJ_DRAW_BLEND 0x02
#define NJ_DRAW_TEXTURE3D_EX 0x04
#define NJ_DRAW_TEXTURE3D_EX_TRANS 0x08
#define NJ_DRAW_POLYGON3D_EX 0x10
#define NJ_DRAW_POLYGON3D_EX_TRANS 0x20
#define NJ_DRAW_TEXTURE3DH_EX 0x40
#define NJ_DRAW_TEXTURE3DH_EX_TRANS 0x80

/* the sorted polygon kinds of __th_PolygonEntry */
enum {
    TH_POLYGON = 1,
    TH_TEXTURE = 2,
    TH_POLYGON2D = 3,
    TH_QUAD_TEXTURE = 4,
    TH_LINE2D = 5,
    TH_SPRITE2D = 6,
    TH_LINE3D = 7,
    TH_TRIANGLE2D = 8,
    TH_SCROLL = 9,
    TH_QUAD_TEXTURE_EX = 10,
    TH_TEXTURE_GBIX = 11,
    TH_POLYGON2D_PLAIN = 12
};

/* a background of cells, njDrawScroll's */
typedef struct {
    u16 u;
    u16 texture;
} ScrollCell;

typedef struct {
    u16 unk0;
    u16 height;
    u16 width;
    u16 unk6;
    s32 unk8;
    NJS_TEXLIST *texlist;
    ScrollCell *cells;
    u8 unk14[0x44];
    u32 attr;
} ScrollSheet;

/* what the renderer is given of a sprite */
typedef struct {
    NJS_SPRITE *sprite;
    f32 depth;
    u32 attr;
} SpriteEntry;

extern void njDrawPrimitive2D(s32 type, void *points, s32 count, s32 attr, f32 priority);
extern void scePrintf(const char *format, ...);
extern void __th_PolygonEntry();
extern u32 njDrawFlags;
extern void thPolygon3DEntry(s32, s32);
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern u32 njQuadGbix;
extern u32 njQuadColor;
extern f32 thInvDepth2D(f32);
extern s32 thTexMemListFind(s32);
extern f32 thViewScreenMatrix[];
extern void thSprite3DEntry(s32, s32, SpriteEntry *, NJS_TEXLIST *);
extern void thPolygon3DTextureEntry(s32, s32, s32, s32);
extern s32 thTexListGetNum(s32);
extern s32 njCurrentTextureNum;
extern void thPolygon3DTextureHEntry();
extern s32 thTexListFind(s32);
extern NJS_TEXMEMLIST *njTexMemList;
extern void thPolygon3DPoint3ColEntry(NJS_POINT3COL *, s32);

void njDrawLine2D(NJS_POINT2COL *p, s32 n, f32 pri, u32 attr) {
    njDrawPrimitive2D(TH_LINE2D, p, n, attr, pri);
}

void njDrawLine3D(NJS_POINT3COL *p, s32 n, u32 attr) {
    njDrawPrimitive2D(TH_LINE3D, p, n, attr, 0.0f);
}

void njDrawPoint2D(void) {
    scePrintf(STR_003FC368);
}

void njDrawPoint3D(void) {
    scePrintf(STR_003FC378);
}

void njDrawPolygon(void *p, s32 n, s32 trans) {
    __th_PolygonEntry(0, TH_POLYGON, p, n, trans != 0 ? NJ_DRAW_BLEND : 0);
}

void njDrawPolygon2D(NJS_POINT2COL *p, s32 n, f32 pri, u32 attr) {
    s32 type = TH_POLYGON2D;

    if (!(attr & 0x20)) {
        type = TH_POLYGON2D_PLAIN;
        attr |= 2;
        attr &= 0x7FFFFFFF;
    }
    njDrawPrimitive2D(type, p, n, attr, pri);
}

void njDrawPolygon3D(void) {
    scePrintf(STR_003FC388);
}

void njDrawPolygon3DEx(void) {
    scePrintf(STR_003FC3A0);
}

void njDrawPolygon3DExEnd(void) {
    njDrawFlags &= ~NJ_DRAW_POLYGON3D_EX;
}

void njDrawPolygon3DExSetData(s32 a, s32 b) {
    thPolygon3DEntry(b, a);
}

void njDrawPolygon3DExStart(s32 trans) {
    njDrawFlags |= NJ_DRAW_POLYGON3D_EX;
    if (trans != 0) {
        njDrawFlags |= NJ_DRAW_POLYGON3D_EX_TRANS;
        return;
    }
    njDrawFlags &= ~NJ_DRAW_POLYGON3D_EX_TRANS;
}

void njDrawQuadTexture(NJS_QUAD_TEXTURE *r, f32 z) {
    s32 entry = 0;
    f32 ox = ((f32) njDisplayOffsetX) + 2048.0f;
    f32 oy;
    u32 color;
    NJS_TEXTURE_VTX v[2];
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
    v[0].col.color = color;
    v[1].x = r->x2;
    v[1].y = r->y2;
    v[1].z = z;
    v[1].u = r->u2;
    v[1].v = r->v2;
    v[1].col.color = color;
    if (njQuadGbix != 0xFFFFFFFF) {
        entry = thTexMemListFind(njQuadGbix);
    }
    {
        s32 blend = njDrawFlags & NJ_DRAW_BLEND;
        if (entry != 0) {
            __th_PolygonEntry(entry, TH_QUAD_TEXTURE, v, 2, blend);
        }
    }
}

f32 thProjectDepth(f32 x, f32 y, f32 z) {
    f32 *m = thViewScreenMatrix;

    return (m[2] * x + m[6] * y + m[10] * z + m[14]) / (m[3] * x + m[7] * y + m[11] * z + m[15]);
}

/* a quad whose second corner is at the depth of the first one in view space */
void thDrawQuadTextureProjected(NJS_QUAD_TEXTURE *r, f32 depth) {
    NJS_TEXTURE_VTX v[2];
    s32 texture = 0;
    f32 ox = njDisplayOffsetX + 2048.0f;
    f32 oy;
    f32 z;
    s32 blend;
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
    v[0].col.color = njQuadColor;
    v[1].x = r->x2;
    v[1].y = r->y2;
    v[1].z = thProjectDepth(r->x1, r->y1, 1.0f / depth);
    v[1].u = r->u2;
    v[1].v = r->v2;
    v[1].col.color = njQuadColor;
    if (njQuadGbix != (-1)) {
        texture = thTexMemListFind(njQuadGbix);
    }
    blend = njDrawFlags & NJ_DRAW_BLEND;
    if (texture != 0) {
        __th_PolygonEntry(texture, TH_QUAD_TEXTURE, v, 2, blend);
    }
}

/* Draw a textured quad in screen coordinates, unless none of it shows. */
void njDrawQuadTextureEx(NJS_QUAD_TEXTURE_EX *s) {
    NJS_TEXTURE_VTX q[4];
    f32 ox = (f32)njDisplayOffsetX + 2048.0f;
    f32 x = s->x;
    f32 y = s->y;
    f32 x1 = x + s->vx1;
    f32 y1 = y + s->vy1;
    f32 x2 = x1 + s->vx2;
    f32 y2 = y1 + s->vy2;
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
    q[0].u = s->tu;
    q[0].v = s->tv;
    q[0].col.color = njQuadColor;
    q[1].x = s->x + s->vx1;
    q[1].y = s->y + s->vy1;
    q[1].z = z;
    q[1].u = s->tu + s->tvx1;
    q[1].v = s->tv + s->tvy1;
    q[1].col.color = njQuadColor;
    q[2].x = s->x + s->vx2;
    q[2].y = s->y + s->vy2;
    q[2].z = z;
    q[2].u = s->tu + s->tvx2;
    q[2].v = s->tv + s->tvy2;
    q[2].col.color = njQuadColor;
    q[3].x = s->x + s->vx1 + s->vx2;
    q[3].y = s->y + s->vy1 + s->vy2;
    q[3].z = z;
    q[3].u = s->tu + s->tvx1 + s->tvx2;
    q[3].v = s->tv + s->tvy1 + s->tvy2;
    q[3].col.color = njQuadColor;
    if (njQuadGbix != -1) {
        entry = thTexMemListFind(njQuadGbix);
    }
    if (entry != 0) {
        __th_PolygonEntry(entry, TH_QUAD_TEXTURE_EX, q, 4, njDrawFlags & NJ_DRAW_BLEND);
    }
}

void njDrawScroll(ScrollSheet *sheet) {
    u32 i;
    s32 j;
    s32 flags;

    flags = 0;
    if ((sheet->attr & 0x2100000) != 0) flags |= NJ_DRAW_BLEND;
    for (i = 0; i < sheet->texlist->nbTexture; i++) {
        for (j = 0; j < sheet->width * sheet->height; j++) {
            if (sheet->cells[j].texture == i) {
                __th_PolygonEntry(sheet->texlist->textures[i].texaddr, TH_SCROLL, sheet, i, flags);
                break;
            }
        }
    }
}

void njDrawShapeMotion(void) {
    scePrintf(STR_003FC3B8);
}

void njDrawShapeMotionLink(void) {
    scePrintf(STR_003FC3D0);
}

void njDrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    SpriteEntry entry;
    NJS_TEXANIM *anim = sprite->tanim + n;
    s32 texid = anim->texid;
    s32 tex = sprite->tlist->textures[texid].texaddr;

    if (tex == 0) {
        scePrintf(STR_003FC3E8, texid, sprite->tlist->nbTexture, sprite->tlist->textures[texid].filename);
        for (;;) {
        }
    }
    entry.sprite = sprite;
    entry.attr = attr;
    entry.depth = pri;
    __th_PolygonEntry(tex, TH_SPRITE2D, &entry, n, (attr & 0x20) ? NJ_DRAW_BLEND : 0);
}

void njDrawSprite3D(NJS_SPRITE *sprite, s32 n, u32 attr) {
    SpriteEntry entry;
    f32 depth = sprite->p.z;
    NJS_TEXANIM *anim = &sprite->tanim[n];
    s32 tex = sprite->tlist->textures[anim->texid].texaddr;

    entry.depth = depth;
    entry.sprite = sprite;
    entry.attr = attr;
    thSprite3DEntry(tex, n, &entry, sprite->tlist);
}

void njDrawTexture(NJS_TEXTURE_VTX *p, s32 n, s32 number, s32 trans) {
    s32 entry = thTexMemListFind(number);

    if (entry != 0) {
        __th_PolygonEntry(entry, TH_TEXTURE, p, n, trans != 0 ? NJ_DRAW_BLEND : 0);
    }
}

void njDrawTexture3D(NJS_TEXTURE_VTX *p, s32 n, s32 trans) {
    thPolygon3DTextureEntry(thTexListGetNum(njCurrentTextureNum), n, p, trans);
}

void njDrawTexture3DExEnd(void) {
    njDrawFlags &= ~NJ_DRAW_TEXTURE3D_EX;
}

void njDrawTexture3DExSetData(NJS_TEXTURE_VTX *p, s32 n) {
    thPolygon3DTextureEntry(thTexListGetNum(njCurrentTextureNum), n, p, ((s32)njDrawFlags >> 3) & 1);
}

void njDrawTexture3DExStart(s32 trans) {
    njDrawFlags |= NJ_DRAW_TEXTURE3D_EX;
    if (trans != 0) {
        njDrawFlags |= NJ_DRAW_TEXTURE3D_EX_TRANS;
        return;
    }
    njDrawFlags &= ~NJ_DRAW_TEXTURE3D_EX_TRANS;
}

void njDrawTexture3DH(NJS_TEXTURE_VTX *p, s32 n, s32 trans) {
    thPolygon3DTextureHEntry(thTexListGetNum(njCurrentTextureNum), n, p, trans);
}

void njDrawTexture3DHExEnd(void) {
    njDrawFlags &= ~NJ_DRAW_TEXTURE3DH_EX;
}

void njDrawTexture3DHExSetData(NJS_TEXTURE_VTX *p, s32 n) {
    thPolygon3DTextureHEntry(thTexListGetNum(njCurrentTextureNum), n, p, ((u64)njDrawFlags >> 7) & 1);
}

void njDrawTexture3DHExStart(s32 trans) {
    njDrawFlags |= NJ_DRAW_TEXTURE3DH_EX;
    if (trans == 1) {
        njDrawFlags |= NJ_DRAW_TEXTURE3DH_EX_TRANS;
        return;
    }
    njDrawFlags &= ~NJ_DRAW_TEXTURE3DH_EX_TRANS;
}

void thDrawPolygonByGbix(void *p, s32 n, s32 globalIndex, s32 trans) {
    s32 entry = thTexListFind(globalIndex);

    if (entry != 0) {
        __th_PolygonEntry(entry, TH_TEXTURE_GBIX, p, n, trans != 0 ? NJ_DRAW_BLEND : 0);
    }
}

void njDrawTextureNum(NJS_TEXTURE_VTX *p, s32 n, s32 index, s32 trans) {
    __th_PolygonEntry(&njTexMemList[index], TH_TEXTURE, p, n, trans != 0 ? NJ_DRAW_BLEND : 0);
}

void njDrawTriangle2D(NJS_POINT2COL *p, s32 n, f32 pri, u32 attr) {
    njDrawPrimitive2D(TH_TRIANGLE2D, p, n, attr, pri);
}

void njDrawTriangle3D(NJS_POINT3COL *p) {
    thPolygon3DPoint3ColEntry(p, p->num);
}

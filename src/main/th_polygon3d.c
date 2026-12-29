/* The renderer: polygons in 3D. */
#include "common.h"

#define MAX_STRIP 70
#define RED(c) ((s32)(((c) & 0xFF0000) >> 16) * 0.0039215697f)
#define GREEN(c) ((s32)(((c) & 0xFF00) >> 8) * 0.0039215697f)
#define BLUE(c) ((s32)((c) & 0xFF) * 0.0039215697f)
#define ALPHA(c) ((s32)((c) >> 25) * (1.0f / 128.0f))

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct  {
    u8 r;
    u8 g;
    u8 b;
    u8 pad : 1;
    u8 a : 7;
} C;

typedef struct {
    Vec *pos;
    u32 *color;
    s16 *uv;
} S;

typedef struct {
    Vec pos;
    f32 u;
    u8 unk10[0xC];
    f32 v;
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} D;

typedef struct {
    Vec pos;
    u32 color;
} VertexC;

typedef struct {
    Vec pos;
    f32 u;
    f32 v;
    u32 color;
} VertexTC;

typedef struct {
    Vec pos;
    f32 u;
    f32 v;
    u32 color;
    u32 offset;
} VertexTCO;

typedef union {
    u64 d[2];
    u32 w[4];
    f32 f[4];
} Qword;

typedef struct {
    u8 unk0[0xC];
    s32 size;
    s32 texture;
    u8 unk14[0x2];
    u8 clamp;
    u8 flip;
    u32 flags;
    u32 blend;
    u8 unk20[0x4];
    s32 unk24;
    u8 unk28[0x8];
    Qword *packet;
} Node;

typedef struct {
    s32 word[16];
} Matrix;

typedef struct {
    u32 flags;
    Matrix matrix;
    s32 unk44;
    s32 unk48;
    s32 blend;
    s32 kind;
    u8 unk54[0x4];
    Vec pos;
    s32 strips;
    Node *node;
} Entry;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} V;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} P;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Q;

typedef struct {
    s32 key;
    s32 unk4;
    s32 unk8;
    s32 flags;
    s32 unk10;
    s32 age;
} E;

extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern u8 njTexClamp;
extern u8 njTexFlip;
extern u32 njControl3DFlags;
extern s32 njCnkBlendMode;
extern Matrix *njCurrentMatrix;
extern s32 njConstantMaterialPacked;
extern s32 thCurrentScreenPacket;
extern Vec *thPolygon3DSortPos;
extern s32 njCurrentTextureNum;
extern char D_003FDB30[];
extern Node *entry_strip_header(Node *);
extern Qword *__th_get_poly3dpool_buffer(s32);
extern Entry *__th_drawentry_trans(void);
extern Entry *__th_drawentry_opaque(void);
extern void njCalcPoint(void *, Vec *, Vec *);
extern void scePrintf(const char *, ...);
extern s32 thTexListGetNum(s32);
extern s32 njDrawFlags;
extern void thMtxCopy(u8 *, u8 *);
extern void thCalcPoint(u8 *, Q *, Q *);
extern E thModelCache[500];
extern s32 thModelCacheCount;
extern char D_003FDB70[];
extern char D_003FDB90[];

void thPolygon3DSetVertex(D *d, S *s, s32 i) {

    f32 alpha;
    d->pos.x = s->pos[i].x;
    d->pos.y = s->pos[i].y;
    d->pos.z = s->pos[i].z;
    d->u = s->uv[i * 2] * 0.0039215697f;
    d->v = s->uv[(i * 2) + 1] * 0.0039215697f;
    d->r = ((u8 *) (&s->color[i]))[2] * 0.0039215697f;
    alpha = 1.0f / 128.0f;
    d->g = ((u8 *) (&s->color[i]))[1] * 0.0039215697f;
    d->b = ((u8 *) (&s->color[i]))[0] * 0.0039215697f;
    do {
    } while (0); /* needed to match: it keeps the two sides apart */
    d->a = ((s32) (s->color[i] >> 25)) * alpha;
}

/* Queue a triangle strip, cut into strips of at most 70 vertices. */
void thPolygon3DAdd(s32 texture, void *vertices, s32 count, s32 trans, s32 prim, s32 type) {
    Entry *entry;
    Qword *p;
    D *d;
    s32 gsPrim;
    s32 i;
    s32 num = count;
    Node *node;
    s32 strips = 0;
    S *arrays;
    VertexC *vc;
    VertexTC *vt;
    VertexTCO *vo;
    s32 total;
    s32 left;
    s32 index;
    s32 end;
    s32 n;
    s32 j;
    u64 tag;
    u64 primTag;

    node = entry_strip_header(0);
    gsPrim = (prim & 7) | 8;
    node->texture = texture;
    node->blend = (njBlendSrcMode << 4) | njBlendDstMode;
    node->clamp = njTexClamp;
    node->flip = njTexFlip;
    node->flags |= 0x80;
    if (texture) {
        node->flags |= 2;
        gsPrim |= 0x10;
    }
    if (trans) {
        node->flags |= 4;
        gsPrim |= 0x40;
    }
    if (type == 3 && prim == 1) {
        num = num * 4 + 2;
    }
    node->unk24 = -1;
    vo = vertices;
    vc = vertices;
    vt = vertices;
    arrays = vertices;
    total = 0;
    index = 0;
    left = num;
    while (left > MAX_STRIP) {
        left -= MAX_STRIP;
        total += MAX_STRIP;
        strips++;
    }
    if (left >= 3) {
        total += strips * 3;
        total += left;
        strips++;
    }
    node->size = strips * 2 + total * 3;
    p = __th_get_poly3dpool_buffer(node->size);
    node->packet = p;
    for (i = 0; i < strips; i++) {
        n = total;
        if (total >= MAX_STRIP) {
            n = MAX_STRIP;
        }
        p->w[0] = 8;
        p->w[1] = 0x1A;
        p->f[2] = -1.0f;
        p->w[3] = 0;
        p++;
        tag = (n | 0x8000) | (3UL << 60);
        primTag = ((u64)gsPrim << 47) | (1UL << 46);
        p->d[1] = 0x412;
        p->d[0] = tag | primTag;
        p++;
        d = (D *)p;
        switch (type) {
        case 2:
            for (j = 0; j < n; j++) {
                d->pos.x = vc->pos.x;
                d->pos.y = vc->pos.y;
                d->pos.z = vc->pos.z;
                d->r = RED(vc->color);
                d->g = GREEN(vc->color);
                d->b = BLUE(vc->color);
                d->a = ALPHA(vc->color);
                vc++;
                d++;
            }
            break;
        case 1:
            for (j = 0; j < n; j++) {
                d->pos.x = vo->pos.x;
                d->pos.y = vo->pos.y;
                d->pos.z = vo->pos.z;
                d->u = vo->u;
                d->v = vo->v;
                d->r = RED(vo->color) + RED(vo->offset);
                d->g = GREEN(vo->color) + GREEN(vo->offset);
                d->b = BLUE(vo->color) + BLUE(vo->offset);
                d->a = ALPHA(vo->color) + ALPHA(vo->offset);
                if (d->r > 1.0f) {
                    d->r = 1.0f;
                }
                if (d->g > 1.0f) {
                    d->g = 1.0f;
                }
                if (d->b > 1.0f) {
                    d->b = 1.0f;
                }
                if (d->a > 1.0f) {
                    d->a = 1.0f;
                }
                d++;
                vo++;
            }
            break;
        case 0:
            for (j = 0; j < n; j++) {
                d->pos.x = vt->pos.x;
                d->pos.y = vt->pos.y;
                d->pos.z = vt->pos.z;
                d->u = vt->u;
                d->v = vt->v;
                d->r = RED(vt->color);
                d->g = GREEN(vt->color);
                d->b = BLUE(vt->color);
                d->a = ALPHA(vt->color);
                vt++;
                d++;
            }
            break;
        case 3:
            end = index + n;
            if (prim != 1) {
                for (; index < end; index++) {
                    d->pos.x = arrays->pos[index].x;
                    d->pos.y = arrays->pos[index].y;
                    d->pos.z = arrays->pos[index].z;
                    d->u = arrays->uv[index * 2] * 0.0039215697f;
                    d->v = arrays->uv[index * 2 + 1] * 0.0039215697f;
                    d->r = ((u8 *)&arrays->color[index])[2] * 0.0039215697f;
                    d->g = ((u8 *)&arrays->color[index])[1] * 0.0039215697f;
                    d->b = ((u8 *)&arrays->color[index])[0] * 0.0039215697f;
                    d->a = (((u8 *)&arrays->color[index])[3] >> 1) * (1.0f / 128.0f);
                    d++;
                }
            } else {
                if (index == 0) {
                    thPolygon3DSetVertex(d++, arrays, 0);
                    index = 2;
                    thPolygon3DSetVertex(d++, arrays, 1);
                    thPolygon3DSetVertex(d++, arrays, 1);
                    thPolygon3DSetVertex(d++, arrays, 2);
                }
                while (index < end) {
                    thPolygon3DSetVertex(d++, arrays, 0);
                    thPolygon3DSetVertex(d++, arrays, index);
                    thPolygon3DSetVertex(d++, arrays, index);
                    index++;
                    thPolygon3DSetVertex(d++, arrays, index);
                }
                if (index == total - 1) {
                    thPolygon3DSetVertex(d++, arrays, 0);
                    thPolygon3DSetVertex(d++, arrays, index);
                }
            }
            break;
        }
        total -= n;
        p = (Qword *)d;
        if (total < 4) {
            break;
        }
        switch (type) {
        case 2:
            vc -= 3;
            break;
        case 1:
            vo -= 3;
            break;
        case 0:
            vt -= 3;
            break;
        case 3:
            index -= 3;
            break;
        }
    }
    if (node->packet + node->size != p) {
        scePrintf(D_003FDB30, node->packet + node->size, p, node->size, ((u32)node->packet - (u32)p) >> 4, strips, num, type);
    }
    if (trans) {
        entry = __th_drawentry_trans();
    } else {
        entry = __th_drawentry_opaque();
    }
    entry->flags |= 8;
    if (njControl3DFlags & 0x10) {
        entry->flags |= 0x10;
    }
    if (njControl3DFlags & 0x20) {
        entry->flags |= 0x20;
    }
    if (njControl3DFlags & 0x8000) {
        entry->flags |= 0x40;
        entry->blend = njCnkBlendMode;
    }
    entry->strips = strips;
    entry->node = node;
    entry->matrix = *njCurrentMatrix;
    entry->unk44 = thCurrentScreenPacket;
    entry->kind = 0x1A;
    entry->unk48 = njConstantMaterialPacked;
    if (trans) {
        entry->pos.x = thPolygon3DSortPos->x;
        entry->pos.y = thPolygon3DSortPos->y;
        entry->pos.z = thPolygon3DSortPos->z;
        njCalcPoint(0, &entry->pos, &entry->pos);
    }
}

void thPolygon3DPoint3ColEntry(s32 *a, s32 b, s32 flags) {
    s32 r;
    s32 bit = 0;

    if (flags & 0x40) {
        bit = 1;
    }
    if (flags < 0) {
        r = thTexListGetNum(njCurrentTextureNum);
    } else {
        r = 0;
    }
    {
        s32 mode = (flags & 0x20) ? 4 : 2;

        thPolygon3DSortPos = *a;
        thPolygon3DAdd(r, a, b, bit, mode, 3);
    }
}

void thPolygon3DEntry(s32 a, V *src) {
    V t;

    t.x = src->x;
    t.y = src->y;
    t.z = src->z;
    thPolygon3DSortPos = &t;
    thPolygon3DAdd(0, src, a, (njDrawFlags >> 5) & 1, 4, 2);
}

void thPolygon3DTextureHEntry(s32 a, s32 b, V *src, s32 d) {
    V t;

    t.x = src->x;
    t.y = src->y;
    t.z = src->z;
    thPolygon3DSortPos = &t;
    thPolygon3DAdd(a, src, b, d, 4, 1);
}

void thPolygon3DTextureEntry(s32 a, s32 b, V *src, s32 d) {
    V t;

    t.x = src->x;
    t.y = src->y;
    t.z = src->z;
    thPolygon3DSortPos = &t;
    thPolygon3DAdd(a, src, b, d, 4, 0);
}

s32 thTransformVertexNormal(P *p, u8 *m) {
    s32 out = 0;
    u8 inv[0x30];
    Q z;
    Q q;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    thMtxCopy(inv, m);
    q.x = p->x;
    q.y = p->y;
    q.z = p->z;
    z.x = 0;
    z.y = 0;
    z.z = 0;
    z.w = 1.0f;
    thCalcPoint(m, &q, &q);
    p[0].x = q.x;
    p[0].y = q.y;
    p[0].z = q.z;
    if (q.z < 1.0f) {
        out = 1;
    }
    if (65535.0f < q.z) {
        out = 1;
    }
    q.x = p[1].x;
    q.y = p[1].y;
    q.z = p[1].z;
    thCalcPoint(inv, &q, &q);
    p[1].x = q.x;
    p[1].y = q.y;
    p[1].z = q.z;
    return out;
}

E *thModelCacheGet(s32 key) {
    E *e = thModelCache;
    E *empty = 0;
    s32 used = 0;
    s32 i = 0;
    for (; i < 500; i++, e++) {
        if (e->flags & 1) {
            if ((e->key == key) && (!(e->flags & 0x20))) {
                e->flags = (e->flags | 2) & (~4);
                e->age = 0;
                return e;
            }
            used++;
        } else
            if (empty == 0) {
            empty = e;
        }
        if ((used >= thModelCacheCount) && (empty != 0)) {
            break;
        }
    }
    if (thModelCacheCount >= 500) {
        scePrintf(D_003FDB70, thModelCacheCount);
        return 0;
    }
    if (empty != 0) {
        empty->flags = 7;
        empty->age = 0;
        empty->unk10 = 0;
        empty->unk4 = 0;
        thModelCacheCount++;
        empty->key = key;
        empty->unk8 = 0;
        return empty;
    }
    scePrintf(D_003FDB90, thModelCacheCount);
    return 0;
}

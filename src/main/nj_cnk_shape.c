/* Ninja chunk shape motion and strips. */
#include "common.h"

#define WRAP 5.12f
#define OUTSIDE(u, v) ((u) >= WRAP || (v) >= WRAP || (u) <= -WRAP || (v) <= -WRAP)
#define AT(T) ((f32 *)(index * sizeof(T) + cnkMorphVertices))

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u32 time;
    Vec *v;
} Key;

/* A corner of a strip. */
typedef struct {
    Vec pos;
    f32 u;
    Vec normal;
    f32 v;
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} Corner;

typedef struct {
    Vec pos;
    Vec normal;
} CornerN;

/* An entry of the vertex buffer. */
typedef struct {
    Vec pos;
    Vec normal;
    u8 unk18[0x8];
    f32 a;
    f32 r;
    f32 g;
    f32 b;
    u8 unk30[0x8];
    s32 state;
    s32 flags;
} Vertex;

typedef struct {
    Corner corner[2];
} CornerPair;

typedef struct {
    s32 count;
    s32 flags;
    u32 magic;
    s32 unkC;
} Strip;

typedef struct {
    u32 diffuse;
    u32 ambient;
    u32 specular;
    s32 strips;
    u32 texture;
    s16 type;
    u8 clamp;
    u8 flip;
    u32 flags;
    u32 blend;
    s32 kind;
    s32 block;
    s32 unk28;
} Node;

typedef struct {
    s32 unk0;
    s32 count;
    Node *nodes;
    u32 flags;
} ModelCache;

typedef struct {
    Strip *data;
    s32 unk4[3];
} HeapNode;

extern f32 njCnkMotionFrame;
extern s32 njCnkShapeMotion;
extern s32 __th_getkeypt_main(s32, s32, f32, Key **, Key **);
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern Vertex *njVertexBuffer;
extern u32 njCnkDiffuseColor;
extern u32 njCnkAmbientColor;
extern u32 njCnkSpecularColor;
extern u32 thPacketTexId;
extern u8 njTexClamp;
extern u8 njTexFlip;
extern ModelCache *thCurrentModelCache;
extern HeapNode sysHeapNodes[];
extern u32 cnkMorphVertices;
extern s32 cnkMorphParts;
extern char D_003FD670[];
extern char D_003FD688[];
extern char D_003FD6B0[];
extern s32 vtxpool_list(s32);
extern s32 thTransformVertexNormal(Vertex *, s32);
extern void scePrintf(const char *, ...);

s32 njCnkShapeInterpolate(s32 type, Vec *out, s32 i) {
    f32 t = njCnkMotionFrame;
    Key *a, *b;

    if (type == 0x10 || type == 0x20) {
        if (__th_getkeypt_main(njCnkShapeMotion, type, t, &a, &b) != 0) {
            Vec *va = a->v;
            Vec *vb = b->v;
            f32 k = (t - (f32)a->time) / ((f32)b->time - (f32)a->time);
            f32 j = 1.0f - k;

            out->x = j * va[i].x + k * vb[i].x;
            out->y = j * va[i].y + k * vb[i].y;
            out->z = j * va[i].z + k * vb[i].z;
            return 1;
        }
    }
    return 0;
}

s32 njCnkShapeGetVertex(Vec *pos, Vec *normal, s32 index) {
    s32 result = 0;
    volatile u8 unused; /* the frame on the disc has room for one more */

    if (njCnkShapeMotion == 0) {
        return 0;
    }
    if (pos != 0) {
        result = njCnkShapeInterpolate(0x10, pos, index);
    }
    if (normal != 0) {
        result |= njCnkShapeInterpolate(0x20, normal, index) * 2;
    }
    return result;
}

/* Bring the texture coordinates of the corner before `v` near those of `v`. */
s32 njCnkWrapTexCoord(Corner *v) {
    f32 dx = (v - 1)->u - v->u;
    f32 dy = (v - 1)->v - v->v;

    if (dx >= 3.0f || dx <= -3.0f || dy >= 3.0f || dy <= -3.0f) {
        if (dx >= 3.0f) {
            while (dx >= 3.0f) {
                (v - 1)->u -= 5.12f;
                dx = (v - 1)->u - v->u;
            }
        } else if (dx <= -3.0f) {
            while (dx <= -3.0f) {
                (v - 1)->u += 5.12f;
                dx = (v - 1)->u - v->u;
            }
        }
        if (dy >= 3.0f) {
            while (dy >= 3.0f) {
                (v - 1)->v -= 5.12f;
                dy = (v - 1)->v - v->v;
            }
        } else if (dy <= -3.0f) {
            while (dy <= -3.0f) {
                (v - 1)->v += 5.12f;
                dy = (v - 1)->v - v->v;
            }
        }
        return 1;
    }
    return 0;
}

/* Copy the strips of a polygon list to a heap block, each corner with all it needs. */
void thStripGenerate(Node *node, u32 header, f32 scale, s16 *list, s32 clip) {
    Vec pos;
    Vec normal;
    Vertex t;
    Vertex *buffer = njVertexBuffer;
    u32 user;
    s32 count;
    s32 size;
    Strip *start;
    Strip *out;
    s32 wrapped;
    s32 split;
    s32 stride;
    s16 *p;
    Vertex *src;
    Corner *d;
    Corner *first;
    Corner *q;
    s32 s;
    s32 i;
    s32 n;
    s32 r;
    s32 index;
    f32 u, v;

    node->diffuse = njCnkDiffuseColor;
    node->ambient = njCnkAmbientColor;
    node->specular = njCnkSpecularColor;
    node->texture = thPacketTexId;
    node->blend = (njBlendSrcMode << 4) | njBlendDstMode;
    user = header >> 14;
    count = header & 0x2FFF;
    node->clamp = njTexClamp;
    node->flip = njTexFlip;
    p = list;
    src = &buffer[p[1]];
    node->kind = src->flags;
    node->unk28 = 4;
    if (node->kind == 6 || node->kind == 0x26) {
        stride = 0x20;
    } else {
        stride = 0x30;
    }
    size = count * 16;
    if (scale != 1.0f) {
        if (!(thCurrentModelCache->flags & 0x100) && node->kind == 0xC) {
            for (s = 0; s < count; s++) {
                s32 cut;

                n = *p++;
                if (n < 0) {
                    n = -n;
                }
                cut = 0;
                size += n * stride;
                for (i = 0; i < n; i++) {
                    f32 u, v;

                    p++;
                    u = *p++ * scale;
                    v = *p++ * scale;
                    if (OUTSIDE(u, v)) {
                        if (cut == 0) {
                            if (i >= 2 && n >= 5) {
                                size += stride * 2;
                            }
                            cut = 1;
                        }
                    }
                }
                p += user;
            }
        } else {
            for (s = 0; s < count; s++) {
                n = *p++;
                if (n < 0) {
                    n = -n;
                }
                size += n * stride;
                p += n * 3 + user;
            }
        }
    } else {
        for (s = 0; s < count; s++) {
            n = *p++;
            if (n < 0) {
                n = -n;
            }
            size += n * stride;
            p += n + user;
        }
    }
    p = list;
    node->block = vtxpool_list(size);
    out = sysHeapNodes[node->block].data;
    start = out;
    node->strips = count;
    for (s = 0; s < count; s++) {
        n = *p++;
        if (n < 0) {
            n = -n;
            out->flags = 2;
        } else {
            out->flags = 0;
        }
        if (s == count - 1) {
            out->flags |= 1;
        }
        out->count = n;
        out->magic = 0x56545848;
        d = (Corner *)(out + 1);
        if (node->kind == 0xC) {
            wrapped = 0;
            first = d;
            for (i = 0; i < n; i++) {
                src = &buffer[*p++];
                d->pos.x = src->pos.x;
                d->pos.y = src->pos.y;
                d->pos.z = src->pos.z;
                d->normal.x = src->normal.x;
                d->normal.y = src->normal.y;
                d->normal.z = src->normal.z;
                d->r = src->r;
                d->g = src->g;
                d->b = src->b;
                d->a = src->a;
                if (thCurrentModelCache->flags & 0x100) {
                    if (scale != 1.0f) {
                        d->u = *p++ * scale;
                        d->v = *p++ * scale;
                    }
                } else if (scale != 1.0f) {
                    split = 0;
                    d->u = *p++ * scale;
                    d->v = *p++ * scale;
                    if (OUTSIDE(d->u, d->v)) {
                        if (wrapped == 0) {
                            if (i >= 2 && n >= 5) {
                                out->count += 2;
                                split = 1;
                                d[2] = d[0];
                                *(CornerPair *)d = *(CornerPair *)(d - 2);
                                first = d;
                                while (d[2].u >= WRAP) {
                                    d[2].u -= WRAP;
                                    d[0].u -= WRAP;
                                    d[1].u -= WRAP;
                                }
                                while (d[2].v >= WRAP) {
                                    d[2].v -= WRAP;
                                    d[0].v -= WRAP;
                                    d[1].v -= WRAP;
                                }
                                while (d[2].u <= -WRAP) {
                                    d[0].u -= -WRAP;
                                    d[1].u -= -WRAP;
                                    d[2].u -= -WRAP;
                                }
                                while (d[2].v <= -WRAP) {
                                    d[0].v -= -WRAP;
                                    d[1].v -= -WRAP;
                                    d[2].v -= -WRAP;
                                }
                                d += 2;
                            } else {
                                while (d->u >= WRAP) {
                                    d->u -= WRAP;
                                }
                                while (d->v >= WRAP) {
                                    d->v -= WRAP;
                                }
                                while (d->u <= -WRAP) {
                                    d->u -= -WRAP;
                                }
                                while (d->v <= -WRAP) {
                                    d->v -= -WRAP;
                                }
                            }
                            wrapped = 1;
                        } else {
                            while (d->u >= WRAP) {
                                d->u -= WRAP;
                            }
                            while (d->v >= WRAP) {
                                d->v -= WRAP;
                            }
                            while (d->u <= -WRAP) {
                                d->u -= -WRAP;
                            }
                            while (d->v <= -WRAP) {
                                d->v -= -WRAP;
                            }
                        }
                        if (d > first) {
                            for (q = d, r = 1; q > first && r; q--) {
                                r = njCnkWrapTexCoord(q);
                            }
                            if (split) {
                                for (q = d - 1, r = 1; q > first && r; q--) {
                                    r = njCnkWrapTexCoord(q);
                                }
                            }
                        }
                    } else if (wrapped) {
                        if (d > first) {
                            q = d;
                            do {
                                r = njCnkWrapTexCoord(q);
                                q--;
                            } while (q > first && r);
                        }
                    } else {
                        if (d > first) {
                            q = d;
                            do {
                                r = njCnkWrapTexCoord(q);
                                q--;
                            } while (q > first && r);
                        }
                    }
                }
                d++;
            }
        } else if (node->kind == 0xA) {
            scePrintf(D_003FD670);
            if (clip) {
                for (i = 0; i < n; i++) {
                    index = *p++;
                    src = &buffer[index];
                    if (njCnkShapeGetVertex(&pos, 0, index)) {
                        d->pos.x = pos.x;
                        d->pos.y = pos.y;
                        d->pos.z = pos.z;
                    } else {
                        d->pos.x = src->pos.x;
                        d->pos.y = src->pos.y;
                        d->pos.z = src->pos.z;
                    }
                    d++;
                }
            } else {
                for (i = 0; i < n; i++) {
                    src = &buffer[*p++];
                    d->pos.x = src->pos.x;
                    d->pos.y = src->pos.y;
                    d->pos.z = src->pos.z;
                    d++;
                }
            }
        } else if (node->kind == 6 || node->kind == 0x26) {
            f32 *w = (f32 *)d;

            for (i = 0; i < n; i++) {
                s32 index = *p++;

                src = &buffer[index];
                if (scale != 1.0f) {
                    u = *p++ * scale;
                    v = *p++ * scale;
                }
                if (clip && cnkMorphVertices) {
                    if (cnkMorphParts != 0) {
                        *w++ = AT(CornerN)[0];
                        *w++ = AT(CornerN)[1];
                        *w++ = AT(CornerN)[2];
                    } else {
                        *w++ = AT(Vec)[0];
                        *w++ = AT(Vec)[1];
                        *w++ = AT(Vec)[2];
                    }
                    *w++ = u;
                    *w++ = src->normal.x;
                    *w++ = src->normal.y;
                    *w++ = src->normal.z;
                    *w++ = v;
                } else if (src->state == 1) {
                    thCurrentModelCache->flags |= 0x60;
                    if (node->kind == 0x26) {
                        if (w != (f32 *)d) {
                            f32 *last = w - 8;

                            *w++ = last[0];
                            *w++ = last[1];
                            *w++ = last[2];
                            *w++ = u;
                            *w++ = last[4];
                            *w++ = last[5];
                            *w++ = last[6];
                            *w++ = v;
                        } else {
                            *w++ = 0.0f;
                            *w++ = 0.0f;
                            *w++ = 0.0f;
                            *w++ = u;
                            *w++ = 0.0f;
                            *w++ = 0.0f;
                            *w++ = 0.0f;
                            *w++ = v;
                        }
                    } else {
                        *w++ = src->pos.x;
                        *w++ = src->pos.y;
                        *w++ = src->pos.z;
                        *w++ = u;
                        *w++ = src->normal.x;
                        *w++ = src->normal.y;
                        *w++ = src->normal.z;
                        *w++ = v;
                    }
                } else if (node->kind == 6) {
                    t = *src;
                    thTransformVertexNormal(&t, 0);
                    *w++ = t.pos.x;
                    *w++ = t.pos.y;
                    *w++ = t.pos.z;
                    *w++ = u;
                    *w++ = t.normal.x;
                    *w++ = t.normal.y;
                    *w++ = t.normal.z;
                    *w++ = v;
                } else {
                    *w++ = src->pos.x;
                    *w++ = src->pos.y;
                    *w++ = src->pos.z;
                    *w++ = u;
                    *w++ = src->normal.x;
                    *w++ = src->normal.y;
                    *w++ = src->normal.z;
                    *w++ = v;
                }
            }
            d = (Corner *)w;
        } else {
            scePrintf(D_003FD688, node->kind);
        }
        p += user;
        out = (Strip *)d;
    }
    {
        s32 used = (s32)out - (s32)start;

        if (size != used) {
            scePrintf(D_003FD6B0, size, used, size - used, count, user, scale != 1.0f, node->kind, clip != 0);
        }
    }
}

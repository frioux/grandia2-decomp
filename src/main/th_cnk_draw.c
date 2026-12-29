/* The renderer: walking a chunk model's vertex and polygon lists. */
#include "common.h"
#include "th_render.h"

typedef struct {
    NJS_VECTOR pos;
    NJS_VECTOR normal;
} VecNormal;

extern ThModelCache *thCurrentModelCache;
extern u32 thPacketTexId;
extern s32 thPlistCacheDepth;
extern s16 *thCachedPlists[];
extern s32 thModifierVolumeSet;
extern ThVertex *njVertexBuffer;
extern s32 thVlistVertexTotal;
extern s32 thVlistVertexCount;
extern s32 thVlistClippedCount;
extern u32 cnkMorphVertices;
extern s32 cnkMorphParts;
extern NJS_MOTION *njCnkMotion;
extern s32 thCnkDrawType;

extern s32 thCnkSetTextureAttr(u16, s32);
extern u32 thTexListGetNum(u32);
extern void njSetBlendFromAttr(u16);
extern void njCnkSetDiffuse(u32);
extern void njCnkSetAmbient(u32);
extern void njCnkSetSpecular(u32);
extern void thModifierVolumeGenerate(s16 *);
extern ThStripNode *entry_strip_header(ThStripNode *);
extern void thStripGenerate(ThStripNode *, s32, f32, s16 *, s32);
extern s32 njCnkShapeGetVertex(NJS_VECTOR *, NJS_VECTOR *, s32);
extern s32 thTransformVertexNormal(ThVertex *, s32);
extern void scePrintf(const char *, ...);

/* Carry out a polygon list: state changes and runs of polygons. */
void thCnkPlistDraw(s16 *list, s32 shape) {
    s32 op;
    s32 code;
    s32 length;
    s32 type;
    s32 texture;
    ThStripNode *node;
    f32 scale;

    while ((op = *list++) != NJD_ENDOFF) {
        code = op & 0xFF;
        if (code < NJD_TINYOFF) {
            if (code == NJD_CP) {
                op = (op >> 8) & 0xFF;
                thPlistCacheDepth++;
                thCachedPlists[op] = list;
                thCurrentModelCache->flags |= 0x20;
                break;
            } else if (code == NJD_DP) {
                op = (op >> 8) & 0xFF;
                thCnkPlistDraw(thCachedPlists[op], shape);
                if (--thPlistCacheDepth < 0) {
                    for (;;) {
                    }
                }
            }
        } else if (code < NJD_MATOFF) {
            if (code == NJD_CT_TID) {
                s32 n = *list++;

                thCnkSetTextureAttr(op, n);
                thPacketTexId = thTexListGetNum(n & 0xFFFF1FFF);
            }
        } else if (code < 32) {
            length = *list++;
            if (code == NJD_CM_DAS) {
                njSetBlendFromAttr(op);
                njCnkSetDiffuse(*(u32 *)list);
                njCnkSetAmbient(*(u32 *)(list + 2));
                njCnkSetSpecular(*(u32 *)(list + 4));
            } else if (code == NJD_CM_D) {
                njSetBlendFromAttr(op);
                njCnkSetDiffuse(*(u32 *)list);
            } else if (code == NJD_CM_A) {
                njSetBlendFromAttr(op);
                njCnkSetAmbient(*(u32 *)list);
            } else if (code == NJD_CM_DA) {
                njSetBlendFromAttr(op);
                njCnkSetDiffuse(*(u32 *)list);
                njCnkSetAmbient(*(u32 *)(list + 2));
            } else if (code == NJD_CM_S) {
                njSetBlendFromAttr(op);
                njCnkSetSpecular(*(u32 *)list);
            } else if (code == NJD_CM_DS) {
                njSetBlendFromAttr(op);
                njCnkSetDiffuse(*(u32 *)list);
                njCnkSetSpecular(*(u32 *)(list + 2));
            } else {
                scePrintf(STR_003FD708, code);
            }
            list += length;
        } else if (code < NJD_STRIPOFF) {
            length = *list++;
            if (code == NJD_CO) {
                thCurrentModelCache->flags |= 0x10;
                if (thModifierVolumeSet == 0) {
                    thModifierVolumeSet = 1;
                    thModifierVolumeGenerate(list);
                }
            } else {
                scePrintf(STR_003FD730, code);
            }
            list += length;
        } else {
            length = *(u16 *)list++;
            type = op;
            texture = *list++;
            if (op & 0x8000) {
                type = op & 0x7FFF;
                thCurrentModelCache->flags |= 0x320;
            }
            node = entry_strip_header(thCurrentModelCache->nodes);
            thCurrentModelCache->nodeCount++;
            if (thCurrentModelCache->nodes == 0) {
                thCurrentModelCache->nodes = node;
            }
            node->attr = type;
            if (code == NJD_CS) {
                scale = 1.0f;
            } else if ((u32)(code - NJD_CS_UVN) < 2) {
                node->flags |= 2;
                scale = 1.0f / 1023.0f;
                if (code == NJD_CS_UVN) {
                    scale = 0.0039215698f;
                }
            } else {
                scePrintf(STR_003FD758, code);
            }
            thStripGenerate(node, texture, scale, list, shape);
            list += length - 1;
        }
    }
}

/* whether a vertex list has weighted vertices */
s32 thCnkVlistHasVertexNF(s16 *p) {
    s32 type = *p++;
    u16 size;

    if (type != NJD_ENDOFF) {
        do {
            size = *(u16 *)p;
            p += 3;
            if ((type & 0xFF) == NJD_CV_VN_NF) {
                return 1;
            }
            p += size * 2 - 2;
            type = *p++;
        } while (type != NJD_ENDOFF);
    }
    return 0;
}

/* Read a model's vertex list into the vertex buffer; true when vertices were transformed. */
s32 thCnkVlistDraw(s16 *list, s32 shape, s32 transform) {
    NJS_VECTOR pos;
    NJS_VECTOR normal;
    ThVertex t;
    s32 transformed;
    ThVertex *buffer = njVertexBuffer;
    s16 *start = list;
    s32 type;
    s32 head;
    s32 size;
    s32 offset;
    s32 count;
    s32 clipped;
    s32 i;
    f32 *data;
    ThVertex *v;

    if (transform == 0) {
        transformed = thCnkVlistHasVertexNF(list);
    } else {
        transformed = 1;
    }
    clipped = 0;
    while ((head = *list++) != NJD_ENDOFF) {
        size = *(u16 *)list++;
        offset = *list++;
        count = *list++;
        data = (f32 *)list;
        if (!(head & 0x8000)) {
            thVlistClippedCount = 0;
            thVlistVertexCount = 0;
        }
        head &= ~0x8000;
        thVlistVertexTotal += count;
        v = buffer + offset;
        type = head & 0xFF;
        switch (type) {
        case NJD_CV:
            for (i = 0; i < count; i++) {
                v->pos.x = *data++;
                v->pos.y = *data++;
                v->pos.z = *data++;
                v->state = 0;
                v->flags = 0xA;
                v++;
            }
            break;
        case NJD_CV_VN:
            if (thCnkDrawType != 0x12) {
                if (transform == 0) {
                    thCurrentModelCache->flags |= 0x400;
                }
                if (shape != 0 && cnkMorphVertices != 0) {
                    for (i = 0; i < count; i++) {
                        s32 index;
                        s32 kind;

                        v->pos.x = *data++;
                        v->pos.y = *data++;
                        v->pos.z = *data++;
                        v->normal.x = *data++;
                        v->normal.y = *data++;
                        v->normal.z = *data++;
                        v->state = 2;
                        v->flags = 0x26;
                        index = offset + i;
                        kind = njCnkShapeGetVertex(&pos, &normal, index);
                        if (kind == 3) {
                            VecNormal *d = (VecNormal *)(index * sizeof(VecNormal) + cnkMorphVertices);

                            cnkMorphParts = 2;
                            d->pos.x = pos.x;
                            d->pos.y = pos.y;
                            d->pos.z = pos.z;
                            d->normal.x = normal.x;
                            d->normal.y = normal.y;
                            d->normal.z = normal.z;
                        } else if (kind == 1) {
                            NJS_VECTOR *d = (NJS_VECTOR *)(index * sizeof(NJS_VECTOR) + cnkMorphVertices);

                            cnkMorphParts = 0;
                            d->x = pos.x;
                            d->y = pos.y;
                            d->z = pos.z;
                        } else if (kind == 2) {
                            NJS_VECTOR *d = (NJS_VECTOR *)(index * sizeof(NJS_VECTOR) + cnkMorphVertices);

                            cnkMorphParts = 1;
                            d->x = normal.x;
                            d->y = normal.y;
                            d->z = normal.z;
                        }
                        v++;
                    }
                } else if (transformed == 0) {
                    for (i = 0; i < count; i++) {
                        v->pos.x = *data++;
                        v->pos.y = *data++;
                        v->pos.z = *data++;
                        v->normal.x = *data++;
                        v->normal.y = *data++;
                        v->normal.z = *data++;
                        v->state = 0;
                        v->flags = 0x26;
                        v++;
                    }
                } else {
                    for (i = 0; i < count; i++) {
                        v->pos.x = *data++;
                        v->pos.y = *data++;
                        v->pos.z = *data++;
                        v->normal.x = *data++;
                        v->normal.y = *data++;
                        v->normal.z = *data++;
                        v->state = 1;
                        v->flags = 6;
                        transformed = 1;
                        clipped += thTransformVertexNormal(v, 0);
                        v++;
                    }
                }
            } else {
                for (i = 0; i < count; i++) {
                    v->pos.x = *data++;
                    v->pos.y = *data++;
                    v->pos.z = *data++;
                    v->normal.x = *data++;
                    v->normal.y = *data++;
                    v->normal.z = *data++;
                    v->state = 0;
                    v->flags = 0x26;
                    v++;
                }
            }
            break;
        case NJD_CV_VN_NF:
            for (i = 0; i < count; i++) {
                u32 word = ((u32 *)data)[6];
                f32 weight = ((word >> 16) & 0xFF) * 0.0039215697f;

                v = buffer + offset + (word & 0xFFFF);
                v->state = 1;
                v->flags = 6;
                if (((head >> 8) & 3) == 0) {
                    v->pos.x = *data++;
                    v->pos.y = *data++;
                    v->pos.z = *data++;
                    v->normal.x = *data++;
                    v->normal.y = *data++;
                    v->normal.z = *data++;
                    transformed = 1;
                    clipped += thTransformVertexNormal(v, 0);
                    v->pos.x *= weight;
                    v->pos.y *= weight;
                    v->pos.z *= weight;
                } else {
                    t.pos.x = *data++;
                    t.pos.y = *data++;
                    t.pos.z = *data++;
                    t.normal.x = *data++;
                    t.normal.y = *data++;
                    t.normal.z = *data++;
                    transformed = 1;
                    clipped += thTransformVertexNormal(&t, 0);
                    v->pos.x += t.pos.x * weight;
                    v->pos.y += t.pos.y * weight;
                    v->pos.z += t.pos.z * weight;
                }
                data++;
            }
            break;
        case NJD_CV_VN_D8:
            for (i = 0; i < count; i++) {
                u32 color;

                v->pos.x = *data++;
                v->pos.y = *data++;
                v->pos.z = *data++;
                v->normal.x = *data++;
                v->normal.y = *data++;
                v->normal.z = *data++;
                color = *(u32 *)data++;
                v->a = (s32)(color >> 25) * (1.0f / 128.0f);
                v->r = (s32)((color >> 16) & 0xFF) * 0.0039215697f;
                v->g = (s32)((color & 0xFF00) >> 8) * 0.0039215697f;
                v->b = (s32)(color & 0xFF) * 0.0039215697f;
                v->state = 0;
                v->flags = 0xC;
                v++;
            }
            break;
        default:
            scePrintf(STR_003FD778, list - 4, start, type, njCnkMotion, shape, thCnkDrawType);
            break;
        }
        thVlistClippedCount += clipped;
        if ((head & 0xFF00) == 0x200 || type != NJD_CV_VN_NF) {
            thVlistVertexCount += count;
        }
        list += size * 2 - 2;
    }
    return transformed;
}

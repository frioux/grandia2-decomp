/*
 * Model parts and chunks: hiding parts, finding strips and materials, bounds,
 * and two debug drawing helpers.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "field_model.h"
#include "slots.h"

#define fabsf __builtin_fabsf

#define NODE_LINK (FIELD_NODE_BOUNDS | 1) /* in FieldNode.flags */

/* the chunk types of vertex lists the strips are read with, for ChunkStripGetEntry */
#define CHUNK_VERTEX_6 0x29 /* six words a vertex */
#define CHUNK_VERTEX_7 0x2A

/* what a polygon list has set by the time it comes to a strip */
typedef struct {
    s32 diffuse;
    s32 specular; /* the exponent in its high byte */
    s32 ambient;
    u16 texture;
    u16 texFlags;
    s16 mipAdjust;
    s16 blend;
} StripMaterial;

typedef struct {
    f32 x, y, z;
} LinePoint;

extern FieldNode *gModelWalkStack[];
extern StripMaterial D_249498;
extern LinePoint gDbgAxesVerts[6];
extern u8 gDbgAxesLines[]; /* an NJS_POINT3COL over the points above */
extern LinePoint gDbgCrossVerts[6];
extern u8 gDbgCrossLines[];

#define VEC_SUFFIX Clip
#include "field_vec_funcs.h"

/* the node at `index` of the tree, counted depth first; a link counts as the node it leads to */
FieldNode *ChrModelGetPartByIndex(ChrModel *model, s32 index) {
    FieldNode *node = model->root;
    s32 depth = 0;
    s32 i;

    if (node == NULL) {
        return NULL;
    }
    for (i = 0; i < index;) {
        if ((s16) node->flags == NODE_LINK) {
            node = (FieldNode *) node->model;
        }
        if (node->child != NULL) {
            gModelWalkStack[depth++] = node;
            node = node->child;
            i++;
        } else {
            if (node->next != NULL) {
                node = node->next;
                i++;
            } else {
                while (node->next == NULL && depth > 0) {
                    node = gModelWalkStack[--depth];
                }
                if (node->next == NULL) {
                    return NULL;
                }
                node = node->next;
                i++;
            }
        }
    }
    if ((s16) node->flags == NODE_LINK) {
        return (FieldNode *) node->model;
    }
    return node;
}

/* sets or clears the hidden bit of all the model's nodes */
void ChrModelSetPartsHidden(ChrModel *model, s32 hidden) {
    FieldNode *node = model->root;
    s32 depth;

    if (node == NULL) {
        return;
    }
    hidden &= 1;
    depth = 0;
    for (;;) {
        if ((s16) node->flags == NODE_LINK) {
            node = (FieldNode *) node->model;
        }
        if (hidden) {
            node->hidden |= 1;
        } else {
            node->hidden &= ~1;
        }
        if (node->child != NULL) {
            gModelWalkStack[depth++] = node;
            node = node->child;
        } else {
            while (node->next == NULL && depth > 0) {
                node = gModelWalkStack[--depth];
            }
            if (node->next == NULL) {
                return;
            }
            node = node->next;
        }
    }
}

/* the material of a polygon list's strip number `want` */
StripMaterial *ChunkGetStripMaterial(s16 *plist, s32 want) {
    s16 *p = plist;
    s32 type;
    s32 head;
    s32 parts;
    s32 n = 0;

    for (head = *p++; head != NJD_ENDOFF; head = *p++) {
        type = head & 0xFF;
        if (type < NJD_TINYOFF) {
            if (type == NJD_CB_BA) {
                D_249498.blend = (head >> 8) & 0x3F;
            } else if (type == NJD_CB_DA) {
                D_249498.mipAdjust = (head >> 8) & 0xF;
            } else if (type == NJD_CB_EXP) {
                D_249498.specular = (D_249498.specular & 0xFFFFFF) | ((head & 0x1F00) << 16);
            }
        } else if (type < NJD_MATOFF) {
            if (type == NJD_CT_TID) {
                D_249498.texFlags = (head & 0xF0) | (*(u16 *) p >> 13);
                D_249498.texture = *(u16 *) p++ & 0x1FFF;
            } else {
                p++;
            }
        } else if (type < NJD_STRIPOFF) {
            parts = type - NJD_MATOFF;
            p++;
            if (parts & 1) {
                D_249498.diffuse = *((s32 *) p)++;
            }
            if (parts & 2) {
                D_249498.ambient = *(s32 *) p;
                p += 2;
            }
            if (parts & 4) {
                D_249498.specular = *(s32 *) p;
                p += 2;
            }
        } else {
            if (n == want) {
                return &D_249498;
            }
            n++;
            p = p + *p + 1;
        }
    }
    return NULL;
}

/* strip number `want` of a node's model: its first half word */
s16 *ChunkFindStrip(FieldNode *node, s32 want) {
    s16 *p;
    s32 n;
    s32 type;

    if (node->model != NULL) {
        p = node->model->plist;
    } else {
        return NULL;
    }
    n = 0;
    while ((type = *p) != NJD_ENDOFF) {
        type &= 0xFF;
        if (type < NJD_TINYOFF) {
            p += 1;
        } else if (type < NJD_MATOFF) {
            p += 2;
        } else if (type < NJD_STRIPOFF) {
            p += 1;
            p = p + *p + 1;
        } else {
            if (n == want) {
                return p;
            }
            n++;
            p += 1;
            p = p + *p + 1;
        }
    }
    return NULL;
}

u8 ChunkGetType(u8 *chunk) {
    return chunk[0];
}

u32 ChunkGetFlags(u16 *chunk) {
    return chunk[0] >> 8;
}

/* where vertex `index` of a vertex chunk is */
s32 *ChunkStripGetEntry(u16 *chunk, s16 index) {
    s32 stride = 0;
    s32 *vertices;

    if (*chunk == CHUNK_VERTEX_6) {
        stride = 6;
    }
    if (*chunk == CHUNK_VERTEX_7) {
        stride = 7;
    }
    vertices = (s32 *) (chunk + 4);
    return vertices + stride * index;
}

/* makes a sphere hold another one as well */
void SphereEncloseClip(f32 *centre, f32 *radius, f32 *other, f32 size) {
    f32 diff[4];
    f32 distance;
    f32 r;
    f32 sum;

    r = *radius;
    if (size == 0.0f) {
        return;
    }
    VecSub(diff, centre, other);
    distance = sqrtf(VecDot(diff, diff));
    sum = distance + r;
    if (sum < size || distance + size < r) {
        if (sum < size) {
            VecCopy(centre, other);
            *radius = size;
        }
        return;
    }
    sum = (sum + size) * 0.5f;
    *radius = sum;
    if (fabsf(distance) > 0.001f) {
        VecScale3(diff, (sum - size) / distance);
        VecAdd(centre, other, diff);
    }
}

/* the sphere around a node, those after it and all below them */
void ModelCalcBounds(FieldNode *node, f32 *centre, f32 *radius) {
    FieldVec4 childCentre;
    FieldVec4 point;
    f32 childRadius;
    f32 r;
    s32 skip;
    f32 one = 1.0f;

    *radius = 0.0f;
    r = childRadius = *radius;
    njPushMatrixEx();
    centre[0] = r;
    centre[1] = r;
    centre[2] = r;
    *radius = r;
    do {
        njUnitMatrix(0);
        skip = node->state;
        if (!(skip & FIELD_NODE_NO_TRANSLATE)) {
            MtxTranslateVec(node->pos);
        }
        if (!(skip & FIELD_NODE_NO_ROTATE)) {
            MtxRotateVec(node->angle);
        }
        if (!(skip & FIELD_NODE_NO_SCALE)) {
            MtxScaleV(node->scale);
        }
        if (node->child != NULL) {
            ModelCalcBounds(node->child, &childCentre.x, &childRadius);
            childCentre.w = one;
            MtxTransformFull(&childCentre, &childCentre);
            SphereEncloseClip(centre, radius, &childCentre.x, childRadius);
        }
        if (node->model != NULL) {
            point.x = node->model->centre[0];
            point.y = node->model->centre[1];
            point.z = node->model->centre[2];
            point.w = one;
            r = node->model->radius;
            MtxTransformFull(&point, &point);
        } else {
            point.x = 0.0f;
            point.y = 0.0f;
            point.z = 0.0f;
            point.w = one;
            r = point.x;
        }
        SphereEncloseClip(centre, radius, &point.x, r);
        node = node->next;
    } while (node != NULL);
    njPopMatrixEx();
}

void DbgDrawAxes(f32 size) {
    gDbgAxesVerts[0].x = size * -1.0;
    gDbgAxesVerts[1].x = size;
    gDbgAxesVerts[2].y = size * -1.0;
    gDbgAxesVerts[3].y = size;
    gDbgAxesVerts[4].z = size * -1.0;
    gDbgAxesVerts[5].z = size;
    njDrawLine3D(gDbgAxesLines, 3, 0);
}

void DbgDrawCross(LinePoint *pos, f32 size) {
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;

    size *= 0.5f;
    gDbgCrossVerts[0].x = x - size;
    gDbgCrossVerts[0].y = y;
    gDbgCrossVerts[0].z = z;
    gDbgCrossVerts[1].x = x + size;
    gDbgCrossVerts[1].y = y;
    gDbgCrossVerts[1].z = z;
    gDbgCrossVerts[2].x = x;
    gDbgCrossVerts[2].y = y - size;
    gDbgCrossVerts[2].z = z;
    gDbgCrossVerts[3].x = x;
    gDbgCrossVerts[3].y = y + size;
    gDbgCrossVerts[3].z = z;
    gDbgCrossVerts[4].x = x;
    gDbgCrossVerts[4].y = y;
    gDbgCrossVerts[4].z = z - size;
    gDbgCrossVerts[5].x = x;
    gDbgCrossVerts[5].y = y;
    gDbgCrossVerts[5].z = z + size;
    njDrawLine3D(gDbgCrossLines, 3, 0);
}

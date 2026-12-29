/*
 * Model parts and chunks: hiding parts, finding strips and materials, bounds,
 * and two debug drawing helpers.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"

typedef struct ClipNode {
    s16 type;
    u8 pad2[6];
    struct ClipNode *link;
    u8 padC[0x24];
    struct ClipNode *child;
    struct ClipNode *next;
    u8 pad38[2];
    s16 flags;
} ClipNode;

typedef struct  {
    u8 pad0[0x2C];
    ClipNode *root;
} ClipModel;

typedef struct {
    s32 unk0;
    s32 color;
    s32 unk8;
    u16 unkC;
    u16 unkE;
    s16 unk10;
    s16 unk12;
} S249498;

typedef struct {
    s32 unk0;
    s16 *code;
} S21CAE8Script;

typedef struct {
    u8 pad0[8];
    S21CAE8Script *script;
} S21CAE8;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s32 unk0;
    s32 unk4;
    Vec center;
    f32 radius;
} ModelBound;

typedef struct ModelNode2 {
    s32 unk0;
    s32 state;
    ModelBound *bound;
    Vec position;
    Vec angle;
    Vec scale;
    struct ModelNode2 *child;
    struct ModelNode2 *next;
} ModelNode2;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S21CF70;

extern ClipNode *gModelWalkStack[];
extern S249498 D_249498;
extern void MtxTranslateVec(Vec *);
extern void MtxRotateVec(Vec *);
extern void MtxScaleV(Vec *);
extern S21CF70 gDbgAxesVerts[6];
extern u8 gDbgAxesLines[];
extern S21CF70 gDbgCrossVerts[6];
extern u8 gDbgCrossLines[];

s32 ClipTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

void VecAddDirClip(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirClip(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirClip(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirClip(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

void VecRotateQuarterDirClip(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeDirClip(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecAddPointClip(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointClip(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

void VecSwapXWClip(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleClip(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidClip(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddClip(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubClip(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulClip(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Clip(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyClip(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

void VecRotateQuarterClip(f32 *v) {
    f32 z = -v[2];

    v[2] = v[0];
    v[0] = z;
}

void VecNormalizeClip(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossClip(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotClip(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisClip(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

/* the node at `index` of the tree, counted depth first; one that only links to another counts as that */
ClipNode *ChrModelGetPartByIndex(ClipModel *model, s32 index) {
    ClipNode *node = model->root;
    s32 depth = 0;
    s32 i;

    if (node == NULL)
        return NULL;
    for (i = 0; i < index;) {
        if (node->type == 0x1001)
            node = node->link;
        if (node->child != NULL) {
            gModelWalkStack[depth++] = node;
            node = node->child;
            i++;
        } else {
            if (node->next != NULL) {
                node = node->next;
                i++;
            } else {
                while (node->next == NULL && depth > 0)
                    node = gModelWalkStack[--depth];
                if (node->next == NULL)
                    return NULL;
                node = node->next;
                i++;
            }
        }
    }
    if (node->type == 0x1001)
        return node->link;
    return node;
}

void ChrModelSetPartsHidden(ClipModel *obj, s32 on) {
    ClipNode *node = obj->root;
    s32 depth;
    if (node == 0) {
        return;
    }
    on &= 1;
    depth = 0;
    while (1) {
        if (node->type == 0x1001) {
            node = node->link;
        }
        if (on) {
            node->flags |= 1;
        } else {
            node->flags &= ~1;
        }
        if (node->child != 0) {
            gModelWalkStack[depth++] = node;
            node = node->child;
            continue;
        }
        while ((node->next == 0) && (depth > 0)) {
            node = gModelWalkStack[--depth];
        }
        node = node->next;
        if (node == 0) {
            node = node->link;
            break;
        }
    }
}

S249498 *ChunkGetStripMaterial(u8 *data, s32 want) {
    s16 *p = (s16 *)data;
    s32 op;
    s32 code;
    s32 bits;
    s32 n = 0;

    for (code = *p++; code != 0xFF; code = *p++) {
        op = code & 0xFF;
        if (op < 8) {
            if (op == 1) {
                D_249498.unk12 = (code >> 8) & 0x3F;
            } else if (op == 2) {
                D_249498.unk10 = (code >> 8) & 0xF;
            } else if (op == 3) {
                D_249498.color = (D_249498.color & 0xFFFFFF) | ((code & 0x1F00) << 16);
            }
        } else if (op < 0x10) {
            if (op == 8) {
                D_249498.unkE = (code & 0xF0) | (*(u16 *)p >> 13);
                D_249498.unkC = *(u16 *)p++ & 0x1FFF;
            } else {
                p++;
            }
        } else if (op < 0x40) {
            bits = op - 0x10;
            p++;
            if (bits & 1) {
                D_249498.unk0 = *((s32 *)p)++;
            }
            if (bits & 2) {
                D_249498.unk8 = *(s32 *)p;
                p += 2;
            }
            if (bits & 4) {
                D_249498.color = *(s32 *)p;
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
    return 0;
}

s16 *ChunkFindStrip(S21CAE8 *arg0, s32 arg1) {
    s16 *p;
    s32 count;
    s32 op;

    if (arg0->script != 0) {
        p = arg0->script->code;
    } else {
        return 0;
    }
    count = 0;
    while ((op = *p) != 0xFF) {
        op &= 0xFF;
        if (op < 8) {
            p += 1;
        } else if (op < 0x10) {
            p += 2;
        } else if (op < 0x40) {
            p += 1;
            p = p + *p + 1;
        } else {
            if (count == arg1) {
                return p;
            }
            count++;
            p += 1;
            p = p + *p + 1;
        }
    }
    return 0;
}

u8 ChunkGetType(u8 *p) {
    return *(u8 *)(p + 0x0);
}

u32 ChunkGetFlags(u16 *arg0) {
    return (u16) *arg0 >> 8;
}

s32 *ChunkStripGetEntry(u16 *arg0, s16 arg1) {
    s32 stride = 0;

    if (*arg0 == 0x29) {
        stride = 6;
    }
    if (*arg0 == 0x2A) {
        stride = 7;
    }
    {
        s32 *p = (s32 *)(arg0 + 4);
        return p + stride * arg1;
    }
}

void SphereEncloseClip(f32 *center, f32 *radius, f32 *other, f32 size) {
    f32 diff[4];
    f32 len;
    f32 r;
    float new_var; /* matching quirk */
    f32 sum;
    r = *radius;
    if (size == 0.0f) {
        return;
    }
    VecSubClip(diff, center, other);
    len = sqrtf(VecDotClip(diff, diff));
    sum = len + r;
    if ((sum < size) || ((len + size) < r)) {
        if (sum < size) {
            VecCopyClip(center, other);
            *radius = size;
        }
        return;
    }
    sum = (sum + size) * 0.5f;
    *radius = sum;
    if (__builtin_fabsf(len) > 0.001f) {
        new_var = (sum - size) / len;
  do { } while (0); /* matching quirk */
        VecScale3Clip(diff, new_var);
        VecAddClip(center, other, diff);
    }
}

void ModelCalcBounds(ModelNode2 *node, Vec4 *center, f32 *radius) {
    Vec4 childCenter;
    Vec4 p;
    f32 childRadius;
    f32 r;
    s32 state;
    f32 one = 1.0f;

    *radius = 0.0f;
    r = childRadius = *radius;
    njPushMatrixEx();
    center->x = r;
    center->y = r;
    center->z = r;
    *radius = r;
    do {
        njUnitMatrix(0);
        state = node->state;
        if (!(state & 1)) {
            MtxTranslateVec(&node->position);
        }
        if (!(state & 2)) {
            MtxRotateVec(&node->angle);
        }
        if (!(state & 4)) {
            MtxScaleV(&node->scale);
        }
        if (node->child != NULL) {
            ModelCalcBounds(node->child, &childCenter, &childRadius);
            childCenter.w = one;
            MtxTransformFull(&childCenter, &childCenter);
            SphereEncloseClip(center, radius, &childCenter, childRadius);
        }
        if (node->bound != NULL) {
            p.x = node->bound->center.x;
            p.y = node->bound->center.y;
            p.z = node->bound->center.z;
            p.w = one;
            r = node->bound->radius;
            MtxTransformFull(&p, &p);
        } else {
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = 0.0f;
            p.w = one;
            r = p.x;
        }
        SphereEncloseClip(center, radius, &p, r);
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

void DbgDrawCross(S21CF70 *pos, f32 size) {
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

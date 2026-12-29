#include "common.h"
#include "field_camera.h"

typedef struct {
    s16 type;
    s16 size;
    s16 offset;
    s16 count;
    f32 data[1];
} VertexChunk;

typedef struct {
    VertexChunk *vertices;
    s16 *strips;
    f32 centre[3];
    f32 radius;
} RoofModel;

typedef struct RoofNode {
    s16 flags;
    s16 pad2;
    s32 state;
    union {
        RoofModel *model;
        struct RoofNode *link;
    } u;
    u8 padC[0x24];
    struct RoofNode *child;
    struct RoofNode *next;
    u16 command;
    u16 unk3A;
} RoofNode;

typedef struct {
    f32 x, y, z;
} RoofVertex;

typedef struct {
    s16 v[3];
    s16 pad6;
    f32 plane[3];
} RoofTriangle;

extern s32 D_0023B198;
extern s32 D_0023B19C;
extern f32 D_0023B1AC;
extern RoofVertex *D_00249778;
extern RoofTriangle *D_0024977C;
extern FieldCamera *CamGet(void);

/* gathers the vertices and triangles of the model parts that rain falls on, near the camera */
void func_00223D48(RoofNode *node) {
    FieldCamera *camera;
    RoofModel *model;
    RoofVertex *vertex;
    RoofTriangle *tri;
    RoofTriangle *last;
    f32 *data;
    s16 *p;
    f32 dx, dz, distance;
    s32 first;
    s32 type, count, code, strips, len;
    u32 word;
    s32 texture, extra;
    s32 done;
    s32 i, j, k;
    u32 mode;
    s16 size;
    camera = CamGet();
    if (node->flags == 0x1001) {
        if (node->u.link != NULL) {
            func_00223D48(node->u.link);
        }
        return;
    }
    if (node->child != NULL) {
        func_00223D48(node->child);
    }
    if (node->next != NULL) {
        func_00223D48(node->next);
    }
    if (!(node->unk3A & 1)) {
        return;
    }
    model = node->u.model;
    first = D_0023B198;
    if (model == NULL) {
        return;
    }
    data = (f32 *) model->vertices;
    p = model->strips;
    if (data == NULL || p == NULL) {
        return;
    }
    type = ((VertexChunk *) data)->type;
    count = ((VertexChunk *) data)->count;
    if (type != 0x29 && type != 0x2A) {
        return;
    }
    dx = fabsf(model->centre[0] - camera->lookAt[0]);
    dz = fabsf(model->centre[2] - camera->lookAt[2]);
    if (dx > dz) {
        distance = dx + dz * 0.5f;
    } else {
        distance = dz + dx * 0.5f;
    }
    if (distance > D_0023B1AC * 0.5f + model->radius) {
        return;
    }
    data += 2;
    for (i = 0; i < count; i++) {
        vertex = (RoofVertex *) (D_0023B198 * sizeof(RoofVertex) + (s32) D_00249778);
        vertex->x = *data++;
        vertex->y = *data++;
        vertex->z = *data;
        D_0023B198++;
        if (D_0023B198 >= 0x400) {
            break;
        }
        if (type == 0x29) {
            data += 4;
        } else {
            data += 5;
        }
    }
    done = 0;
    do {
        code = *(u16 *) p;
        size = ((u16 *) p)[1];
        word = ((u16 *) p)[2];
        mode = word >> 14;
        strips = word & 0x3FFF;
        code &= 0xFF;
        switch (code) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            p++;
            break;
        case 8:
            p += 2;
            break;
        case 0x40:
        case 0x41:
        case 0x42:
            tri = &D_0024977C[D_0023B19C];
            texture = code == 0x40 ? 0 : 2;
            p += 3;
            switch (mode) {
            case 0:
                extra = 0;
                break;
            case 0x4000:
                extra = 1;
                break;
            }
            for (j = 0; j < strips; j++) {
                len = *p++;
                len = len > -1 ? len : -len;
                if (D_0023B19C + len - 2 >= 0x400) {
                    done = 1;
                    break;
                }
                last = tri;
                tri->v[0] = *p++ + first;
                p += texture;
                tri->v[1] = *p++ + first;
                p += texture;
                tri->v[2] = *p++ + first;
                p += texture;
                p += extra;
                tri++;
                D_0023B19C++;
                for (k = 3; k < len; k++) {
                    tri->v[0] = last->v[1];
                    tri->v[1] = last->v[2];
                    tri->v[2] = *p++ + first;
                    p += texture;
                    p += extra;
                    D_0023B19C++;
                    last = tri++;
                }
            }
            break;
        case 0xFF:
            done = 1;
            break;
        default:
            p += size + 2;
            break;
        }
    } while (!done);
}

/* Parked: score 890. The model pointer and the turn values take each other's registers. */
#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec0011B338;

typedef struct {
    s32 x, y, z;
} Turn0011B338;

typedef struct {
    u8 pad0[8];
    Vec0011B338 pos;        /* +0x8 */
    Turn0011B338 turn;      /* +0x14 */
    Vec0011B338 scale;      /* +0x20 */
} Model0011B338;

typedef struct Object0011B338 Object0011B338;
struct Object0011B338 {
    s32 type;               /* +0x0 */
    s32 hidden;             /* +0x4 */
    u32 flags;              /* +0x8 */
    f32 alpha;              /* +0xC */
    u8 pad10[0x10];
    Model0011B338 *model;   /* +0x20 */
    void *texture;          /* +0x24 */
    s32 motion;             /* +0x28 */
    s32 blended;            /* +0x2C */
    u8 pad30[8];
    f32 frame;              /* +0x38 */
    u8 pad3C[0x44];
    Vec0011B338 pos;        /* +0x80 */
    u8 pad8C[0xC];
    Vec0011B338 offset;     /* +0x98 */
    Turn0011B338 turn;      /* +0xA4 */
    u8 padB0[4];
    Vec0011B338 scale;      /* +0xB4 */
    u8 padC0[0x38];
    void (*before)(Object0011B338 *);   /* +0xF8 */
    void (*after)(Object0011B338 *);    /* +0xFC */
    void (*update)(Object0011B338 *);   /* +0x100 */
    void (*last)(Object0011B338 *);     /* +0x104 */
};

extern s32 D_00164ED0;
extern f32 D_00164E98[];
extern void func_0012EBF8(Object0011B338 *);
extern void func_0011B920(s32);
extern s32 func_00122150(Vec0011B338 *, Object0011B338 *);
extern void func_001187E0(Model0011B338 *);
extern void func_00118970(Model0011B338 *);
extern void func_0012EED0(Object0011B338 *);
extern void DrawViewSet(s32);

/* Draws one object of the battle scene. */
void func_0011B338(Object0011B338 *object) {
    f32 colour[4];
    Model0011B338 *model;

    if (object->before != NULL) {
        object->before(object);
    }
    if (object->update != NULL) {
        object->update(object);
    }
    if ((object->flags & 1) && object->alpha > 0.0f) {
        func_0012EBF8(object);
        if (object->hidden != 0) {
            return;
        }
        if (object->alpha < 1.0f) {
            ((void (*)(s32)) *(s32 *)0x100594)(0x920);
            ((void (*)(u32, s32)) *(s32 *)0x10097C)(0xFFFFFFFF, 0x800);
            colour[1] = colour[2] = colour[3] = 0.0f;
            colour[0] = object->alpha - 1.0f;
            ((void (*)(f32 *)) *(s32 *)0x100980)(colour);
        }
        func_0011B920(object->type);
        ((void (*)(void *)) *(s32 *)0x100A14)(object->texture);
//{
        model = object->model;
//|
        model = (Model0011B338 *)object->model;
//}
        model->pos.x = object->pos.x + object->offset.x;
        model->turn.x = object->turn.x;
        model->pos.y = object->pos.y + object->offset.y;
        model->turn.y = object->turn.y;
        model->pos.z = object->pos.z + object->offset.z;
        model->turn.z = object->turn.z;
//{
        model->scale.x = object->scale.x;
        model->scale.y = object->scale.y;
        model->scale.z = object->scale.z;
//|
        model->scale = object->scale;
//}
        if (D_00164ED0 >= 0) {
            ((void (*)(s32, f32)) *(s32 *)0x100970)(object->motion, object->frame);
            if (!func_00122150(&object->pos, object)) {
                func_001187E0(object->model);
                if (D_00164E98[object->type] > 0.0f || (object->flags & 0x10)) {
                    DrawViewSet(0);
                }
            } else {
                func_00118970(object->model);
            }
            D_00164ED0 = -1;
        } else {
            if (!func_00122150(&object->pos, object)) {
                if (object->blended == 0) {
                    ((void (*)(Model0011B338 *, s32, f32)) *(s32 *)0x100470)(object->model, object->motion, object->frame);
                } else {
                    ((void (*)(Model0011B338 *, s32, s32, f32)) *(s32 *)0x10047C)(object->model, object->motion, object->blended, object->frame);
                }
                if (D_00164E98[object->type] > 0.0f || (object->flags & 0x10)) {
                    DrawViewSet(0);
                }
            } else {
                if (object->blended == 0) {
                    ((void (*)(Model0011B338 *, s32, f32)) *(s32 *)0x100488)(object->model, object->motion, object->frame);
                } else {
                    ((void (*)(Model0011B338 *, s32, s32, f32)) *(s32 *)0x100494)(object->model, object->motion, object->blended, object->frame);
                }
            }
        }
        if (object->flags & 2) {
            func_0012EED0(object);
        }
        colour[0] = colour[1] = colour[2] = colour[3] = 1.0f;
        ((void (*)(f32 *)) *(s32 *)0x100980)(colour);
        ((void (*)(s32)) *(s32 *)0x100594)(0x100);
        func_0011B920(object->type);
    }
    if (object->after != NULL) {
        object->after(object);
    }
    if (object->last != NULL) {
        object->last(object);
    }
}

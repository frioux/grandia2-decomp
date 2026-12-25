#include "ninja.h"

extern s32 func_00268310(void *, s32, u32);

s32 func_00268540(void *a, s32 b) {
    return func_00268310(a, b, 0);
}

#include "ninja.h"

extern s32 D_002E71A4;
extern s32 D_00BB8B00;
extern s32 func_0025B268(void); /* s32: the register choice needs it */
extern void func_0025D780(NJS_VECTOR *);
extern void func_0025BDF8(s32 *, u32);
extern void func_0025C4F8(NJS_VECTOR *);
extern void func_0025AC30(void);

/* draw a model tree (the walk behind njDrawObject) */
void func_00268560(NJS_OBJECT *object) {
    u32 flags;
    s32 draw;
    s32 clip;

    if (object == 0) {
        D_002E71A4++;
        D_00BB8B00++;
        return;
    }
    do {
        flags = object->evalflags;
        draw = 1;
        if ((flags & 7) == 7) {
            if (!(flags & 8)) {
                func_00268310(object->model, 0, flags);
            }
            if (!(flags & 0x10)) {
                func_00268560(object->child);
            }
        } else {
            func_0025B268();
            if (!(flags & 1)) {
                func_0025D780(&object->pos);
            }
            if (!(flags & 2)) {
                clip = flags & 0x20;
                func_0025BDF8(object->ang, clip);
            }
            if (!(flags & 4)) {
                if (object->scl.x == 0.0f || object->scl.y == 0.0f || object->scl.z == 0.0f) {
                    draw = 0;
                } else {
                    func_0025C4F8(&object->scl);
                }
            }
            if (!(flags & 8) && draw) {
                clip = func_00268310(object->model, 0, flags);
            }
            if (!(flags & 0x10) && !((flags & 0x100) && clip)) {
                func_00268560(object->child);
            }
            func_0025AC30();
        }
        object = object->sibling;
    } while (object != 0);
}

extern char D_003FDCC8[];
extern void func_002A6A80(const char *, ...);
extern s32 func_0025B178(f32 *);
extern s32 func_00268D38(f32 *, NJS_OBJECT *, s32);
extern s32 func_0025ABF0(s32);

/* draw a model tree while a motion is running */
void func_00268700(NJS_OBJECT *object, s32 clip) {
    s32 draw = 1;
    u32 flags;
    s32 moved;

    if (object == 0) {
        func_002A6A80(D_003FDCC8, D_002E71A4, 0, clip);
        D_002E71A4++;
        D_00BB8B00++;
        return;
    }
    flags = object->evalflags;
    func_0025B178(0);
    moved = func_00268D38(D_002E6BA0, object, 0);
    if ((flags & 7) != 7 && !moved) {
        if (!(flags & 1)) {
            func_0025D780(&object->pos);
        }
        if (!(flags & 2)) {
            func_0025BDF8(object->ang, flags & 0x20);
        }
        if (!(flags & 4)) {
            if (object->scl.x == 0.0f || object->scl.y == 0.0f || object->scl.z == 0.0f) {
                draw = 0;
            } else {
                func_0025C4F8(&object->scl);
            }
        }
    }
    if (!(flags & 8) && draw) {
        func_00268310(object->model, clip, flags);
    }
    D_00BB8B00++;
    D_002E71A4++;
    if (!(flags & 0x10)) {
        func_00268700(object->child, clip);
    }
    func_0025ABF0(1);
    if (object->sibling != 0) {
        func_00268700(object->sibling, clip);
    }
}

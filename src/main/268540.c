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

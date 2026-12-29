#include "ninja.h"

extern s32 thCnkDrawModelFlags(void *, s32, u32);

s32 thCnkDrawModel(void *a, s32 b) {
    return thCnkDrawModelFlags(a, b, 0);
}


extern s32 njCnkMotionNode;
extern s32 thShapeNodeIndex;
extern s32 njPushMatrixEx(void); /* s32: the register choice needs it */
extern void njTranslateV(NJS_VECTOR *);
extern void njRotateEx(s32 *, u32);
extern void njScaleV(NJS_VECTOR *);
extern void njPopMatrixEx(void);

/* draw a model tree (the walk behind njDrawObject) */
void thCnkDrawObjectTree(NJS_OBJECT *object) {
    u32 flags;
    s32 draw;
    s32 clip;

    if (object == 0) {
        njCnkMotionNode++;
        thShapeNodeIndex++;
        return;
    }
    do {
        flags = object->evalflags;
        draw = 1;
        if ((flags & 7) == 7) {
            if (!(flags & 8)) {
                thCnkDrawModelFlags(object->model, 0, flags);
            }
            if (!(flags & 0x10)) {
                thCnkDrawObjectTree(object->child);
            }
        } else {
            njPushMatrixEx();
            if (!(flags & 1)) {
                njTranslateV(&object->pos);
            }
            if (!(flags & 2)) {
                clip = flags & 0x20;
                njRotateEx(object->ang, clip);
            }
            if (!(flags & 4)) {
                if (object->scl.x == 0.0f || object->scl.y == 0.0f || object->scl.z == 0.0f) {
                    draw = 0;
                } else {
                    njScaleV(&object->scl);
                }
            }
            if (!(flags & 8) && draw) {
                clip = thCnkDrawModelFlags(object->model, 0, flags);
            }
            if (!(flags & 0x10) && !((flags & 0x100) && clip)) {
                thCnkDrawObjectTree(object->child);
            }
            njPopMatrixEx();
        }
        object = object->sibling;
    } while (object != 0);
}

extern char D_003FDCC8[];
extern void scePrintf(const char *, ...);
extern s32 njPushMatrix(f32 *);
extern s32 thMotionNodeMatrix(f32 *, NJS_OBJECT *, s32);
extern s32 njPopMatrix(s32);

/* draw a model tree while a motion is running */
void thCnkDrawMotionTree(NJS_OBJECT *object, s32 clip) {
    s32 draw = 1;
    u32 flags;
    s32 moved;

    if (object == 0) {
        scePrintf(D_003FDCC8, njCnkMotionNode, 0, clip);
        njCnkMotionNode++;
        thShapeNodeIndex++;
        return;
    }
    flags = object->evalflags;
    njPushMatrix(0);
    moved = thMotionNodeMatrix(njCurrentMatrix, object, 0);
    if ((flags & 7) != 7 && !moved) {
        if (!(flags & 1)) {
            njTranslateV(&object->pos);
        }
        if (!(flags & 2)) {
            njRotateEx(object->ang, flags & 0x20);
        }
        if (!(flags & 4)) {
            if (object->scl.x == 0.0f || object->scl.y == 0.0f || object->scl.z == 0.0f) {
                draw = 0;
            } else {
                njScaleV(&object->scl);
            }
        }
    }
    if (!(flags & 8) && draw) {
        thCnkDrawModelFlags(object->model, clip, flags);
    }
    thShapeNodeIndex++;
    njCnkMotionNode++;
    if (!(flags & 0x10)) {
        thCnkDrawMotionTree(object->child, clip);
    }
    njPopMatrix(1);
    if (object->sibling != 0) {
        thCnkDrawMotionTree(object->sibling, clip);
    }
}

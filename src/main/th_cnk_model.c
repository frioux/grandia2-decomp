/* The renderer: drawing a chunk model or object tree. */
#include "common.h"
#include "th_render.h"

extern ThModelCache *thCurrentModelCache;
extern s32 thShapeNodeIndex;
extern s32 njCnkMotionNode;
extern s32 njCnkShapeMotion;
extern u32 thPacketTexId;
extern ThStripNode thModifierVolumeNode;

extern ThModelCache *thModelCacheGet(NJS_CNK_MODEL *);
extern s32 thCnkPlistHasStripFlag80(NJS_CNK_MODEL *);
extern s32 thCnkVlistDraw(s32 *, s32, s32);
extern void thCnkPlistDraw(s16 *, s32);
extern void thCnkStripEntries(void);
extern ThDrawEntry *__th_drawentry_trans(void);
extern void thDrawEntrySetState(ThDrawEntry *, s32);
/* s32: the register choice needs it */
extern s32 njPushMatrixEx(void);
extern void njTranslateV(NJS_VECTOR *);
extern void njRotateEx(s32 *, u32);
extern void njScaleV(NJS_VECTOR *);
extern void njPopMatrixEx(void);
extern s32 njPushMatrix(f32 *);
extern s32 njPopMatrix(s32);
extern s32 thMotionNodeMatrix(f32 *, NJS_OBJECT *, s32);
extern void scePrintf(const char *, ...);

/* draw one chunk model: its opaque list, then its polygons */
s32 thCnkDrawModelFlags(NJS_CNK_MODEL *object, s32 shape, u32 evalflags) {
    s32 restore = 0;

    if (object->plist == 0) {
        if (object->vlist != 0) {
            thCnkVlistDraw(object->vlist, shape, 1);
            return; /* without a value: the call becomes a jump */
        }
        return;
    }
    thCurrentModelCache = thModelCacheGet(object);
    if (thCurrentModelCache == 0) {
        return 0;
    }
    if (thCnkPlistHasStripFlag80(object)) {
        thCurrentModelCache->flags |= 0x120;
    }
    if (shape != 0) {
        thCurrentModelCache->flags |= 0x20;
    }
    if (evalflags & 0x60000000) {
        thCurrentModelCache->flags |= 0x20;
    }
    thPacketTexId = 0xFFFFFFFE;
    if (njCnkShapeMotion != 0 && shape == 0) {
        restore = 1;
        thShapeNodeIndex = njCnkMotionNode - 1;
        if (njCnkMotionNode - 1 < 0) {
            thShapeNodeIndex = 0;
        }
        shape = njCnkShapeMotion;
        thCurrentModelCache->flags |= 0x20;
    }
    if (thCurrentModelCache->flags & 0x424) {
        if (object->vlist != 0 && thCnkVlistDraw(object->vlist, shape, 0) != 0) {
            thCurrentModelCache->flags |= 0x60;
        }
    }
    if (thCurrentModelCache->flags & 0x24) {
        if (object->plist != 0) {
            thCnkPlistDraw(object->plist, shape);
        } else {
            thCurrentModelCache->flags |= 0x80;
        }
    }
    thCurrentModelCache->draws++;
    thCnkStripEntries();
    if (thCurrentModelCache->flags & 0x10) {
        ThDrawEntry *entry = __th_drawentry_trans();

        thDrawEntrySetState(entry, 1);
        entry->node = &thModifierVolumeNode;
        entry->drawType = 0x12;
        entry->count = 1;
        entry->lightPacket = 0;
    }
    if (restore) {
        njCnkShapeMotion = 0;
    }
    return 0;
}

/* the same with no evalflags */
s32 thCnkDrawModel(NJS_CNK_MODEL *model, s32 shape) {
    return thCnkDrawModelFlags(model, shape, 0);
}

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
        if ((flags & NJD_EVAL_UNIT) == NJD_EVAL_UNIT) {
            if (!(flags & NJD_EVAL_HIDE)) {
                thCnkDrawModelFlags(object->model, 0, flags);
            }
            if (!(flags & NJD_EVAL_BREAK)) {
                thCnkDrawObjectTree(object->child);
            }
        } else {
            njPushMatrixEx();
            if (!(flags & NJD_EVAL_UNIT_POS)) {
                njTranslateV(&object->pos);
            }
            if (!(flags & NJD_EVAL_UNIT_ANG)) {
                /* matching quirk: the variable also takes the model's result,
                   so it holds this flag when the model is not drawn */
                clip = flags & NJD_EVAL_ZXY_ANG;
                njRotateEx(object->ang, clip);
            }
            if (!(flags & NJD_EVAL_UNIT_SCL)) {
                if (object->scl.x == 0.0f || object->scl.y == 0.0f || object->scl.z == 0.0f) {
                    draw = 0;
                } else {
                    njScaleV(&object->scl);
                }
            }
            if (!(flags & NJD_EVAL_HIDE) && draw) {
                clip = thCnkDrawModelFlags(object->model, 0, flags);
            }
            if (!(flags & NJD_EVAL_BREAK) && !((flags & NJD_EVAL_CLIP) && clip)) {
                thCnkDrawObjectTree(object->child);
            }
            njPopMatrixEx();
        }
        object = object->sibling;
    } while (object != 0);
}

/* draw a model tree while a motion is running */
void thCnkDrawMotionTree(NJS_OBJECT *object, s32 shape) {
    s32 draw = 1;
    u32 flags;
    s32 moved;

    if (object == 0) {
        scePrintf(STR_003FDCC8, njCnkMotionNode, 0, shape);
        njCnkMotionNode++;
        thShapeNodeIndex++;
        return;
    }
    flags = object->evalflags;
    njPushMatrix(0);
    moved = thMotionNodeMatrix(njCurrentMatrix, object, 0);
    if ((flags & NJD_EVAL_UNIT) != NJD_EVAL_UNIT && !moved) {
        if (!(flags & NJD_EVAL_UNIT_POS)) {
            njTranslateV(&object->pos);
        }
        if (!(flags & NJD_EVAL_UNIT_ANG)) {
            njRotateEx(object->ang, flags & NJD_EVAL_ZXY_ANG);
        }
        if (!(flags & NJD_EVAL_UNIT_SCL)) {
            if (object->scl.x == 0.0f || object->scl.y == 0.0f || object->scl.z == 0.0f) {
                draw = 0;
            } else {
                njScaleV(&object->scl);
            }
        }
    }
    if (!(flags & NJD_EVAL_HIDE) && draw) {
        thCnkDrawModelFlags(object->model, shape, flags);
    }
    thShapeNodeIndex++;
    njCnkMotionNode++;
    if (!(flags & NJD_EVAL_BREAK)) {
        thCnkDrawMotionTree(object->child, shape);
    }
    njPopMatrix(1);
    if (object->sibling != 0) {
        thCnkDrawMotionTree(object->sibling, shape);
    }
}

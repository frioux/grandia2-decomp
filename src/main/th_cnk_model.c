/* The renderer: drawing a chunk model or object tree. */
#include "common.h"
#include "ninja.h"

typedef struct {
    void *model;
    void *plist;
} Object;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u32 flags;
    s32 count;
} Ctx;

typedef struct {
    u8 unk0[0x50];
    s32 kind;
    s32 unk54;
    u8 unk58[0xC];
    s32 unk64;
    void *data;
} Entry;

extern Ctx *thCurrentModelCache;
extern s32 thShapeNodeIndex;
extern s32 njCnkMotionNode;
extern s32 njCnkShapeMotion;
extern u32 thPacketTexId;
extern u8 thModifierVolumeNode[];
extern Ctx *thModelCacheGet(Object *);
extern s32 thCnkPlistHasStripFlag80(Object *);
extern s32 thCnkVlistDraw(void *, s32, s32);
extern void thCnkPlistDraw(void *, s32);
extern void thCnkStripEntries(void);
extern Entry *__th_drawentry_trans(void);
extern void thDrawEntrySetState(Entry *, s32);
extern s32 njPushMatrixEx(void);
/* s32: the register choice needs it */
extern void njTranslateV(NJS_VECTOR *);
extern void njRotateEx(s32 *, u32);
extern void njScaleV(NJS_VECTOR *);
extern void njPopMatrixEx(void);
extern char D_003FDCC8[];
extern void scePrintf(const char *, ...);
extern s32 njPushMatrix(f32 *);
extern s32 thMotionNodeMatrix(f32 *, NJS_OBJECT *, s32);
extern s32 njPopMatrix(s32);

/* draw one chunk model: its opaque list, then its polygons */
s32 thCnkDrawModelFlags(Object *object, s32 clip, u32 flags) {
    s32 restore = 0;

    if (object->plist == 0) {
        if (object->model != 0) {
            thCnkVlistDraw(object->model, clip, 1);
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
    if (clip != 0) {
        thCurrentModelCache->flags |= 0x20;
    }
    if (flags & 0x60000000) {
        thCurrentModelCache->flags |= 0x20;
    }
    thPacketTexId = 0xFFFFFFFE;
    if (njCnkShapeMotion != 0 && clip == 0) {
        restore = 1;
        thShapeNodeIndex = njCnkMotionNode - 1;
        if (njCnkMotionNode - 1 < 0) {
            thShapeNodeIndex = 0;
        }
        clip = njCnkShapeMotion;
        thCurrentModelCache->flags |= 0x20;
    }
    if (thCurrentModelCache->flags & 0x424) {
        if (object->model != 0 && thCnkVlistDraw(object->model, clip, 0) != 0) {
            thCurrentModelCache->flags |= 0x60;
        }
    }
    if (thCurrentModelCache->flags & 0x24) {
        if (object->plist != 0) {
            thCnkPlistDraw(object->plist, clip);
        } else {
            thCurrentModelCache->flags |= 0x80;
        }
    }
    thCurrentModelCache->count++;
    thCnkStripEntries();
    if (thCurrentModelCache->flags & 0x10) {
        Entry *entry = __th_drawentry_trans();

        thDrawEntrySetState(entry, 1);
        entry->data = thModifierVolumeNode;
        entry->kind = 0x12;
        entry->unk64 = 1;
        entry->unk54 = 0;
    }
    if (restore) {
        njCnkShapeMotion = 0;
    }
    return 0;
}

s32 thCnkDrawModel(void *a, s32 b) {
    return thCnkDrawModelFlags(a, b, 0);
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

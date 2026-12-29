#include "common.h"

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
    u8 pad0[0x50];
    s32 kind;
    s32 unk54;
    u8 pad58[0xC];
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

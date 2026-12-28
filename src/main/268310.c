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

extern Ctx *D_00BB8AFC;
extern s32 D_00BB8B00;
extern s32 D_002E71A4;
extern s32 D_002E71A8;
extern u32 D_008459D4;
extern u8 D_00B891B8[];
extern Ctx *func_00267BE8(Object *);
extern s32 func_00268280(Object *);
extern s32 func_00262E48(void *, s32, s32);
extern void func_00262A18(void *, s32);
extern void func_002680D8(void);
extern Entry *__th_drawentry_trans(void);
extern void func_00267CE0(Entry *, s32);

/* draw one chunk model: its opaque list, then its polygons */
s32 func_00268310(Object *object, s32 clip, u32 flags) {
    s32 restore = 0;

    if (object->plist == 0) {
        if (object->model != 0) {
            func_00262E48(object->model, clip, 1);
            return; /* without a value: the call becomes a jump */
        }
        return;
    }
    D_00BB8AFC = func_00267BE8(object);
    if (D_00BB8AFC == 0) {
        return 0;
    }
    if (func_00268280(object)) {
        D_00BB8AFC->flags |= 0x120;
    }
    if (clip != 0) {
        D_00BB8AFC->flags |= 0x20;
    }
    if (flags & 0x60000000) {
        D_00BB8AFC->flags |= 0x20;
    }
    D_008459D4 = 0xFFFFFFFE;
    if (D_002E71A8 != 0 && clip == 0) {
        restore = 1;
        D_00BB8B00 = D_002E71A4 - 1;
        if (D_002E71A4 - 1 < 0) {
            D_00BB8B00 = 0;
        }
        clip = D_002E71A8;
        D_00BB8AFC->flags |= 0x20;
    }
    if (D_00BB8AFC->flags & 0x424) {
        if (object->model != 0 && func_00262E48(object->model, clip, 0) != 0) {
            D_00BB8AFC->flags |= 0x60;
        }
    }
    if (D_00BB8AFC->flags & 0x24) {
        if (object->plist != 0) {
            func_00262A18(object->plist, clip);
        } else {
            D_00BB8AFC->flags |= 0x80;
        }
    }
    D_00BB8AFC->count++;
    func_002680D8();
    if (D_00BB8AFC->flags & 0x10) {
        Entry *entry = __th_drawentry_trans();

        func_00267CE0(entry, 1);
        entry->data = D_00B891B8;
        entry->kind = 0x12;
        entry->unk64 = 1;
        entry->unk54 = 0;
    }
    if (restore) {
        D_002E71A8 = 0;
    }
    return 0;
}

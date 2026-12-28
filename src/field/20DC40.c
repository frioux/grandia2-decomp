#include "common.h"
#include "slots.h"

extern void *func_0020D248(s32);
extern void func_002093F8(void *);
extern s32 func_00209700();
extern s32 func_00234188(s32, s32);
extern s32 func_00234278(s32);
extern s32 D_0023A160;
extern s32 D_00239ED8;
extern s32 D_00248734;
extern s32 D_0024873C;

typedef struct {
    u8 pad0[8];
    void *model;
} Placed;

extern Placed *func_00209F30(s32);

void func_0020DC40(void) {
    s32 i;
    Placed *placed;

    func_002093F8(&D_00239ED8);
    for (i = 0; (placed = func_00209F30(i)) != NULL; i++) {
        if (placed->model != NULL) {
            (*(void (**)(void *)) njLoadTextureSlot)(placed->model);
        }
    }
}

typedef struct {
    u8 pad0[8];
    void *data;
} Item;

void func_0020DCA8(void) {
    s32 i;
    Item *item;

    func_002093F8(&D_00239ED8);
    for (i = 0; (item = func_00209F30(i)) != 0; i++) {
        if (item->data != 0) {
            (*(void (**)(void *)) njReleaseTextureSlot)(item->data);
        }
    }
}

typedef struct {
    u8 pad0[4];
    s32 used;
    void *data;
} Entry;

void func_0020DD10(void) {
    s32 i;
    Entry *item;

    func_002093F8(&D_00239ED8);
    for (i = 0; (item = (Entry *) func_00209F30(i)) != 0; i++) {
        if (item->data != 0) {
            (*(void (**)(void *)) njReleaseTextureSlot)(item->data);
            item->used = 0;
        }
    }
}

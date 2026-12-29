#include "common.h"

extern s32 MdlPoolSelect(s32 *);
extern s32 MdlPoolReset();
typedef struct {
    s32 count;
    void *items[1];
} ItemList;

extern ItemList *fldModelTable;
extern void FldObjSetupNodes(void *);
extern s32 gFldModelPool;
extern s32 D_00248B58;
extern s32 func_00209678();
extern s32 FldObjFreeTextures();

void FldObjReset(void) {
    MdlPoolSelect(&gFldModelPool);
    MdlPoolReset();
    D_00248B58 = 0;
    fldModelTable->count = 0;
}

void FldObjFree(void) {
    MdlPoolSelect(&gFldModelPool);
    FldObjFreeTextures();
    func_00209678();
    D_00248B58 = 0;
    fldModelTable->count = 0;
}

void FldObjAdd(void *item) {
    s32 count = fldModelTable->count;

    fldModelTable->items[count] = item;
    fldModelTable->count = count + 1;
    FldObjSetupNodes(item);
}

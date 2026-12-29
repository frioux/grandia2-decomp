#include "common.h"

extern void MdlPoolSelect(s32 *);
extern s32 MdlPoolAddModel(s32, s32);
extern s32 gFldTreasurePool;

s32 FldTreasureModelAdd(s32 arg0, s32 arg1) {
    MdlPoolSelect(&gFldTreasurePool);
    return MdlPoolAddModel(arg0, arg1);
}

extern s32 *MdlPoolGetModel(s32);

s32 *FldTreasureModelFindById(s32 id) {
    s32 i = 0;
    s32 *item;

    MdlPoolSelect(&gFldTreasurePool);
    while ((item = MdlPoolGetModel(i)) != 0) {
        i++;
        if (*item == id) {
            return item;
        }
    }
    return 0;
}

#include "common.h"

extern s32 gFieldIniMainFlag;
extern s32 D_002396E0;
extern s32 gFieldIniGold;
extern s32 D_002396E8;
extern s32 D_002396EC;
extern s8 gFieldIniAllItems;

s32 FieldIniMainFlagGet(void) {
    return gFieldIniMainFlag;
}

s32 func_00206898(void) {
    return D_002396E0;
}

s32 FieldIniGoldGet(void) {
    return gFieldIniGold;
}

s32 func_002068B8(void) {
    return D_002396E8;
}

s32 func_002068C8(void) {
    return D_002396EC;
}

s8 FieldIniAllItemsGet(void) {
    return gFieldIniAllItems;
}

#include "common.h"

extern s32 gFieldIniMainFlag;
extern s32 gFieldIniExp;
extern s32 gFieldIniGold;
extern s32 D_002396E8;
extern s32 D_002396EC;
extern s8 gFieldIniAllItems;

s32 FieldIniMainFlagGet(void) {
    return gFieldIniMainFlag;
}

s32 FieldIniExpGet(void) {
    return gFieldIniExp;
}

s32 FieldIniGoldGet(void) {
    return gFieldIniGold;
}

s32 FieldIniCurrency1Get(void) {
    return D_002396E8;
}

s32 FieldIniCurrency2Get(void) {
    return D_002396EC;
}

s8 FieldIniAllItemsGet(void) {
    return gFieldIniAllItems;
}

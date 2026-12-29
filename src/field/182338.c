#include "common.h"

extern u8 *ChrTenantGetChecked(s32);
extern u8 *FldTreasureGet(s16);
extern u8 *PartyGetMemberById(s32);
extern u8 *FldObjGet(s32);

/* the model of a character, object or effect, by kind and number */
u8 *DebugFindModel(s32 kind, s32 id) {
    u8 *model;
    u8 *owner;

    switch (kind) {
    case 0:
        owner = PartyGetMemberById(id);
        model = NULL;
        if (owner != NULL) {
            model = *(u8 **)(owner + 0x24);
        }
        break;
    case 1:
        owner = ChrTenantGetChecked(id);
        model = NULL;
        if (owner != NULL) {
            model = *(u8 **)(owner + 0xC);
        }
        break;
    case 2:
        model = FldObjGet(id);
        break;
    case 3:
        owner = FldTreasureGet(id);
        model = NULL;
        if (owner != NULL) {
            model = *(u8 **)(owner + 0x10);
        }
        break;
    }
    return model;
}

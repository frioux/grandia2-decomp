#include "common.h"

extern void MdlPoolSelect(void *);
extern s32 MdlPoolGetModel(s32);
extern s8 gFieldPartyModelPools;

s32 FieldPartySlotGetModel(s32 arg0) {
    MdlPoolSelect((arg0 * 0x48) + (&gFieldPartyModelPools));
    return MdlPoolGetModel(0);
}

#include "common.h"
#include "field_occ.h"

extern u8 *func_0020DD80(s32);
extern u8 *func_00216C98(u8 *, u8);

void OccShakeBegin(OccEntry *o) {
    OccShake *p = &o->params.shake;
    u8 *model = func_0020DD80(p->id);

    if (model != NULL && p->part != 0) {
        u8 *part = func_00216C98(model, p->part);

        *(u32 *)(part + 4) &= 0xFFFFFFFD;
    }
}

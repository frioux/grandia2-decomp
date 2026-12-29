#include "common.h"
#include "field_occ.h"

extern u8 *FldObjGet(s32);
extern u8 *ChrModelFindPart(u8 *, u8);

void OccShakeBegin(OccEntry *o) {
    OccShake *p = &o->params.shake;
    u8 *model = FldObjGet(p->id);

    if (model != NULL && p->part != 0) {
        u8 *part = ChrModelFindPart(model, p->part);

        *(u32 *)(part + 4) &= 0xFFFFFFFD;
    }
}

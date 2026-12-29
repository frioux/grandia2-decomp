#include "common.h"

typedef struct {
    u8 pad0[7];
    u8 flags;
} Sub1D8F28;

typedef struct {
    u8 pad0[0x4C];
    Sub1D8F28 *unk4C;
} Obj1D8F28;

s32 ChrTenantOpSenseOff(void *arg0, Obj1D8F28 *o) {
    if (o->unk4C != 0) {
        o->unk4C->flags &= 0xFE;
        o->unk4C->flags &= 0xFB;
        return 0;
    }
}

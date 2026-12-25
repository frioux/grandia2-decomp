#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk254E40;

Unk254E40 *func_00254E40(Unk254E40 *self, s32 value) {
    self->unk4 = value;
    return self;
}

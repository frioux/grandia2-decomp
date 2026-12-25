#include "common.h"

typedef struct {
    u8 unk0[0x5C];
} Unk00187B28;

extern Unk00187B28 *D_00187B28;

Unk00187B28 *func_00179FA8(s32 index) {
    return &D_00187B28[index];
}

#include "common.h"

typedef struct {
    u16 unk0;
    s16 count;
    void *items[1];
} List1CEE38;

extern List1CEE38 D_00239840;

s32 func_001CEE38(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= D_00239840.count) {
        return 0;
    }
    return (s32)D_00239840.items[i];
}

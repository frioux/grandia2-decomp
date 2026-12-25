#include "common.h"

s32 func_00271FF0(s32 *value) {
    if (*value < 0) {
        return 1;
    }
    return 0;
}

typedef struct {
    u32 unk0;
    u32 unk4;
} E;
extern E D_00DBB540[];
extern u32 D_002E8480;

void func_00272000(u32 *key) {
    u32 n;

    if (key != 0 && *key != 0xFFFFFFFF && (n = D_002E8480) != 0) {
        *key = 0xFFFFFFFF;
        D_002E8480 = n - 1;
    }
}

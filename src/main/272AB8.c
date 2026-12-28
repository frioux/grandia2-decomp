#include "common.h"

typedef struct {
    u32 unk0;
    void *unk4;
    s32 unk8;
} E;
extern E D_00DBBEA0[];
extern u32 mapModelCount;

s32 func_00272AB8(u32 key) {
    u32 i;

    for (i = 0; i < mapModelCount; i++) {
        if (D_00DBBEA0[i].unk0 == key) {
            return i;
        }
    }
    return -1;
}

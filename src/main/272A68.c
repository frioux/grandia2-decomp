#include "common.h"

typedef struct {
    u32 unk0;
    void *unk4;
    s32 unk8;
} E;
extern E D_00DBBEA0[];
extern u32 mapModelCount;

E *func_00272A68(u32 key) {
    u32 i;

    for (i = 0; i < mapModelCount; i++) {
        if (D_00DBBEA0[i].unk0 == key) {
            return &D_00DBBEA0[i];
        }
    }
    return 0;
}

#include "common.h"

typedef struct {
    s32 id;
    s32 unk4[16];
} E;
extern E *D_002E6D1C;
extern u32 D_002E6D20;

E *func_00273410(s32 id) {
    u32 i;

    if (D_002E6D1C == 0) {
        return 0;
    }
    for (i = 0; i < D_002E6D20; i++) {
        if (D_002E6D1C[i].id == id) {
            return &D_002E6D1C[i];
        }
    }
    return 0;
}

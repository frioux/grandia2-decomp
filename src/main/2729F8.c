#include "common.h"

typedef struct  {
    u32 unk0;
    void *unk4;
    s32 unk8;
} E;
extern E D_00DBBEA0[];
extern u32 D_002E8484;
extern s32 func_0025F000(void *);

void func_002729F8(void) {
    u32 i;
    for (i = 0; i < D_002E8484; i++) {
        func_0025F000(D_00DBBEA0[i].unk4);
    }
}

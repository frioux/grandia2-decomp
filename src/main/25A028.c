#include "common.h"

typedef struct {
    u8 *unk0;
    u32 count;
} List;
extern s32 D_002E6D1C;
extern void func_00272F40(void *);

s32 func_0025A028(List *list) {
    u8 *p = list->unk0;
    u32 i;

    if (D_002E6D1C == 0) {
        return -1;
    }
    for (i = 0; i < list->count; i++) {
        func_00272F40(p);
        p += 0xC;
    }
    return 1;
}

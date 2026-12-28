#include "common.h"

typedef struct  {
    u8 pad[0x6C];
} Member1C8878;
extern Member1C8878 *D_0023A360;
extern Member1C8878 *func_001C8998(Member1C8878 *member, s8 slot, s32 item, s32 mode);
extern Member1C8878 *func_001C9288(Member1C8878 *member, s16 slot, s32 item, s32 arg3, s32 mode);

void func_001C8878(s32 mode, s32 index) {
    Member1C8878 *p = D_0023A360;
    s32 i;

    p += index;
    switch (mode) {
    case 1:
        for (i = 1; i < 6; i++) {
            p = func_001C8998(p, i, 0, 1);
        }
        break;
    case 2:
        for (i = 4; i < 6; i++) {
            p = func_001C8998(p, i, 0, 1);
        }
        break;
    }
    p = D_0023A360;
    p += index;
    if (mode != 0) {
        for (i = 0; i < 6; i++) {
            p = func_001C9288(p, i, 0, 0, 1);
        }
    }
}

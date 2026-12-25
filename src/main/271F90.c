#include "common.h"

typedef struct {
    u32 unk0;
    u32 unk4;
} E;
extern E D_00DBB540[];
extern u32 D_002E8480;

E *func_00271F90(u32 key) {
    u32 used = 0;
    s32 i;
    E *e = D_00DBB540;

    for (i = 0; i < 0x12C; i++, e++) {
        if (e->unk0 == key) {
            return e;
        }
        if (e->unk0 != 0xFFFFFFFF) {
            used++;
        }
        if (D_002E8480 < used) {
            break;
        }
    }
    return 0;
}

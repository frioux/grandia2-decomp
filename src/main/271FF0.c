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

extern char D_003FE2F0[];
extern char D_003FE318[];
extern void func_002A6A80(char *, ...);
extern E *func_00271F90(u32);

E *thTexMan_Entry(u32 key) {
    E *e;
    E *slot;

    if (key == 0xFFFFFFFF) {
        func_002A6A80(D_003FE2F0, 0xFFFFFFFF);
        return 0;
    }
    e = func_00271F90(key);
    if (e != 0) {
        return e;
    }
    slot = func_00271F90(0xFFFFFFFF);
    if (slot == 0) {
        func_002A6A80(D_003FE318, D_002E8480);
        return D_00DBB540;
    }
    slot->unk0 = key;
    D_002E8480++;
    return slot;
}

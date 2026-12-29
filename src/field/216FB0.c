#include "common.h"

typedef struct {
    s32 id;
    s32 value;
    s32 unk8;
    s32 unkC;
} S216FB0;

typedef struct {
    u8 pad0[0xC];
    S216FB0 *tableC;
    S216FB0 *table10;
} S216FB0Set;

typedef struct {
    u8 pad0[0x3C];
    S216FB0Set *set;
} S216FB0Obj;

s32 ChrModelGetMotion(S216FB0Obj *arg0, s32 arg1) {
    S216FB0 *t;
    s32 i;

    if (arg0 == 0 || (t = !(arg1 & 0x80) ? arg0->set->tableC : arg0->set->table10) == 0) {
        return 0;
    }
    for (i = 0; t[i].id != 0; i++) {
        if (t[i].id == (arg1 & 0x7F)) {
            return t[i].value;
        }
    }
    return 0;
}

S216FB0 *ChrModelFindMotion(S216FB0Obj *arg0, s32 arg1) {
    S216FB0 *t;
    s32 i;

    if (arg0 == 0 || (t = !(arg1 & 0x80) ? arg0->set->tableC : arg0->set->table10) == 0) {
        return 0;
    }
    for (i = 0; t[i].id != 0; i++) {
        if (t[i].id == (arg1 & 0x7F)) {
            return &t[i];
        }
    }
    return 0;
}

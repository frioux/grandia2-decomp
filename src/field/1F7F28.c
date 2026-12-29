#include "common.h"

typedef struct SubEntry {
    s32 id;
    u8 pad4[8];
    s32 value;
} SubEntry;

typedef struct SubSet {
    u8 pad0[0xC];
    SubEntry *first;
    SubEntry *second;
} SubSet;

typedef struct SubOwner {
    u8 pad0[0x38];
    u16 kind;
    u8 pad3A[2];
    SubSet *set;
} SubOwner;

s32 SndCueListForMotion(SubOwner *o) {
    SubEntry *e;
    s32 i;

    if (o == 0 || (e = !(o->kind & 0x80) ? o->set->first : o->set->second) == 0) {
        return 0;
    }
    for (i = 0; e[i].id != 0; i++) {
        if (e[i].id == (s16)o->kind) {
            return e[i].value;
        }
    }
}

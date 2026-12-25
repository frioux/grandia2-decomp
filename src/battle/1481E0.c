#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
} Unk1708FC;
extern Unk1708FC *D_001708FC;

s32 func_001481E0(s32 a, s32 b) {
    s32 found;
    found = ((D_001708FC != 0) && (D_001708FC->unk0 == a)) && (D_001708FC->unk4 == b);
    /* the repeated test in a do-while is what matches the disc's registers */
    do {
        found = ((D_001708FC != 0) && (D_001708FC->unk0 == a)) && (D_001708FC->unk4 == b);
        return found;
    } while (0);
}

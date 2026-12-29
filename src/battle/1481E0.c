#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
} Unk1708FC;
extern Unk1708FC *btlResult;

s32 BtlResultIsAtStep(s32 a, s32 b) {
    s32 found;
    found = ((btlResult != 0) && (btlResult->unk0 == a)) && (btlResult->unk4 == b);
    /* the repeated test in a do-while is what matches the disc's registers */
    do {
        found = ((btlResult != 0) && (btlResult->unk0 == a)) && (btlResult->unk4 == b);
        return found;
    } while (0);
}

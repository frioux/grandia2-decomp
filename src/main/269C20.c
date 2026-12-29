#include "common.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} E;
extern E sysHeapNodes[];

s32 thHeapFindBlockAt(u32 a) {
    E *e = sysHeapNodes;
    s32 i;

    for (i = 0; i < 0x578; i++, e++) {
        if ((e->unk8 & 2) && e->unk0 == a) {
            return i;
        }
    }
    return -1;
}

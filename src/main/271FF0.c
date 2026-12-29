#include "common.h"

s32 thTexIsFullSize(s32 *value) {
    if (*value < 0) {
        return 1;
    }
    return 0;
}

typedef struct {
    u32 unk0;
    u32 unk4;
} E;
extern E thTexManEntries[];
extern u32 thTexManCount;

void thTexMan_Delete(u32 *key) {
    u32 n;

    if (key != 0 && *key != 0xFFFFFFFF && (n = thTexManCount) != 0) {
        *key = 0xFFFFFFFF;
        thTexManCount = n - 1;
    }
}

extern char D_003FE2F0[];
extern char D_003FE318[];
extern void scePrintf(char *, ...);
extern E *thTexMan_Find(u32);

E *thTexMan_Entry(u32 key) {
    E *e;
    E *slot;

    if (key == 0xFFFFFFFF) {
        scePrintf(D_003FE2F0, 0xFFFFFFFF);
        return 0;
    }
    e = thTexMan_Find(key);
    if (e != 0) {
        return e;
    }
    slot = thTexMan_Find(0xFFFFFFFF);
    if (slot == 0) {
        scePrintf(D_003FE318, thTexManCount);
        return thTexManEntries;
    }
    slot->unk0 = key;
    thTexManCount++;
    return slot;
}

#include "common.h"

typedef struct {
    u16 unk0;
    s16 count;
    void *items[1];
} List1CEE38;

extern List1CEE38 gParty;

s32 PartyMemberGet(s32 i) {
    if (i < 0) {
        return 0;
    }
    if (i >= gParty.count) {
        return 0;
    }
    return (s32)gParty.items[i];
}

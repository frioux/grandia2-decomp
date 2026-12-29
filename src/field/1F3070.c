#include "common.h"
#include "field_occs.h"

void OccsStopLoop(s16 index) {
    if (index >= 0 && index < occsTable->count) {
        /* matching quirk: the order of the address's operands */
        OccsEntry *script =
            (OccsEntry *)(index * sizeof(OccsEntry) + (u32)occsTable->items);

        if (script->flags & 0x10) {
            script->flags |= 0x20;
        }
    }
}

void OccsSleep(s16 index) {
    if (index >= 0 && index < occsTable->count) {
        /* matching quirk: the order of the address's operands */
        OccsEntry *script =
            (OccsEntry *)(index * sizeof(OccsEntry) + (u32)occsTable->items);

        if (script->flags & 0x10) {
            script->state = 0;
            script->flags &= ~0x10;
        }
    }
}

void OccsWakeById(s16 id) {
    s32 i;

    for (i = 0; i < occsTable->count; i++) {
        if (occsTable->items[i].id == id) {
            OccsWake(i);
            break;
        }
    }
}

/* A condition of kind 1 is its first term alone, 2 both, 3 either, 4 one of
 * the two; 5 and up compare the current chapter byte; 0 always holds. */
typedef struct {
    u16 pad;
    s16 group;
    s16 number;
    u16 expected;
} FlagAt;

extern s32 EvtFlagGetByType(s32, s32);
extern u8 *gSaveTimeOfDayPtr;

s32 OccCondCheck(OccCond *condition) {
    s32 results[4];

    if (condition->op == 0) {
        return 1;
    }
    if (condition->op < 5) {
        s32 i;

        for (i = 0; i < 2; i++) {
            /* matching quirk: the term seen two bytes early, so that its members
               keep their offsets from the condition */
            FlagAt *test = (FlagAt *)((u8 *)condition + i * 6);
            u16 expected = test->expected;
            s32 value = EvtFlagGetByType(test->group, test->number);

            if (expected != 0) {
                if (value != 0) {
                    results[i] = 1;
                } else {
                    results[i] = 0;
                }
            } else {
                if (!(value != 0)) {
                    /* the pair emits nothing; it gives the two walking
                       pointers the disc's registers */
                    test->expected++;
                    test->expected--;
                    results[i] = 1;
                } else {
                    results[i] = 0;
                }
            }
        }
        switch (condition->op) {
        case 1:
            return results[0];
        case 2:
            return results[0] & results[1];
        case 3:
            return results[0] | results[1];
        case 4:
            return results[0] ^ results[1];
        }
        return 0;
    }
    return *gSaveTimeOfDayPtr == (u8) (*(u8 *) &condition->op - 5);
}

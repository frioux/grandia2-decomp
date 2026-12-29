#include "common.h"
#include "slots.h"

typedef struct {
    s8 kind;
    s8 scope;
    u8 pad2[4];
    s8 cures;
    u8 sub;
} Effect1C7F50;

typedef struct {
    s16 max;
    s16 cur;
} Pool1C7F50;

typedef struct {
    u8 pad0[0x1C];
    Pool1C7F50 pool[3];
    s16 stat[6];
    u8 pad34[0x33];
    u8 status;
    u8 pad68[4];
} Member1C7F50;

typedef struct {
    s16 v[14];
} Gain1C7F50;

typedef struct {
    u8 pad0[8];
    s32 coin;
    s32 point;
    Gain1C7F50 gain[8];
} Purse1C7F50;

typedef struct {
    u8 pad0[8];
    s32 coin;
    s32 point;
} Pack1C7F50;

extern Pack1C7F50 *gSaveData;
extern Member1C7F50 *gMembers;
extern Purse1C7F50 *gMenuPartyChanges;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 MemberRecalcStats(Member1C7F50 *member, s32 slot, s32 item, s32 column, s32 mode);

/* whether using an item would change anything */
s32 ItemEffectCanApply(Effect1C7F50 *e, s32 who) {
    s32 targets[4];
    Member1C7F50 now;
    Pack1C7F50 *pack = gSaveData;
    Member1C7F50 *member = gMembers;
    Gain1C7F50 *gain;
    s32 count;
    s32 i;

    if (e->scope == 1) {
        targets[0] = who;
        count = 1;
    } else if (e->scope == 3) {
        count = gMenuMemberCount;
        for (i = 0; i < count; i++) {
            targets[i] = gMenuMembers[i];
        }
    } else if (e->kind == 0xF) {
        switch (e->sub) {
            case 0x3D:
                if (pack->coin + gMenuPartyChanges->coin > 99998) {
                    break;
                }
                return 1;
            case 0x3E:
                if (pack->point + gMenuPartyChanges->point > 99998) {
                    break;
                }
                return 1;
            case 0x4A:
                if (pack->coin + gMenuPartyChanges->coin > 99998) {
                    break;
                }
                return 1;
        }
        return 0;
    } else {
        return 0;
    }
    for (i = 0; i < count; i++) {
        member = gMembers;
        member += targets[i];
        gain = &gMenuPartyChanges->gain[targets[i]];
        (*(s32 (**)(Member1C7F50 *, Member1C7F50 *, s32))memcpySlot)(&now, member, sizeof(Member1C7F50));
        MemberRecalcStats(&now, 0, 0, 0, 3);
        if (member->status & e->cures) {
            return 1;
        }
        if (e->kind == 1 && now.pool[0].cur + gain->v[3] < now.pool[0].max) {
            return 1;
        }
        if (e->kind == 2 && now.pool[1].cur + gain->v[4] < now.pool[1].max) {
            return 1;
        }
        if (e->kind == 3 && now.pool[2].cur + gain->v[5] < now.pool[2].max) {
            return 1;
        }
        if (e->kind == 0xF) {
            switch (e->sub) {
                case 0x3F:
                    if (now.pool[0].max + gain->v[0] < 9999) {
                        return 1;
                    }
                    break;
                case 0x40:
                    if (now.pool[1].max + gain->v[1] < 999) {
                        return 1;
                    }
                    break;
                case 0x41:
                    if (now.pool[2].max + gain->v[2] < 999) {
                        return 1;
                    }
                    break;
                case 0x42:
                    if (now.stat[0] + gain->v[6] < 999) {
                        return 1;
                    }
                    break;
                case 0x43:
                    if (now.stat[1] + gain->v[7] < 999) {
                        return 1;
                    }
                    break;
                case 0x44:
                    if (now.stat[2] + gain->v[8] < 999) {
                        return 1;
                    }
                    break;
                case 0x45:
                    if (now.stat[3] + gain->v[9] < 999) {
                        return 1;
                    }
                    break;
                case 0x46:
                    if (now.stat[4] + gain->v[10] < 999) {
                        return 1;
                    }
                    break;
                case 0x47:
                    if (now.stat[5] + gain->v[11] < 999) {
                        return 1;
                    }
                    break;
                case 0x48:
                    if (now.pool[0].max + gain->v[0] < 9999
                        || now.pool[1].max + gain->v[1] < 999
                        || now.pool[2].max + gain->v[2] < 999) {
                        return 1;
                    }
                    break;
                case 0x49:
                    if (now.stat[0] + gain->v[6] < 999
                        || now.stat[1] + gain->v[7] < 999
                        || now.stat[2] + gain->v[8] < 999
                        || now.stat[3] + gain->v[9] < 999
                        || now.stat[4] + gain->v[10] < 999
                        || now.stat[5] + gain->v[11] < 999) {
                        return 1;
                    }
                    break;
            }
        }
    }
    return 0;
}

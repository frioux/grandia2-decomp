#include "common.h"
#include "slots.h"

typedef struct  {
    s8 kind;
    s8 scope;
    s16 power;
    s16 base;
    u8 tag;
    u8 sub;
    s16 spread;
} Effect1C6DE8;
typedef struct  {
    u16 v[16];
    u8 tag;
    u8 pad21;
} Gain1C6DE8;
typedef struct {
    s8 who;
    s8 count;
    u8 pad[2];
} Pair1C6DE8;
typedef struct  {
    u16 flags;
    u8 pad2[6];
    s32 unk8;
    s32 unkC;
} Purse1C6DE8;
typedef struct  {
    u8 pad0[0x38];
    s16 steps[0x1A];
} Skill1C6DE8;
extern s8 *gMemberSkillTable;
extern Purse1C6DE8 *gMenuPartyChanges;
extern Skill1C6DE8 *gSkillTable;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern void ItemEffectAddToMember(s32 who, Gain1C6DE8 *gain);

void ItemEffectApply(Effect1C6DE8 *e, s32 who) {
    Gain1C6DE8 gain;
    s8 *set;
    Skill1C6DE8 *list;
    s32 i;
    s32 j;
    set = gMemberSkillTable;
    (*((s32 (**)()) memsetSlot))(&gain, 0, 0x22);
    if (e->base != 0) {
        e->power = (e->power * ((e->base + e->spread) * 0.01f)) * (((((f32) syRand()) * 0.000030517578125f) * 0.2f) + 0.9f);
    }
    gain.tag = e->tag;
    if (e->kind == 1) {
        gain.v[1] += e->power;
    } else
        if (e->kind == 2) {
        gain.v[3] += e->power;
    } else
        if (e->kind == 3) {
        gain.v[5] += e->power;
    } else
        if (e->kind == 0xF) {
        switch (e->sub) {
            case 0x3D:
                gMenuPartyChanges->unk8 += e->power;
                gMenuPartyChanges->flags |= 0x80;
                break;
            case 0x3E:
                gMenuPartyChanges->unkC += e->power;
                gMenuPartyChanges->flags |= 0x80;
                break;
            case 0x3F:
                gain.v[0] += e->power;
                gain.v[1] += e->power;
                break;
            case 0x40:
                gain.v[2] += e->power;
                gain.v[3] += e->power;
                break;
            case 0x41:
                gain.v[4] += e->power;
                gain.v[5] += e->power;
                break;
            case 0x42:
                gain.v[6] += e->power;
                break;
            case 0x43:
                gain.v[7] += e->power;
                break;
            case 0x44:
                gain.v[8] += e->power;
                break;
            case 0x45:
                gain.v[9] += e->power;
                break;
            case 0x46:
                gain.v[10] += e->power;
                break;
            case 0x47:
                gain.v[11] += e->power;
                break;
            case 0x48:
                gain.v[0] += e->power;
                gain.v[1] += e->power;
                gain.v[2] += e->power;
                gain.v[3] += e->power;
                gain.v[4] += e->power;
                gain.v[5] += e->power;
                break;
            case 0x49:
                gain.v[6] += e->power;
                gain.v[7] += e->power;
                gain.v[8] += e->power;
                gain.v[9] += e->power;
                gain.v[10] += e->power;
                gain.v[11] += e->power;
                break;
            case 0x4A:
                set += 0x90;
                gMenuPartyChanges->unk8 = 0;
                for (i = 0; i < 4; i++) {
                    Pair1C6DE8 *pair = &((Pair1C6DE8 *)set)[i];

                    list = gSkillTable;
                    list += pair->who;
                    for (j = 0; j < pair->count; j++) {
                        gMenuPartyChanges->unk8 += list->steps[j];
                    }
                }
                gMenuPartyChanges->flags |= 0x80;
                break;
        }
    }
    switch (e->scope) {
        case 1:
            ItemEffectAddToMember(who, &gain);
            if (who == 3) {
            ItemEffectAddToMember(6, &gain);
        }
            break;
        case 3:
            for (i = 0; i < gMenuMemberCount; i++) {
            ItemEffectAddToMember(gMenuMembers[i], &gain);
            if (gMenuMembers[i] == 3) {
                ItemEffectAddToMember(6, &gain);
            }
        }
            break;
    }
}

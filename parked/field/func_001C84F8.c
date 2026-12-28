/* Score 590: right length; registers, operands or order differ. */
#include "common.h"

typedef struct  {
    u8 id;
    u8 kind;
    u16 unk2;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    u16 unk8;
} Use1C84F8;
typedef struct  {
    s8 skill;
    s8 level;
    u8 pad2[2];
} Slot1C84F8;
typedef struct  {
    Slot1C84F8 slot[18];
} Set1C84F8;
typedef struct  {
    u8 pad0[0x14];
    s16 cost;
    u8 id;
    u8 kind;
    u16 unk18;
    u16 unk1A;
    u8 pad1C[0x14];
    u8 unk30;
    u8 pad31[5];
    u8 unk36;
    u8 pad37[0xB];
    s16 power;
    u8 pad44[0x28];
} Skill1C84F8;
typedef struct  {
    u8 pad0[0x22];
    s16 mp;
    u8 pad24[2];
    s16 sp;
    u8 pad28[0xA];
    u16 unk32;
    u8 pad34[0x33];
    u8 status;
    u8 pad68[4];
} Member1C84F8;
typedef struct  {
    s32 v[8];
} Stats1C84F8;
extern Set1C84F8 *D_0023A374;
extern Member1C84F8 *D_0023A360;
extern Skill1C84F8 *D_0023A37C;
extern u16 D_002397EC;
extern f32 func_001CA070(s32 member, s32 magic);
extern void func_001C8E60(Member1C84F8 *member, Stats1C84F8 *stats);
extern s32 func_001C7F50(Use1C84F8 *use, s32 target);
extern void func_001C6DE8(Use1C84F8 *use, s32 target);

s32 func_001C84F8(s16 who, s16 book, s16 slot, s32 target) {
    Use1C84F8 use;
    Stats1C84F8 stats;
    Set1C84F8 *set = D_0023A374;
    Member1C84F8 *member = &D_0023A360[who];
    Member1C84F8 *other = &D_0023A360[target];
    Skill1C84F8 *skill = D_0023A37C;
    s16 cost;
    set += book;
    skill += set->slot[slot].skill;
    if (set->slot[slot].level == 0) {
        return -1;
    }
    if (slot < 0x3D) {
        if ((D_002397EC & 0xF000) != 0x4000) {
            cost = (s32) (*((f32 (**)(f32)) 0x10193C))((skill->cost * func_001CA070(who, 0)) + 0.001f);
        } else {
            cost = skill->cost;
        }
        if (member->mp < cost) {
            return -1;
        }
        do {
            if (target != (-1)) {
                use.id = skill->id;
                use.kind = skill->kind;
                use.unk2 = skill->unk18 + member->unk32;
                use.unk4 = skill->unk1A;
                use.unk6 = skill->unk30;
                use.unk7 = skill->unk36;
                (*((void (**)(Stats1C84F8 *, s32, s32)) 0x10199C))(&stats, 0, sizeof(Stats1C84F8));
                func_001C8E60(member, &stats);
                book = set->slot[slot].skill;
                if (book < 5) {
                    use.unk8 = skill->power * stats.v[0];
                } else
                    if (book < 10) {
                    use.unk8 = skill->power * stats.v[1];
                } else
                    if (book < 16) {
                    use.unk8 = skill->power * stats.v[5];
                } else
                    if (book < 21) {
                    use.unk8 = skill->power * stats.v[2];
                } else
                    if (book < 25) {
                    use.unk8 = skill->power * stats.v[6];
                } else
                    if (book < 30) {
                    use.unk8 = skill->power * stats.v[3];
                } else
                    if (book < 36) {
                    use.unk8 = skill->power * stats.v[7];
                } else {
                    use.unk8 = skill->power * stats.v[4];
                }
                if ((((s8) use.kind) == 1) && (other->status & 0x80)) {
                    if (!(use.unk6 & 0x80)) {
                        return -1;
                    }
                }
                if (func_001C7F50(&use, target) == 0) {
                    return -1;
                }
                member->mp -= cost;
                func_001C6DE8(&use, target);
                return 0;
            }
        }
        while (0);
    } else {
        if ((D_002397EC & 0xF000) != 0x4000) {
            cost = (s32) (*((f32 (**)(f32)) 0x10193C))((skill->cost * func_001CA070(who, 1)) + 0.001f);
        } else {
            cost = skill->cost;
        }
        if (member->sp < cost) {
            return -1;
        }
        if (target != (-1)) {
            member->sp -= cost;
        }
    }
    return 0;
}

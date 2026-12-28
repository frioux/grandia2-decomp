#include "common.h"

typedef struct  {
    s8 condition;
    s8 weight[5];
} Pattern;
typedef struct  {
    u8 unk0[0x12];
    s16 mp;
    s16 sp;
    s8 range;
    u8 unk17[7];
    s8 kind;
    u8 unk1F[0xB];
    s8 move;
    u8 unk2B[0x11];
} Skill;
typedef struct  {
    u8 unk0[0xC4];
    Pattern patterns[4];
    Skill skills[5];
} Kind;
typedef struct  {
    s32 index;
    u8 unk4[0x54];
    s32 target;
    u8 unk5C[0x18];
    s32 skill;
    s32 move;
    s32 pattern;
    u8 unk80[0xA0];
    Kind *kind;
    u8 unk124[0x18];
    s32 mp;
    u8 unk140[4];
    s32 sp;
    u8 unk148[0x78];
    u32 ailments;
} Actor;
extern s32 D_00165640;
extern s32 D_00165B2C;
extern s32 D_00165B30;
extern Pattern *func_00156910(Actor *);
extern s32 func_00159610(Actor *, s32, s32);

void func_00156CA8(Actor *actor, s32 opening) {
    Pattern *pattern;
    Skill *skill;
    f32 roll;
    s32 total;
    s32 i;
    if (D_00165640 != 0x80) {
        return;
    }
    if (D_00165B2C < 4) {
        actor->pattern = D_00165B2C;
        pattern = &actor->kind->patterns[D_00165B2C];
    } else
        if (opening == 1) {
        actor->pattern = 3;
        pattern = &actor->kind->patterns[3];
        if (pattern->condition != 0xF) {
            actor->pattern = 0;
            pattern = &actor->kind->patterns[0];
        }
    } else {
        pattern = func_00156910(actor);
    }
    if (D_00165B30 < 5) {
        actor->skill = D_00165B30;
    } else {
        s8 *weight = pattern->weight;
        total = 0;
        roll = ((s32 (*)(void)) (*((s32 *) 0x101970)))() * 0.000030517578f;
        for (i = 4; i >= 0; i--) {
            total += *(weight++);
        }
        weight -= 5;
        for (i = 0; i < 5; i++, weight++) {
            roll -= ((f32) (*weight)) / total;
            if (((*weight) == 100) || (roll <= 0.0f)) {
                break;
            }
        }
        actor->skill = i;
    }
    skill = &actor->kind->skills[actor->skill];
    if ((((skill->mp > 0) && ((actor->mp < skill->mp) || (actor->ailments & 0x20))) || ((skill->sp > 0) && ((actor->sp < skill->sp) || (actor->ailments & 0x40)))) || (actor->skill >= 5)) {
        actor->skill = 0;
        skill = &actor->kind->skills[0];
    }
    actor->move = skill->move;
    if (actor->ailments & 8) {
        do {
            actor->target = func_00159610(actor, 2, 1);
        }
        while (actor->target == actor->index);
        return;
    }
    switch ((s8) skill->kind) {
        case 8:
        case 10:
        case 12:
            actor->target = actor->index;
            break;
        case 1:
        case 2:
        case 3:
        case 11:
            actor->target = func_00159610(actor, 1, skill->range);
            break;
        default:
            actor->target = func_00159610(actor, 0, skill->range);
            break;
    }
}

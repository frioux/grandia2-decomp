#include "common.h"
#include "btl_actor.h"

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
} LocalSkill;
typedef struct  {
    u8 unk0[0xC4];
    Pattern patterns[4];
    LocalSkill skills[5];
} Kind;
extern s32 btlPhase;
extern s32 dbgAiActionSet;
extern s32 dbgAiSkill;
extern Pattern *AiEnemySelectActionSet(Actor *);
extern s32 AiPickTarget(Actor *, s32, s32);

void AiEnemyChooseCommand(Actor *actor, s32 opening) {
    Pattern *pattern;
    LocalSkill *skill;
    f32 roll;
    s32 total;
    s32 i;
    if (btlPhase != 0x80) {
        return;
    }
    if (dbgAiActionSet < 4) {
        actor->level = dbgAiActionSet;
        pattern = &((Kind *)actor->data)->patterns[dbgAiActionSet];
    } else
        if (opening == 1) {
        actor->level = 3;
        pattern = &((Kind *)actor->data)->patterns[3];
        if (pattern->condition != 0xF) {
            actor->level = 0;
            pattern = &((Kind *)actor->data)->patterns[0];
        }
    } else {
        pattern = AiEnemySelectActionSet(actor);
    }
    if (dbgAiSkill < 5) {
        actor->skill = dbgAiSkill;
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
    skill = &((Kind *)actor->data)->skills[actor->skill];
    if ((((skill->mp > 0) && ((actor->points < skill->mp) || (actor->status & 0x20))) || ((skill->sp > 0) && ((actor->points2 < skill->sp) || (actor->status & 0x40)))) || (actor->skill >= 5)) {
        actor->skill = 0;
        skill = &((Kind *)actor->data)->skills[0];
    }
    actor->command = skill->move;
    if (actor->status & 8) {
        do {
            actor->target = AiPickTarget(actor, 2, 1);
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
            actor->target = AiPickTarget(actor, 1, skill->range);
            break;
        default:
            actor->target = AiPickTarget(actor, 0, skill->range);
            break;
    }
}

#include "common.h"

/* An actor as the choice of a move sees it. */
typedef struct {
    s32 index;
    u8 unk4[0x54];
    s32 target;
    u8 unk5C[8];
    u32 flags;
    u8 unk68[0x10];
    s32 move;
    s32 level;
    u8 unk80[0xA0];
    s32 *record;
    u8 unk124[0x18];
    s32 unk13C;
    u8 unk140[4];
    s32 unk144;
    u8 unk148[0x2C];
    s32 kind;
    u8 unk178[0x48];
    u32 status;
} Actor;

typedef struct {
    s8 move;
    s8 level;
    u8 unk2[2];
} Choice;

typedef struct {
    u8 unk0[0x14];
    s16 cost;
    s8 type;
    s8 usable;
    u8 unk18[2];
    s16 weight;
    u8 unk1C[0x50];
} Move;

extern Move *gPartyMoves;
extern Choice (*D_00161AFC)[6];
extern f32 D_00166028[];
extern void func_0011A2C8(void *object, s32 command);

s32 func_0015BB80(Actor *actor, s32 slot, s32 target) {
    Choice *choice = &D_00161AFC[*actor->record][slot];

    if (!(actor->status & 0x40) && choice->level > 0) {
        if (actor->unk144 >= (s32)(*(f32 (**)(f32))0x10193C)(gPartyMoves[choice->move].cost * D_00166028[actor->index] + 0.001f)) {
            actor->move = choice->move;
            actor->level = choice->level;
            actor->target = target;
            func_0011A2C8(actor, 0xA1);
            return 1;
        }
    }
    return 0;
}

typedef struct {
    u8 unk0[0x58];
    s32 target;
} Object;

extern s32 func_0015AB38();
extern s32 func_0015B658(void *object, s32 a);

s32 func_0015BC90(Object *object, s32 stronger) {
    s32 found = func_0015AB38();
    if (found == 0) {
        return 0;
    }
    if ((((stronger != 0) && (found >= 0x200)) && (func_0015B658(object, 1) != 0)) || (func_0015B658(object, 0) != 0)) {
        object->target = found & 0xF;
        func_0011A2C8(object, 0xA0);
        return 1;
    }
    return 0;
}

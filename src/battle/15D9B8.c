#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    s8 move;
    s8 level;
    u8 unk2[2];
} Choice;

typedef struct {
    Choice choices[2];
    Choice last;
    u8 unkC[0xC];
} Counter;

typedef struct {
    s32 index;
    u8 unk4[0x54];
    s32 target;
    u8 unk5C[0x1C];
    s32 move;
    s32 level;
    u8 unk80[0x48];
    s32 unkC8;
    u8 unkCC[0x54];
    s32 *record;
    u8 unk124[0x20];
    s32 unk144;
    u8 unk148[0x78];
    u32 status;
} Actor;

extern s32 D_001656D8[];
extern Counter *D_00161AFC;
extern s32 func_00159610(Actor *, s32, s32);
extern s32 func_0015BB80(Actor *, s32, s32);
extern s32 func_0015B810(Actor *, s32);
extern void func_0011A2C8(Actor *, s32);

void func_0015D9B8(Actor *actor) {
    f32 roll;

    actor->target = func_00159610(actor, 0, 1);
    actor->move = 0;
    if (D_001656D8[0] == 0x4B0) {
        roll = Random();
        if (roll < 0.5f) {
            func_0015BB80(actor, 2, actor->target);
        } else if (roll < 0.65f) {
            func_0015BB80(actor, 3, actor->target);
        } else if (roll < 0.8f) {
            func_0015BB80(actor, 4, actor->target);
        } else if (roll < 0.95f) {
            func_0015BB80(actor, 5, actor->target);
        }
        if (actor->move == 0) {
            actor->move = 0x65;
            actor->level = 1;
            actor->target = actor->index;
            func_0011A2C8(actor, 0xA1);
        }
        actor->unkC8 = 0;
        return;
    }
    roll = Random();
    if (roll < 0.45f) {
        func_0015BB80(actor, 5, actor->target);
        if (actor->move != 0) {
            return;
        }
        func_0015BB80(actor, 4, actor->target);
        if (actor->move != 0) {
            return;
        }
        func_0015BB80(actor, 3, actor->target);
        if (actor->move != 0) {
            return;
        }
    } else if (roll < 0.7f) {
        func_0015B810(actor, 0x1C);
        if (actor->move == 0) {
            func_0015B810(actor, 0x1A);
        }
        if (actor->move == 0) {
            func_0015B810(actor, 0x1B);
        }
        if (actor->move == 0) {
            func_0015B810(actor, 0x19);
        }
    } else if (roll < 0.95f) {
        func_0015B810(actor, 0x16);
        if (actor->move == 0) {
            func_0015B810(actor, 0x11);
        }
        if (actor->move == 0) {
            func_0015B810(actor, 0x17);
        }
        if (actor->move == 0) {
            func_0015B810(actor, 0x10);
        }
        if (actor->move == 0) {
            func_0015B810(actor, 0x15);
        }
    }
    if (actor->move != 0) {
        func_0011A2C8(actor, 0xA0);
        return;
    }
    func_0015B810(actor, 7);
    if (actor->move == 0) {
        func_0015B810(actor, 0x25);
    }
    if (actor->move == 0) {
        func_0015B810(actor, 6);
    }
    if (actor->move == 0) {
        func_0015B810(actor, 0x24);
    }
    if (actor->move == 0) {
        func_0015B810(actor, 5);
    }
    if (actor->move != 0) {
        func_0011A2C8(actor, 0xA0);
        return;
    }
    func_0015BB80(actor, 2, actor->target);
    if (actor->move != 0) {
        return;
    }
    func_0015BB80(actor, 1, actor->target);
    if (actor->move != 0) {
        return;
    }
    func_0015BB80(actor, 0, actor->target);
    if (actor->move != 0) {
        return;
    }
    func_0015B810(actor, 4);
    if (actor->move == 0) {
        func_0015B810(actor, 3);
    }
    if (actor->move == 0) {
        func_0015B810(actor, 2);
    }
    if (actor->move == 0) {
        func_0015B810(actor, 1);
    }
    if (actor->move != 0) {
        func_0011A2C8(actor, 0xA0);
        return;
    }
    if (Random() < 0.3f && !(actor->status & 0x40) && actor->unk144 > 0) {
        Choice *choice = &D_00161AFC[*actor->record].last;

        if (choice->level > 0) {
            actor->move = choice->move;
            actor->level = choice->level;
            func_0011A2C8(actor, 0xA1);
            return;
        }
    }
    actor->move = 0x65;
    actor->level = 1;
    actor->target = actor->index;
    func_0011A2C8(actor, 0xA1);
}

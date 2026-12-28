#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    s32 index;
    u8 pad4[0x54];
    s32 target;
    u8 pad5C[0xC4];
    s32 *record;
    u8 pad124[0x9C];
    u32 status;
    u8 pad1C4[0x24];
    s32 behaviour;
} Actor;

typedef struct {
    u8 unk0[0x23];
    u8 options;
} Flags;

extern Flags D_00164F50;
extern s32 D_001656D8[];
extern void func_0015D9B8(Actor *);
extern s32 func_00159610(Actor *, s32, s32);
extern void func_0011A2C8(Actor *, s32);
extern void func_0011A370(Actor *);
extern s32 func_0015A880(Actor *);
extern void func_0015C7E8(Actor *);
extern void func_0015D8A0(Actor *);
extern void func_0015D040(Actor *);
extern void func_0015CC80(Actor *);
extern void func_0015D2F0(Actor *);
extern void func_0015C728(Actor *);

void func_0015A8C0(Actor *actor) {
    s32 mode;
    s32 low;

    if (D_001656D8[0] > 0 && *actor->record == 3) {
        func_0015D9B8(actor);
        return;
    }
    if (actor->status & 8) {
        do {
            actor->target = func_00159610(actor, 2, 1);
        } while (actor->target == actor->index);
        if (Random() < 0.5f) {
            func_0011A2C8(actor, 0x85);
        } else {
            func_0011A2C8(actor, 0x86);
        }
        return;
    }
    if (!(D_00164F50.options & 0x10)) {
        func_0011A370(actor);
        func_0011A2C8(actor, 0x81);
        return;
    }
    low = D_00164F50.options & 0xF;
    if (low == 0) {
        if (actor->behaviour == 0) {
            func_0011A370(actor);
            func_0011A2C8(actor, 0x81);
            return;
        }
        mode = actor->behaviour;
    } else {
        mode = low;
    }
    if (mode == 7) {
        switch (*actor->record) {
        case 1:
            mode = func_0015A880(actor) != 0 ? 4 : 1;
            break;
        case 2:
            mode = 5;
            break;
        case 3:
            mode = 4;
            break;
        case 4:
            mode = func_0015A880(actor) != 0 ? 5 : 6;
            break;
        case 5:
            mode = func_0015A880(actor) != 0 ? 6 : 5;
            break;
        case 6:
            mode = func_0015A880(actor) != 0 ? 2 : 1;
            break;
        case 7:
            mode = func_0015A880(actor) != 0 ? 6 : 1;
            break;
        }
    }
    switch (mode) {
    case 2:
        func_0015C7E8(actor);
        break;
    case 3:
        func_0015D8A0(actor);
        break;
    case 4:
        func_0015D040(actor);
        break;
    case 5:
        func_0015CC80(actor);
        break;
    case 6:
        func_0015D2F0(actor);
        break;
    default:
        func_0015C728(actor);
        break;
    }
}

#include "common.h"

typedef struct {
    u8 pad0[0x32];
    u16 flags;
} Prop;

typedef struct {
    u8 pad0[0xC];
    void *model;
} Actor;

typedef struct {
    u8 pad0[0x24];
    void *model;
} Slot;

typedef struct {
    s16 attach;
    s16 kind;
    s16 owner;
    s16 bone;
    s16 prop;
} Attach;

typedef struct {
    u8 pad0[0x20];
    Attach args;
} Command;

extern Actor *func_001D51C8(s32);
extern Slot *func_0020D248(s32);
extern void *func_0020DD80(s32);
extern void func_0021E940(void *, s32, Prop *);
extern void func_0021E9D0(void *, s32, Prop *);

/* script: hangs a prop on a bone of a prop, a map actor or a party member,
   or takes it off */
void func_001F0520(Command *command) {
    Attach *args = &command->args;
    void *model;
    Prop *prop;

    switch (args->kind) {
    case 0:
        model = func_0020DD80(args->owner);
        if (model == 0) {
            return;
        }
        break;
    case 1: {
        Actor *actor = func_001D51C8(args->owner);

        if (actor == 0) {
            return;
        }
        model = actor->model;
        break;
    }
    case 2: {
        Slot *slot = func_0020D248(args->owner);

        if (slot == 0) {
            return;
        }
        model = slot->model;
        break;
    }
    default:
        return;
    }
    prop = func_0020DD80(args->prop);
    if (prop != 0) {
        switch (args->attach) {
        case 0:
            prop->flags |= 2;
            func_0021E940(model, args->bone, prop);
            break;
        case 1:
            prop->flags &= 0xFFFD;
            func_0021E9D0(model, args->bone, prop);
            break;
        }
    }
}

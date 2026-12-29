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

extern Actor *ChrTenantGet(s32);
extern Slot *PartyGetMemberById(s32);
extern void *FldObjGet(s32);
extern void PartTexAttach(void *, s32, Prop *);
extern void PartTexDetach(void *, s32, Prop *);

/* script: hangs a prop on a bone of a prop, a map actor or a party member,
   or takes it off */
void OccPartTexAttachForward(Command *command) {
    Attach *args = &command->args;
    void *model;
    Prop *prop;

    switch (args->kind) {
    case 0:
        model = FldObjGet(args->owner);
        if (model == 0) {
            return;
        }
        break;
    case 1: {
        Actor *actor = ChrTenantGet(args->owner);

        if (actor == 0) {
            return;
        }
        model = actor->model;
        break;
    }
    case 2: {
        Slot *slot = PartyGetMemberById(args->owner);

        if (slot == 0) {
            return;
        }
        model = slot->model;
        break;
    }
    default:
        return;
    }
    prop = FldObjGet(args->prop);
    if (prop != 0) {
        switch (args->attach) {
        case 0:
            prop->flags |= 2;
            PartTexAttach(model, args->bone, prop);
            break;
        case 1:
            prop->flags &= 0xFFFD;
            PartTexDetach(model, args->bone, prop);
            break;
        }
    }
}

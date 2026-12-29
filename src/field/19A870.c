/* The mask has to share a variable with the zero
 * stored in gPartyPickCount, or it is hoisted out of the loop. */
#include "common.h"
#include "field_partypick.h"

typedef struct {
    u8 pad0[8];
    u16 flags;
    u16 attr;
    FieldActorModel *model;
} Actor;

typedef struct {
    u8 pad0[4];
    s32 flags;
} Effect;


extern u8 gPartyPickSlots[];
extern s8 gPartyPickMotionsStarted;
extern s8 gPartyPickOpen;
extern u8 gPartyPickCount;

Actor *ChrTenantFindById(u8 index);
PartyPickConfig *FldCamConfigGet();
Effect *FldObjFindById(u8 index);
FieldActor *PartyGetMemberById(s32);
s32 ScriptFlagTestBit(s32, s32, s32);
void PartyPickReset(void);
void FldInputLockSet(s32, s32);

/* marks the members of the screen out, to be picked from */
void PartyPickOpen(PartyPickScreen *screen) {
    u32 i;
    s32 value;
    PartyPickConfig *party;

    gPartyPickOpen = 1;
    gPartyPickMotionsStarted = 0;
    value = 0;
    gPartyPickCount = value;
    party = FldCamConfigGet();
    screen->mode = ScriptFlagTestBit(0x1E, 1, 1);
    for (i = 0; i < 4; i++) {
        s32 who = screen->member[i];

        screen->model[i] = 0;
        if (who != 0xFF) {
            u8 *slot = gPartyPickSlots + who;

            if (screen->mode == 0) {
                Actor *actor = ChrTenantFindById(party->member[*slot].chr);

                if (actor != 0) {
                    Effect *effect;
                    u32 offset;

                    actor->attr &= 0xFFFE;
                    actor->flags |= 0x1043;
                    screen->model[i] = actor->model;
                    effect = FldObjFindById(((u8 *) party + (offset = *slot * 2))[0x41]);
                    if (effect != 0) {
                        value = ~8;
                        effect->flags &= value;
                    }
                }
            } else {
                FieldActor *object = PartyGetMemberById(who);

                if (object != 0) {
                    screen->model[i] = object->model;
                }
            }
            gPartyPickCount++;
        }
    }
    FldInputLockSet(0, 1);
}

static inline void ActorClearFlags(Actor *actor, s32 flags) {
    actor->flags &= ~flags;
}

/* Shows the members again, without the flags PartyPickOpen gave them. */
void PartyPickClose(PartyPickScreen *screen) {
    u32 i;
    PartyPickConfig *party = FldCamConfigGet();

    for (i = 0; i < 4; i++) {
        s32 who = screen->member[i];

        screen->model[i] = NULL;
        if (who != 0xFF && screen->mode == 0) {
            u8 *slot = gPartyPickSlots + who;
            Actor *actor = ChrTenantFindById(party->member[*slot].chr);

            if (actor != NULL) {
                Effect *effect;

                ActorClearFlags(actor, 1);
                ActorClearFlags(actor, 2);
                ActorClearFlags(actor, 0x40);
                actor->attr |= 1;
                effect = FldObjFindById(party->member[*slot].chr);
                if (effect != NULL) {
                    effect->flags |= 8;
                }
            }
        }
    }
    PartyPickReset();
    FldInputLockSet(1, 0);
}

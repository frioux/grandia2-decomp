/* The mask has to share a variable with the zero
 * stored in D_0023718F, or it is hoisted out of the loop. */
#include "common.h"

typedef struct {
    u8 index;
    u8 other;
} Pair;

typedef struct {
    u8 pad0[0x40];
    Pair member[4];
} Party;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u16 attr;
    void *pose;
} Actor;

typedef struct {
    u8 pad0[4];
    s32 flags;
} Effect;

typedef struct {
    u8 pad0[0x24];
    void *pose;
} Object;

typedef struct {
    s32 mode;
    s32 member[4];
    void *pose[4];
} Screen;

extern u8 D_00237128[];
extern s8 D_0023718C;
extern s8 D_0023718D;
extern u8 D_0023718F;

Actor *func_001D5238(u8 index);
Party *func_001FCDD8();
Effect *func_0020DDB8(u8 index);
Object *func_0020D248(s32);
s32 func_002075C0(s32, s32, s32);
void PartyPickReset(void);
void func_00207688(s32, s32);

void PartyPickOpen(Screen *screen) {
    u32 i;
    s32 value;
    Party *party;

    D_0023718D = 1;
    D_0023718C = 0;
    value = 0;
    D_0023718F = value;
    party = func_001FCDD8();
    screen->mode = func_002075C0(0x1E, 1, 1);
    for (i = 0; i < 4; i++) {
        s32 who = screen->member[i];

        screen->pose[i] = 0;
        if (who != 0xFF) {
            u8 *slot = D_00237128 + who;

            if (screen->mode == 0) {
                Actor *actor = func_001D5238(party->member[*slot].index);

                if (actor != 0) {
                    Effect *effect;
                    u32 offset;

                    actor->attr &= 0xFFFE;
                    actor->flags |= 0x1043;
                    screen->pose[i] = actor->pose;
                    effect = func_0020DDB8(((u8 *) party + (offset = *slot * 2))[0x41]);
                    if (effect != 0) {
                        value = ~8;
                        effect->flags &= value;
                    }
                }
            } else {
                Object *object = func_0020D248(who);

                if (object != 0) {
                    screen->pose[i] = object->pose;
                }
            }
            D_0023718F++;
        }
    }
    func_00207688(0, 1);
}

static inline void ActorClearFlags(Actor *actor, s32 flags) {
    actor->flags &= ~flags;
}

/* Shows the members again, without the flags PartyPickOpen gave them. */
void PartyPickClose(Screen *screen) {
    u32 i;
    Party *party = func_001FCDD8();

    for (i = 0; i < 4; i++) {
        s32 who = screen->member[i];

        screen->pose[i] = NULL;
        if (who != 0xFF && screen->mode == 0) {
            u8 *slot = D_00237128 + who;
            Actor *actor = func_001D5238(party->member[*slot].index);

            if (actor != NULL) {
                Effect *effect;

                ActorClearFlags(actor, 1);
                ActorClearFlags(actor, 2);
                ActorClearFlags(actor, 0x40);
                actor->attr |= 1;
                effect = func_0020DDB8(party->member[*slot].index);
                if (effect != NULL) {
                    effect->flags |= 8;
                }
            }
        }
    }
    PartyPickReset();
    func_00207688(1, 0);
}

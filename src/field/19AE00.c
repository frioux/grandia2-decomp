#include "common.h"

extern void MsgRequest(u16, s32);
extern u16 gPartyPickMessage;

void PartyPickRunMessage(void) {
    if (gPartyPickMessage != 0) {
        MsgRequest(gPartyPickMessage, 0);
        gPartyPickMessage = 0;
    }
}

typedef struct {
    u8 index;
    u8 other;
} Pair;

typedef struct {
    u8 pad0[0x40];
    Pair member[4];
} Party;

typedef struct {
    u8 pad0[0xC];
    void *pose;
} Actor;

typedef struct {
    s32 kind;
    s32 member[4];
} Screen;

extern u8 gPartyPickSlots[];
extern s8 gPartyPickMotionsStarted;

Actor *ChrTenantFindById(u8 index);
Party *FldCamConfigGet();
void *FldObjFindById(u8 index);
void PartyPickMotionA(s32 state, void *pose, void *effect);
void PartyPickMotionB(s32 state, void *pose, void *effect);
void PartyPickMotionC(s32 state, void *pose, void *effect);
void PartyPickMotionD(s32 state, void *pose, void *effect);
void PartyPickMotionE(s32 state, void *pose, void *effect);

/* Runs the motion of each of the four members on the screen. The first call
 * starts them over. */
void PartyPickAnimate(Screen *screen) {
    s32 state;
    s32 i;
    Party *party;

    if (gPartyPickMotionsStarted == 0) {
        state = 0;
        gPartyPickMotionsStarted++;
    } else {
        state = 1;
    }
    party = FldCamConfigGet();
    for (i = 0; i < 4; i++) {
        s32 who = screen->member[i];
        u8 *slot = gPartyPickSlots + who;
        Actor *actor = ChrTenantFindById(party->member[*slot].index);

        if (actor != 0) {
            void *pose = actor->pose;
            void *effect = FldObjFindById(party->member[*slot].other);

            if (pose != 0 && effect != 0) {
                switch (who) {
                case 1:
                    PartyPickMotionA(state, pose, effect);
                    break;
                case 2:
                    PartyPickMotionB(state, pose, effect);
                    break;
                case 4:
                    PartyPickMotionC(state, pose, effect);
                    break;
                case 5:
                    PartyPickMotionD(state, pose, effect);
                    break;
                case 6:
                    PartyPickMotionE(state, pose, effect);
                    break;
                }
            }
        }
    }
}

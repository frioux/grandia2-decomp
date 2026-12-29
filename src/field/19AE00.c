#include "common.h"
#include "field_partypick.h"

extern void MsgRequest(u16, s32);
extern u16 gPartyPickMessage;

void PartyPickRunMessage(void) {
    if (gPartyPickMessage != 0) {
        MsgRequest(gPartyPickMessage, 0);
        gPartyPickMessage = 0;
    }
}

typedef struct {
    u8 pad0[0xC];
    FieldActorModel *model;
} Actor;

extern u8 gPartyPickSlots[];
extern s8 gPartyPickMotionsStarted;

Actor *ChrTenantFindById(u8 index);
PartyPickConfig *FldCamConfigGet();
void *FldObjFindById(u8 index);
void PartyPickMotionA(s32 state, void *pose, void *effect);
void PartyPickMotionB(s32 state, void *pose, void *effect);
void PartyPickMotionC(s32 state, void *pose, void *effect);
void PartyPickMotionD(s32 state, void *pose, void *effect);
void PartyPickMotionE(s32 state, void *pose, void *effect);

/* Runs the motion of each of the four members on the screen. The first call
 * starts them over. */
void PartyPickAnimate(PartyPickScreen *screen) {
    s32 state;
    s32 i;
    PartyPickConfig *party;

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
        Actor *actor = ChrTenantFindById(party->member[*slot].chr);

        if (actor != 0) {
            FieldActorModel *pose = actor->model;
            void *effect = FldObjFindById(party->member[*slot].obj);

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

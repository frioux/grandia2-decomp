#include "common.h"

extern void MsgRequest(u16, s32);
extern u16 D_00237190;

void func_0019AE00(void) {
    if (D_00237190 != 0) {
        MsgRequest(D_00237190, 0);
        D_00237190 = 0;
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

extern u8 D_00237128[];
extern s8 D_0023718C;

Actor *ChrTenantFindById(u8 index);
Party *func_001FCDD8();
void *func_0020DDB8(u8 index);
void func_0019B038(s32 state, void *pose, void *effect);
void func_0019B2A0(s32 state, void *pose, void *effect);
void func_0019B540(s32 state, void *pose, void *effect);
void func_0019B7E8(s32 state, void *pose, void *effect);
void func_0019B988(s32 state, void *pose, void *effect);

/* Runs the motion of each of the four members on the screen. The first call
 * starts them over. */
void func_0019AE38(Screen *screen) {
    s32 state;
    s32 i;
    Party *party;

    if (D_0023718C == 0) {
        state = 0;
        D_0023718C++;
    } else {
        state = 1;
    }
    party = func_001FCDD8();
    for (i = 0; i < 4; i++) {
        s32 who = screen->member[i];
        u8 *slot = D_00237128 + who;
        Actor *actor = ChrTenantFindById(party->member[*slot].index);

        if (actor != 0) {
            void *pose = actor->pose;
            void *effect = func_0020DDB8(party->member[*slot].other);

            if (pose != 0 && effect != 0) {
                switch (who) {
                case 1:
                    func_0019B038(state, pose, effect);
                    break;
                case 2:
                    func_0019B2A0(state, pose, effect);
                    break;
                case 4:
                    func_0019B540(state, pose, effect);
                    break;
                case 5:
                    func_0019B7E8(state, pose, effect);
                    break;
                case 6:
                    func_0019B988(state, pose, effect);
                    break;
                }
            }
        }
    }
}

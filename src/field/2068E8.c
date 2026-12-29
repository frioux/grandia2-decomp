#include "common.h"

typedef struct  {
    u8 pad0[0x524];
    u8 members;
} Save;
extern s8 D_002396D8;
extern s8 D_002396F1;
extern s8 gDebugEnabled;
extern s8 D_00239800;
extern s8 gPerfShow;
extern Save *gSaveData;
extern s32 gFieldProgramArg;
extern s8 gFieldIniPartyMembers[];
extern void FieldMonsterContactSet(s32);
extern void FieldIniRead(void);
extern void EvtSystemFlagSet(s32, s32, s32);
extern void ProfileSetOn(volatile unsigned short);

void FieldIniApply(void) {
    s32 i;
    gFieldIniPartyMembers[0] = 1;
    gFieldIniPartyMembers[1] = 2;
    gFieldIniPartyMembers[2] = 4;
    gFieldIniPartyMembers[3] = 6;
    for (i = 4; i < 10; i++) {
        gFieldIniPartyMembers[i] = 4;
    }
    FieldIniRead();
    if (D_002396D8 == 0) {
        D_00239800 = 0;
        gPerfShow = 0;
        D_002396F1 = 1;
        gDebugEnabled = 0;
        ProfileSetOn(0);
    }
    if (gFieldProgramArg & 0x10) {
        gDebugEnabled = 0;
    }
    EvtSystemFlagSet(0x19, 6, D_002396D8);
    EvtSystemFlagSet(0x19, 7, gDebugEnabled);
    if (!(gFieldProgramArg & 1)) {
        if (gFieldProgramArg & 0x10) {
            gSaveData->members = 0;
        } else {
            FieldMonsterContactSet(D_002396F1);
            for (i = 0; i < 4; i++) {
                s32 bit = 1 << (8 - gFieldIniPartyMembers[i]);
                gSaveData->members |= bit;
            }
        }
    }
}

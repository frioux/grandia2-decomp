// score 1715: 12 bytes short; the disc keeps one more address in a saved register and picks the next program with movn
#include "common.h"

typedef struct {
    s32 id;
    s32 count;
    u8 pad08[0x18];
} BattleGroup;

/* what the field hands the battle overlay: FieldBattleParamsFill fills it */
typedef struct {
    u8 pad00[0x34];
    s32 groupCount;
    BattleGroup groups[4];
    u8 padB8[0x128];
    s32 result;
    u8 pad1E4[0x3C];
    void *files;
} BattleParams;

typedef struct {
    s16 id;
    u8 pad2[2];
    u8 left;
    u8 pad5[3];
    s32 actor;
    u8 padC[4];
} MonsterEntry;

typedef struct {
    u8 pad0[8];
    s16 flag;
    u8 padA[0xA];
    MonsterEntry entries[4];
} MonsterGroup;

/* the field's record of the monsters that were met */
typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    s32 enemy;
    u8 pad10[0x3C];
    MonsterGroup *group;
} Encounter;

typedef struct {
    u8 pad0[0x10];
    s32 battles;
    s32 wins;
} SaveData;

extern void SndSetVolume(s32, s32, s32);
extern s32 SndAlloc(s16);
extern void SndPlay(s32, s32);
extern void SndFree(s32);
extern void EvtScnrFlagSet(u16, s32);
extern s32 EvtScnrFlagGet(s32);
extern void func_0019CB00(s32);
extern void func_0019DB18(void);
extern s32 func_0019DB70(void);
extern s32 func_0019E450(void);
extern void func_0019E6F8(void);
extern void func_001A15B8(void);
extern void func_001A1E50(s32);
extern void func_001A2980(s32);
extern void FldMoveCmdGlobalAdd12(s32, f32);
extern void FldMoveCmdGlobalAdd22(s32, s32);
extern void func_001F8B00(void);
extern void func_001FADD8(void);
extern void func_001FB120(void);
extern void FieldBattleRun(void);
extern void FieldBattleLoadTick(void);
extern s32 FieldBattleTransitionTick(void);
extern void func_001FF118(void);
extern void func_001FF168(void);
extern s32 func_001FF1C0(void);
extern void FieldSetState(s32);
extern s32 func_002075C0(s32, s32, s32);
extern void func_00207618(s32, s32, s32);
extern void func_0020D2D8(void);
extern void func_0020D320(void);
extern void func_00213330(void);
extern void func_0021F540(void);
extern s32 func_0021FC10(void);
extern void func_002220E8(void);
extern void func_00233A28(void);
extern void func_00234790(void);
extern void func_002347F0(void);
extern s32 D_00237234;
extern s8 D_00238D56;
extern BattleParams *gBattleParams;
extern Encounter *gBattleEncounter;
extern s32 D_0023944C;
extern u32 D_00239450;
extern s32 D_00239454;
extern s8 gFieldExit;
extern s8 gFieldNextProgram;
extern void *D_0023A238;
extern s32 D_0023A350;
extern SaveData *D_0023A358;
extern s32 D_002471E8;
extern s32 D_002471EC;
extern s32 D_002471F0;
extern s32 D_002471F4;
extern s32 D_002471F8;
extern s32 D_002471FC;

/* state 3: a battle, from the fade out of the field to the fade back in */
void FieldStateBattle(void) {
    s32 i;

    switch (D_00239450) {
    case 0:
        func_0019E6F8();
        SndSetVolume(func_0019E450(), 0, 10);
        D_0023944C = 0;
        func_00207618(0x1A, 7, 1);
        func_001FB120();
        (*(void (**)(s32 *, s32 *)) 0x1017B8)(&D_002471E8, &D_002471EC);
        func_0021F540();
        if (++D_0023A358->battles > 9999998) {
            D_0023A358->battles = 9999999;
        }
        func_001A1E50(6);
        func_001FF168();
        func_001FF118();
        func_0020D2D8();
        (*(void (**)(s32 *, s32 *)) 0x1017B8)(&D_002471E8, &D_002471EC);
        D_0023A238 = (*(void *(**)(s32)) 0x1017A8)(0x200000);
        (*(void (**)(s32 *, s32 *)) 0x1017B8)(&D_002471E8, &D_002471EC);
        if (D_002471E8 != D_002471EC) {
            func_001FADD8();
        }
        D_00239450 = 1;
        D_00239454 = 0;
    case 1:
        if (D_00239454 == 1 && func_002075C0(0x1F, 5, 0) != 0) {
            D_002471FC = SndAlloc(0xF);
            SndPlay(D_002471FC, 0xF);
        }
        if (FieldBattleTransitionTick() != 0) {
            D_00239454 = 0;
            D_00239450++;
        }
        FieldBattleLoadTick();
        D_002471F8 = 30;
        D_00239454++;
        break;
    case 2:
        FieldBattleLoadTick();
        if (D_002471F8 == 30) {
            D_002471F8 = 29;
            SndSetVolume(D_002471FC, 0, 0xB4);
        }
        if (D_0023944C != 3) {
            break;
        }
        if (--D_002471F8 > 0) {
            break;
        }
        SndFree(func_0019E450());
        D_00238D56 = 0;
        gBattleParams->files = D_0023A238;
        D_0023944C = 0;
        D_00239454 = 0;
        D_00239450++;
    case 3:
        func_00234790();
        func_00233A28();
        (*(void (**)(s32 *, s32 *)) 0x1017B8)(&D_002471F0, &D_002471F4);
        {
            s32 changed = 0;

            if (D_002471F0 != D_002471E8) {
                changed = 1;
            }
            if (D_002471F4 != D_002471EC) {
                changed++;
            }
            if (changed != 0) {
                func_001FADD8();
            }
        }
        (*(void (**)(s32)) 0x100A3C)(0);
        FieldBattleRun();
        func_00213330();
        func_0019CB00(D_00237234);
        func_002347F0();
        func_001F8B00();
        D_0023A238 = 0;
        {
            s32 result = gBattleParams->result;

            switch (result) {
            case 0:
                break;
            case 1:
            case 2:
                gFieldExit = 1;
                gFieldNextProgram = 3;
                for (i = 9; i >= 0; i--) {
                    (*(void (**)(void)) 0x103E04)();
                }
                return;
            }
        }
        if (EvtScnrFlagGet(0x8F0) != 1 && EvtScnrFlagGet(0x8DF) != 1) {
            FldMoveCmdGlobalAdd22(0, 0x3C);
            FldMoveCmdGlobalAdd22(1, 0x3C);
            FldMoveCmdGlobalAdd22(2, 0x3C);
            FldMoveCmdGlobalAdd22(3, 0x3C);
            FldMoveCmdGlobalAdd12(0x1E, 0.0f);
        }
        func_002220E8();
        func_00207618(0x1A, 7, 2);
        D_00239450++;
        break;
    case 4: {
        s32 enemy;
        MonsterGroup *group;

        i = 0;
        (*(void (**)(s32, s32)) 0x103E20)(0xF, 6);
        func_0019DB18();
        func_00233A28();
        func_001A15B8();
        func_001A2980(0);
        (*(void (**)(s32)) 0x1003A4)(D_0023A350);
        enemy = 0;
        group = gBattleEncounter->group;
        D_00239454 = 0;
        for (; i < gBattleParams->groupCount; i++) {
            if (group->entries[i].actor != 0 && gBattleParams->groups[i].count > 0) {
                enemy = group->entries[i].actor;
                break;
            }
        }
        if (enemy == 0) {
            gBattleEncounter->flags &= ~1;
        } else {
            gBattleEncounter->enemy = enemy;
        }
        for (i = 0; i < gBattleParams->groupCount; i++) {
            if (group->entries[i].actor != 0) {
                s32 count = gBattleParams->groups[i].count;

                group->entries[i].left = count;
                D_00239454 += count;

            }
        }
        if (D_00239454 == 0) {
            gBattleEncounter->flags &= ~3;
            if (group->flag != 0) {
                EvtScnrFlagSet(group->flag <= 1000 ? (u16) group->flag + 0xF80 : (u16) group->flag + 0x618, 1);
            }
        } else {
            if (++D_0023A358->wins > 9999998) {
                D_0023A358->wins = 9999999;
            }
        }
        D_00239450++;
    }
    case 5:
        if (func_001FF1C0() == 0) {
            break;
        }
        D_00239450++;
    case 6:
        if (func_0021FC10() == 0) {
            break;
        }
        D_00239450++;
    case 7:
        func_0020D320();
        D_00239450++;
    case 8:
        if (func_0019DB70() != 0) {
            D_00239450 = 0;
            func_00207618(0x1A, 7, 0);
            FieldSetState(2);
        }
        break;
    }
}

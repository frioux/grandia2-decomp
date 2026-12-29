/* score 21336 - compiling draft, structure and types not yet matched */
#pragma nosched
#include "common.h"
#include "slots.h"

extern u16 *gSaveMapNumber;
extern s32 camField;
extern void *gSaveData;
extern s8 gDebugEnabled;
extern s16 D_0023982C;
extern u8 * gMembers;
extern u8 * gSkillBookTable;
extern u8 * gSetSkillBookTable;
extern u8 * gMemberSkillTable;
extern s32 gFieldProgramArg;
extern s32 FieldMapRequest();
extern s32 EvtScnrFlagGet();

void SaveGameApply(u8 *arg0) {
    u8 *sp10;
    u8 *sp14;
    u8 *sp18;
    u8 *sp1C;
    u8 *sp20;
    u8 *sp24;
    u8 *sp28;
    u8 *sp2C;
    u8 *sp30;
    u8 *sp34;
    s32 *temp_t0;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 temp_v1_5;
    s32 var_a0_4;
    s32 var_t0;
    s32 var_t0_2;
    s32 var_t0_3;
    s32 var_t0_4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s64 *var_v1;
    u16 temp_a3;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *var_a0_3;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *temp_a2;
    u8 *temp_a3_2;
    u8 *temp_a3_3;
    u8 *temp_v1;
    u8 *temp_v1_3;
    u8 *temp_v1_4;
    u8 *temp_v1_6;
    u8 *var_a0;
    u8 *var_a0_2;
    u8 *var_a1;
    u8 *var_fp;
    u8 *var_s1;
    u8 *var_s2;
    u8 *var_s3;
    u8 *var_s4;
    u8 *var_s5;
    u8 *var_s6;
    u8 *var_s7;
    u8 *var_t7;
    u8 *var_v1_2;

    temp_v0 = (*(s32 *)((u8 *)(arg0) + 0x10));
    (*(s32 *)((u8 *)(gSaveData) + 0)) = temp_v0;
    if (temp_v0 > 0x066FF2E2) {
        (*(s32 *)((u8 *)(gSaveData) + 0)) = 0x066FF2E2;
    }
    (*(s32 *)((u8 *)(gSaveData) + 4)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x40));
    temp_a3 = (*(u16 *)((u8 *)(arg0) + 0x5C));
    (*(s32 *)((u8 *)(gSaveData) + 8)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x44));
    temp_t0 = *(s32 **)0x10400C;
    (*(s32 *)((u8 *)(gSaveData) + 0xC)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x48));
    D_0023982C = (s16) (*(u16 *)((u8 *)(arg0) + 0x34));
    (*(s32 *)((u8 *)(gSaveData) + 0x10)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x4C));
    (*(s32 *)((u8 *)(gSaveData) + 0x14)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x50));
    (*(u16 *)((u8 *)(gSaveData) + 0x20)) = temp_a3;
    (*(s32 *)((u8 *)(gSaveData) + 0x18)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x54));
    (*(s32 *)((u8 *)(gSaveData) + 0x1C)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x58));
    *temp_t0 = (*temp_t0 & ~1) | ((temp_a3 & 2) != 0);
    (*(s32 *)((u8 *)(&camField) + 0x54)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x6C));
    (*(s32 *)((u8 *)(&camField) + 0x58)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x70));
    (*(s32 *)((u8 *)(&camField) + 0x1C)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x74));
    (*(s32 *)((u8 *)(gSaveData) + 0x660)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x78));
    (*(s32 *)((u8 *)(gSaveData) + 0x664)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x7C));
    (*(u8 *)((u8 *)(gSaveData) + 0x23)) = (u8) (*(u8 *)((u8 *)(arg0) + 0x82));
    if ((*(s8 *)((u8 *)(arg0) + 0x37C)) == 0) {
        sp30 = gSaveData + 0x634;
        var_t0 = 0;
        sp20 = arg0 + 0xE44;
        var_t7 = gSaveData + 0x24;
        sp34 = gSaveData + 0x63C;
        var_a1 = arg0 + 0x834;
        sp28 = arg0 + 0xE4C;
        var_s3 = gSaveData + 0x424;
        sp14 = gSaveData + 0x564;
        var_s1 = arg0 + 0xC34;
        sp1C = gSaveData + 0x574;
        var_s5 = gSaveData + 0x524;
        sp24 = gSaveData + 0x614;
        var_s2 = arg0 + 0xD34;
        sp18 = arg0 + 0xE24;
        var_s7 = gSaveData + 0x544;
        sp10 = gSaveData + 0x64C;
        var_s4 = arg0 + 0xD54;
        sp2C = arg0 + 0xE5C;
        var_s6 = arg0 + 0xD74;
        var_fp = arg0 + 0xD84;
        var_v0 = 0 * 0x6C;
        do {
            temp_a3_2 = arg0 + var_v0;
            var_a2 = &gMembers[var_v0];
            var_a0 = temp_a3_2 + 0x88;
            temp_v1 = temp_a3_2 + 0xE8;
            if (((s32) var_a0 | (s32) var_a2) & 7) {
                var_v0_2 = var_t0 + 1;
                do {
                    (*(s64 *)((u8 *)(var_a2) + 0)) = (s64) (*(s64 *)((u8 *)(var_a0) + 0));
                    (*(s64 *)((u8 *)(var_a2) + 8)) = (s64) (*(s64 *)((u8 *)(var_a0) + 8));
                    (*(s64 *)((u8 *)(var_a2) + 0x10)) = (s64) (*(s64 *)((u8 *)(var_a0) + 0x10));
                    (*(s64 *)((u8 *)(var_a2) + 0x18)) = (s64) (*(s64 *)((u8 *)(var_a0) + 0x18));
                    var_a0 += 0x20;
                    var_a2 += 0x20;
                } while (var_a0 != temp_v1);
            } else {
                var_v0_2 = var_t0 + 1;
                do {
                    (*(s64 *)((u8 *)(var_a2) + 0)) = (s64) (*(s64 *)((u8 *)(var_a0) + 0));
                    (*(s64 *)((u8 *)(var_a2) + 8)) = (s64) (*(s64 *)((u8 *)(var_a0) + 8));
                    (*(s64 *)((u8 *)(var_a2) + 0x10)) = (s64) (*(s64 *)((u8 *)(var_a0) + 0x10));
                    (*(s64 *)((u8 *)(var_a2) + 0x18)) = (s64) (*(s64 *)((u8 *)(var_a0) + 0x18));
                    var_a0 += 0x20;
                    var_a2 += 0x20;
                } while (var_a0 != temp_v1);
            }
            temp_v1_2 = var_t0 * 0x18;
            (*(s64 *)((u8 *)(var_a2) + 0)) = (s64) (*(s64 *)((u8 *)(var_a0) + 0));
            (*(s32 *)((u8 *)(var_a2) + 8)) = (s32) (*(s32 *)((u8 *)(var_a0) + 8));
            var_t0 = var_v0_2;
            temp_v0_2 = &gMemberSkillTable[temp_v1_2];
            temp_v1_3 = arg0 + temp_v1_2;
            (*(s64 *)((u8 *)(temp_v0_2) + 0)) = (s64) (*(s64 *)((u8 *)(temp_v1_3) + 0x37C));
            (*(s64 *)((u8 *)(temp_v0_2) + 8)) = (s64) (*(s64 *)((u8 *)(temp_v1_3) + 0x384));
            (*(s64 *)((u8 *)(temp_v0_2) + 0x10)) = (s64) (*(s64 *)((u8 *)(temp_v1_3) + 0x38C));
            var_v0 = var_t0 * 0x6C;
        } while (var_t0 < 7);
    } else {
        sp14 = gSaveData + 0x564;
        var_t0_2 = 0;
        sp1C = gSaveData + 0x574;
        var_t7 = gSaveData + 0x24;
        sp24 = gSaveData + 0x614;
        var_a1 = arg0 + 0x834;
        sp18 = arg0 + 0xE24;
        var_s3 = gSaveData + 0x424;
        sp30 = gSaveData + 0x634;
        var_s1 = arg0 + 0xC34;
        sp20 = arg0 + 0xE44;
        var_s5 = gSaveData + 0x524;
        sp34 = gSaveData + 0x63C;
        var_s2 = arg0 + 0xD34;
        sp28 = arg0 + 0xE4C;
        var_s7 = gSaveData + 0x544;
        sp10 = gSaveData + 0x64C;
        var_s4 = arg0 + 0xD54;
        sp2C = arg0 + 0xE5C;
        var_s6 = arg0 + 0xD74;
        var_fp = arg0 + 0xD84;
        var_v0_3 = 0 * 0x6C;
        do {
            temp_a3_3 = arg0 + var_v0_3;
            var_a2_2 = &gMembers[var_v0_3];
            var_a0_2 = temp_a3_3 + 0x88;
            temp_v1_4 = temp_a3_3 + 0xE8;
            if (((s32) var_a0_2 | (s32) var_a2_2) & 7) {
                var_v0_4 = var_t0_2 + 1;
                do {
                    (*(s64 *)((u8 *)(var_a2_2) + 0)) = (s64) (*(s64 *)((u8 *)(var_a0_2) + 0));
                    (*(s64 *)((u8 *)(var_a2_2) + 8)) = (s64) (*(s64 *)((u8 *)(var_a0_2) + 8));
                    (*(s64 *)((u8 *)(var_a2_2) + 0x10)) = (s64) (*(s64 *)((u8 *)(var_a0_2) + 0x10));
                    (*(s64 *)((u8 *)(var_a2_2) + 0x18)) = (s64) (*(s64 *)((u8 *)(var_a0_2) + 0x18));
                    var_a0_2 += 0x20;
                    var_a2_2 += 0x20;
                } while (var_a0_2 != temp_v1_4);
            } else {
                var_v0_4 = var_t0_2 + 1;
                do {
                    (*(s64 *)((u8 *)(var_a2_2) + 0)) = (s64) (*(s64 *)((u8 *)(var_a0_2) + 0));
                    (*(s64 *)((u8 *)(var_a2_2) + 8)) = (s64) (*(s64 *)((u8 *)(var_a0_2) + 8));
                    (*(s64 *)((u8 *)(var_a2_2) + 0x10)) = (s64) (*(s64 *)((u8 *)(var_a0_2) + 0x10));
                    (*(s64 *)((u8 *)(var_a2_2) + 0x18)) = (s64) (*(s64 *)((u8 *)(var_a0_2) + 0x18));
                    var_a0_2 += 0x20;
                    var_a2_2 += 0x20;
                } while (var_a0_2 != temp_v1_4);
            }
            temp_v1_5 = var_t0_2 * 0x18;
            (*(s64 *)((u8 *)(var_a2_2) + 0)) = (s64) (*(s64 *)((u8 *)(var_a0_2) + 0));
            (*(s32 *)((u8 *)(var_a2_2) + 8)) = (s32) (*(s32 *)((u8 *)(var_a0_2) + 8));
            var_t0_2 = var_v0_4;
            temp_v0_3 = &gMemberSkillTable[temp_v1_5];
            temp_v1_6 = arg0 + temp_v1_5;
            (*(s64 *)((u8 *)(temp_v0_3) + 0x18)) = (s64) (*(s64 *)((u8 *)(temp_v1_6) + 0x37C));
            (*(s64 *)((u8 *)(temp_v0_3) + 0x20)) = (s64) (*(s64 *)((u8 *)(temp_v1_6) + 0x384));
            (*(s64 *)((u8 *)(temp_v0_3) + 0x28)) = (s64) (*(s64 *)((u8 *)(temp_v1_6) + 0x38C));
            var_v0_3 = var_t0_2 * 0x6C;
        } while (var_t0_2 < 7);
    }
    var_t0_3 = 0;
    var_v0_5 = 0 * 0x48;
    do {
        temp_a2 = arg0 + var_v0_5;
        var_a0_3 = &gSkillBookTable[var_v0_5];
        var_v1 = temp_a2 + 0x424;
        if (((s32) var_v1 | (s32) var_a0_3) & 7) {
            do {
                (*(s64 *)((u8 *)(var_a0_3) + 0)) = (s64) (*(s64 *)((u8 *)(var_v1) + 0));
                (*(s64 *)((u8 *)(var_a0_3) + 8)) = (s64) (*(s64 *)((u8 *)(var_v1) + 8));
                (*(s64 *)((u8 *)(var_a0_3) + 0x10)) = (s64) (*(s64 *)((u8 *)(var_v1) + 0x10));
                (*(s64 *)((u8 *)(var_a0_3) + 0x18)) = (s64) (*(s64 *)((u8 *)(var_v1) + 0x18));
                var_v1 += 0x20;
                var_a0_3 += 0x20;
            } while (var_v1 != (temp_a2 + 0x464));
        } else {
            do {
                (*(s64 *)((u8 *)(var_a0_3) + 0)) = (s64) (*(s64 *)((u8 *)(var_v1) + 0));
                (*(s64 *)((u8 *)(var_a0_3) + 8)) = (s64) (*(s64 *)((u8 *)(var_v1) + 8));
                (*(s64 *)((u8 *)(var_a0_3) + 0x10)) = (s64) (*(s64 *)((u8 *)(var_v1) + 0x10));
                (*(s64 *)((u8 *)(var_a0_3) + 0x18)) = (s64) (*(s64 *)((u8 *)(var_v1) + 0x18));
                var_v1 += 0x20;
                var_a0_3 += 0x20;
            } while (var_v1 != (temp_a2 + 0x464));
        }
        var_t0_3 += 1;
        *var_a0_3 = (s64) *var_v1;
        var_v0_5 = var_t0_3 * 0x48;
    } while (var_t0_3 < 0xB);
    var_v1_2 = arg0 + 0x73C;
    var_a0_4 = 0;
    var_t0_4 = 9;
    do {
        var_t0_4 -= 1;
        temp_v0_4 = &gSetSkillBookTable[var_a0_4];
        (*(s64 *)((u8 *)(temp_v0_4) + 0)) = (s64) (*(s64 *)((u8 *)(var_v1_2) + 0));
        (*(s64 *)((u8 *)(temp_v0_4) + 8)) = (s64) (*(s64 *)((u8 *)(var_v1_2) + 8));
        var_a0_4 += 0x18;
        (*(s64 *)((u8 *)(temp_v0_4) + 0x10)) = (s64) (*(s64 *)((u8 *)(var_v1_2) + 0x10));
        var_v1_2 += 0x18;
    } while (var_t0_4 >= 0);
    (*(u8 *)((u8 *)(gSaveData) + 0x668)) = (u8) (*(u8 *)((u8 *)(arg0) + 0xE70));
    (*(f32 *)((u8 *)(gSaveData) + 0x65C)) = (f32) (*(f32 *)((u8 *)(arg0) + 0xE6C));
    (*(s32 (**)())memcpySlot)(var_t7, var_a1, 0x400, 0x48);
    (*(s32 (**)())memcpySlot)(var_s3, var_s1, 0x100);
    (*(s32 (**)())memcpySlot)(var_s5, var_s2, 0x20);
    (*(s32 (**)())memcpySlot)(var_s7, var_s4, 0x20);
    (*(s32 (**)())memcpySlot)(sp14, var_s6, 0x10);
    (*(s32 (**)())memcpySlot)(sp1C, var_fp, 0xA0);
    (*(s32 (**)())memcpySlot)(sp24, sp18, 0x20);
    (*(s32 (**)())memcpySlot)(sp30, sp20, 8);
    (*(s32 (**)())memcpySlot)(sp34, sp28, 0x10);
    (*(s32 (**)())memcpySlot)(sp10, sp2C, 0x10);
    if (!(gFieldProgramArg & 1)) {
        FieldMapRequest((s32) *gSaveMapNumber, -1);
    }
    gDebugEnabled = EvtScnrFlagGet(0x8C8);
}

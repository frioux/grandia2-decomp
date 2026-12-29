/* score 16747 - compiling draft of the save data builder, not yet matched */
#include "common.h"
#include "slots.h"

extern void MsgTextCopy();
extern void EvtScnrFlagSet();
extern s32 PlayTimeSessionSeconds();
extern void *PartyLeaderGetPosition();
extern s32 gMsgChannels;
extern u16 *gSaveMapNumber;
extern u8 gDebugEnabled;
extern s32 camField;
extern void *gSaveData;
extern s32 gMembers;
extern s32 gSkillBookTable;
extern s32 gSetSkillBookTable;
extern s32 gMemberSkillTable;
extern s32 gSaveGameName;
extern u16 gFieldMap;

void SaveGameBuild(u8 *arg0) {
    s32 sp40;
    u8 *sp44;
    s32 sp48;
    u8 *sp4C;
    s32 sp50;
    u8 *sp54;
    u8 *sp58;
    s32 sp5C;
    u8 *sp60;
    u8 *sp64;
    s32 sp68;
    u8 *sp6C;
    s32 sp70;
    u8 *sp74;
    s32 temp_a1;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s64 *var_a0_2;
    s8 *temp_v1;
    u32 var_a2;
    u32 var_a2_2;
    u32 var_a2_3;
    u32 var_a2_4;
    u32 var_a2_5;
    u32 var_a3;
    u8 *temp_a0;
    u8 *temp_a1_2;
    u8 temp_v1_2;
    u8 *temp_fp;
    u8 *temp_s2;
    u8 *temp_s5;
    u8 *temp_v0;
    u8 *temp_v0_3;
    u8 *temp_v0_6;
    u8 *temp_v1_5;
    u8 *var_a0;
    u8 *var_a0_3;

    temp_s2 = gSaveData;
    sp58 = temp_s2 + 0x524;
    sp64 = temp_s2 + 0x544;
    sp44 = temp_s2 + 0x564;
    temp_a1 = arg0 + 0xE74;
    temp_fp = temp_s2 + 0x424;
    temp_s5 = temp_s2 + 0x24;
    sp40 = arg0 + 0xE5C;
    var_a2 = 0;
    sp4C = temp_s2 + 0x574;
    sp54 = temp_s2 + 0x614;
    sp60 = temp_s2 + 0x634;
    sp6C = temp_s2 + 0x63C;
    sp74 = temp_s2 + 0x64C;
    sp48 = arg0 + 0xD74;
    sp50 = arg0 + 0xD84;
    sp5C = arg0 + 0xE24;
    sp68 = arg0 + 0xE44;
    sp70 = arg0 + 0xE4C;
    do {
        temp_v1 = arg0 + var_a2;
        var_a2 += 1;
        *temp_v1 = 0;
    } while (var_a2 < 0xE84U);
    var_a2_2 = 0;
    do {
        temp_a0 = arg0 + var_a2_2;
        temp_v1_2 = *(var_a2_2 + &gSaveGameName);
        temp_a1_2 = temp_a1 + var_a2_2;
        var_a2_2 += 1;
        *temp_a0 = temp_v1_2;
        *temp_a1_2 = temp_v1_2;
    } while (var_a2_2 < 0xEU);
    (*(s16 *)((u8 *)(arg0) + 0xE)) = 0;
    (*(s16 *)((u8 *)(arg0) + 0xE82)) = 0;
    *gSaveMapNumber = gFieldMap;
    temp_v1_3 = (*(s32 *)((u8 *)(temp_s2) + 0)) + (PlayTimeSessionSeconds(gSaveMapNumber, temp_a1_2, var_a2_2, temp_a1) * 0x1E);
    (*(s32 *)((u8 *)(arg0) + 0x10)) = temp_v1_3;
    if (temp_v1_3 > 0x066FF2E2) {
        (*(s32 *)((u8 *)(arg0) + 0x10)) = 0x066FF2E2;
    }
    MsgTextCopy(0xE000, arg0 + 0x14, 0);
    (*(s32 *)((u8 *)(arg0) + 0x40)) = (s32) (*(s32 *)((u8 *)(temp_s2) + 4));
    (*(u16 *)((u8 *)(arg0) + 0x34)) = (u16) (*(u16 *)((u8 *)(&gMsgChannels) + 4));
    (*(s32 *)((u8 *)(arg0) + 0x44)) = (s32) (*(s32 *)((u8 *)(temp_s2) + 8));
    (*(u16 *)((u8 *)(arg0) + 0x5C)) = (u16) (*(u16 *)((u8 *)(temp_s2) + 0x20));
    (*(s32 *)((u8 *)(arg0) + 0x48)) = (s32) (*(s32 *)((u8 *)(temp_s2) + 0xC));
    (*(s32 *)((u8 *)(arg0) + 0x4C)) = (s32) (*(s32 *)((u8 *)(temp_s2) + 0x10));
    (*(s32 *)((u8 *)(arg0) + 0x50)) = (s32) (*(s32 *)((u8 *)(temp_s2) + 0x14));
    (*(s32 *)((u8 *)(arg0) + 0x54)) = (s32) (*(s32 *)((u8 *)(temp_s2) + 0x18));
    (*(s32 *)((u8 *)(arg0) + 0x58)) = (s32) (*(s32 *)((u8 *)(temp_s2) + 0x1C));
    temp_v0 = PartyLeaderGetPosition((*(u16 *)((u8 *)(&gMsgChannels) + 4)));
    (*(f32 *)((u8 *)(arg0) + 0x60)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0));
    (*(s32 *)((u8 *)(arg0) + 0x6C)) = (s32) (*(s32 *)((u8 *)(&camField) + 0x54));
    var_a2_3 = 0;
    (*(f32 *)((u8 *)(arg0) + 0x64)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 4));
    (*(s32 *)((u8 *)(arg0) + 0x70)) = (s32) (*(s32 *)((u8 *)(&camField) + 0x58));
    (*(f32 *)((u8 *)(arg0) + 0x68)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 8));
    (*(s32 *)((u8 *)(arg0) + 0x74)) = (s32) (*(s32 *)((u8 *)(&camField) + 0x1C));
    (*(s32 *)((u8 *)(arg0) + 0x78)) = (s32) (*(s32 *)((u8 *)(temp_s2) + 0x660));
    (*(s32 *)((u8 *)(arg0) + 0x7C)) = (s32) (*(s32 *)((u8 *)(temp_s2) + 0x664));
    (*(u8 *)((u8 *)(arg0) + 0x82)) = (u8) (*(u8 *)((u8 *)(temp_s2) + 0x23));
    var_v0 = 0 * 0x6C;
    do {
        var_a1 = var_v0 + gMembers;
        var_a0 = arg0 + var_v0 + 0x88;
        temp_v0_2 = var_a1 + 0x60;
        if ((var_a1 | (s32) var_a0) & 7) {
            var_a3 = var_a2_3 + 1;
            do {
                (*(s64 *)((u8 *)(var_a0) + 0)) = (s64) (*(s64 *)((u8 *)(var_a1) + 0));
                (*(s64 *)((u8 *)(var_a0) + 8)) = (s64) (*(s64 *)((u8 *)(var_a1) + 8));
                (*(s64 *)((u8 *)(var_a0) + 0x10)) = (s64) (*(s64 *)((u8 *)(var_a1) + 0x10));
                (*(s64 *)((u8 *)(var_a0) + 0x18)) = (s64) (*(s64 *)((u8 *)(var_a1) + 0x18));
                var_a1 += 0x20;
                var_a0 += 0x20;
            } while (var_a1 != temp_v0_2);
        } else {
            var_a3 = var_a2_3 + 1;
            do {
                (*(s64 *)((u8 *)(var_a0) + 0)) = (s64) (*(s64 *)((u8 *)(var_a1) + 0));
                (*(s64 *)((u8 *)(var_a0) + 8)) = (s64) (*(s64 *)((u8 *)(var_a1) + 8));
                (*(s64 *)((u8 *)(var_a0) + 0x10)) = (s64) (*(s64 *)((u8 *)(var_a1) + 0x10));
                (*(s64 *)((u8 *)(var_a0) + 0x18)) = (s64) (*(s64 *)((u8 *)(var_a1) + 0x18));
                var_a1 += 0x20;
                var_a0 += 0x20;
            } while (var_a1 != temp_v0_2);
        }
        temp_v1_4 = var_a2_3 * 0x18;
        (*(s64 *)((u8 *)(var_a0) + 0)) = (s64) (*(s64 *)((u8 *)(var_a1) + 0));
        (*(s32 *)((u8 *)(var_a0) + 8)) = (s32) (*(s32 *)((u8 *)(var_a1) + 8));
        var_a2_3 = var_a3;
        temp_v0_3 = temp_v1_4 + gMemberSkillTable;
        temp_v1_5 = arg0 + temp_v1_4;
        (*(s64 *)((u8 *)(temp_v1_5) + 0x37C)) = (s64) (*(s64 *)((u8 *)(temp_v0_3) + 0x18));
        (*(s64 *)((u8 *)(temp_v1_5) + 0x384)) = (s64) (*(s64 *)((u8 *)(temp_v0_3) + 0x20));
        (*(s64 *)((u8 *)(temp_v1_5) + 0x38C)) = (s64) (*(s64 *)((u8 *)(temp_v0_3) + 0x28));
        var_v0 = var_a2_3 * 0x6C;
    } while (var_a2_3 < 7U);
    var_a2_4 = 0;
    var_v0_2 = 0 * 0x48;
    do {
        var_v1 = var_v0_2 + gSkillBookTable;
        var_a0_2 = arg0 + var_v0_2 + 0x424;
        if ((var_v1 | (s32) var_a0_2) & 7) {
            temp_v0_4 = var_v1 + 0x40;
            do {
                (*(s64 *)((u8 *)(var_a0_2) + 0)) = (*(s64 *)((u8 *)(var_v1) + 0));
                (*(s64 *)((u8 *)(var_a0_2) + 8)) = (s64) (*(s64 *)((u8 *)(var_v1) + 8));
                (*(s64 *)((u8 *)(var_a0_2) + 0x10)) = (s64) (*(s64 *)((u8 *)(var_v1) + 0x10));
                (*(s64 *)((u8 *)(var_a0_2) + 0x18)) = (s64) (*(s64 *)((u8 *)(var_v1) + 0x18));
                var_v1 += 0x20;
                var_a0_2 += 0x20;
            } while (var_v1 != temp_v0_4);
        } else {
            temp_v0_5 = var_v1 + 0x40;
            do {
                (*(s64 *)((u8 *)(var_a0_2) + 0)) = (*(s64 *)((u8 *)(var_v1) + 0));
                (*(s64 *)((u8 *)(var_a0_2) + 8)) = (s64) (*(s64 *)((u8 *)(var_v1) + 8));
                (*(s64 *)((u8 *)(var_a0_2) + 0x10)) = (s64) (*(s64 *)((u8 *)(var_v1) + 0x10));
                (*(s64 *)((u8 *)(var_a0_2) + 0x18)) = (s64) (*(s64 *)((u8 *)(var_v1) + 0x18));
                var_v1 += 0x20;
                var_a0_2 += 0x20;
            } while (var_v1 != temp_v0_5);
        }
        var_a2_4 += 1;
        *var_a0_2 = *(s64 *) var_v1;
        var_v0_2 = var_a2_4 * 0x48;
    } while (var_a2_4 < 0xBU);
    var_a2_5 = 0;
    var_a0_3 = arg0 + 0x73C;
    var_a1_2 = 0;
    do {
        var_a2_5 += 1;
        temp_v0_6 = var_a1_2 + gSetSkillBookTable;
        (*(s64 *)((u8 *)(var_a0_3) + 0)) = (s64) (*(s64 *)((u8 *)(temp_v0_6) + 0));
        (*(s64 *)((u8 *)(var_a0_3) + 8)) = (s64) (*(s64 *)((u8 *)(temp_v0_6) + 8));
        var_a1_2 += 0x18;
        (*(s64 *)((u8 *)(var_a0_3) + 0x10)) = (s64) (*(s64 *)((u8 *)(temp_v0_6) + 0x10));
        var_a0_3 += 0x18;
    } while (var_a2_5 < 0xAU);
    (*(f32 *)((u8 *)(arg0) + 0xE6C)) = (f32) (*(f32 *)((u8 *)(temp_s2) + 0x65C));
    (*(u8 *)((u8 *)(arg0) + 0xE70)) = (u8) (*(u8 *)((u8 *)(temp_s2) + 0x668));
    EvtScnrFlagSet(0x8C8, gDebugEnabled, var_a2_5, &gSetSkillBookTable);
    (*(s32 (**)(s32, void *, s32))memcpySlot)(arg0 + 0x834, temp_s5, 0x400);
    (*(s32 (**)(s32, void *, s32))memcpySlot)(arg0 + 0xC34, temp_fp, 0x100);
    (*(s32 (**)(s32, void *, s32))memcpySlot)(arg0 + 0xD34, sp58, 0x20);
    (*(s32 (**)(s32, void *, s32))memcpySlot)(arg0 + 0xD54, sp64, 0x20);
    (*(s32 (**)(s32, void *, s32))memcpySlot)(sp48, sp44, 0x10);
    (*(s32 (**)(s32, void *, s32))memcpySlot)(sp50, sp4C, 0xA0);
    (*(s32 (**)(s32, void *, s32))memcpySlot)(sp5C, sp54, 0x20);
    (*(s32 (**)(s32, void *, s32))memcpySlot)(sp68, sp60, 8);
    (*(s32 (**)(s32, void *, s32))memcpySlot)(sp70, sp6C, 0x10);
    (*(s32 (**)(s32, void *, s32))memcpySlot)(sp40, sp74, 0x10);
}

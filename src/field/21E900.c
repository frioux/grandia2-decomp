#include "common.h"

extern s32 *gPartTexTable;
extern s32 ChrModelFindPart();
extern void *PartTexFindFree();
extern void *PartTexFind(s32);

void PartTexRelease(s32 arg0) {
    s32 *var_v1;
    s32 temp_a2;
    s32 var_a1;
    temp_a2 = *gPartTexTable;
    var_a1 = 0;
    if (temp_a2 > 0) {
        var_v1 = (s32 *) (((u8 *) gPartTexTable) + 4);
        loop_2:
        var_a1 += 1;
        if (arg0 == var_v1) {
            *((s32 *) (((u8 *) var_v1) + 8)) = 0;
            *((s32 *) (((u8 *) var_v1) + 0)) = 0;
            return;
        }
        var_v1 += 19;
        if (var_a1 >= temp_a2) {
        } else {
            goto loop_2;
        }
    }
}

typedef struct {
    u8 pad0[0x32];
    u16 unk32;
    u8 pad34[0x48];
    void *unk7C;
} S21E940_arg2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S21E940_var_a1;

void PartTexAttach(s32 arg0, s32 arg1, S21E940_arg2 *arg2) {
    s32 temp_v0;
    S21E940_var_a1 *var_a1;
    temp_v0 = ChrModelFindPart();
    if (temp_v0 != 0) {
        var_a1 = PartTexFind(temp_v0);
        if (var_a1 == 0) {
            var_a1 = PartTexFindFree();
        }
        var_a1->unk4 = arg0;
        var_a1->unk0 = (s32) ((var_a1->unk0) + 1);
        var_a1->unk8 = temp_v0;
        arg2->unk7C = (void *) ((u8 *) var_a1 + 0xC);
        arg2->unk32 = (u16) ((arg2->unk32) | 0x80);
    }
}

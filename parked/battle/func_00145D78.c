/* Parked: score 5967. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00161800;
extern s32 *D_00161878[];
extern s32 *D_00161B04;
extern u8 *gItems;
extern s32 *ArchiveRead();
extern u8 *D_00161804;
extern u8 *PackEntry();
extern s32 *PackEntryCopy();
extern s32 func_0010D5D8();
extern s32 func_0010DB98();
extern s32 *func_0010F410();
extern s32 *func_0010F748();
extern s32 func_0010F7F0();
extern s32 func_0010F878();

void func_00145D78(void *arg0) {
    u8 sp[16];
    u8 *sp4;
    u8 *sp8;
    s32 *temp_v0_2;
    s32 *temp_v1_2;
    s32 temp_a1;
    s32 temp_a3;
    s32 temp_v0_4;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a2_2;
    s8 temp_v1;
    u32 var_a0_3;
    u32 var_a0_4;
    u32 var_v0;
    u8 *var_a0;
    u8 *temp_v0;
    u8 *temp_v0_3;
    u8 *temp_v0_5;
    u8 *temp_v0_6;
    u8 *var_a3;
    u8 *var_s0;
    u8 *var_s2;
    if (D_00161800 == 0) {
        if (ArchiveRead(9, (*((s32 *) (((u8 *) arg0) + 0))) - 1, D_00161878[0]) != 0) {
            *((s32 **) (((u8 *) arg0) + 0xD8)) = func_0010F748(sp, PackEntry(D_00161878[0], 0));
            *((void **) (((u8 *) arg0) + 8)) = func_0010F748(sp);
            func_0010F878(D_00161878[0], *((s32 **) (((u8 *) arg0) + 0xD8)));
            goto block_12;
        }
    } else {
        var_a0 = D_00161804 + 4;
        if ((*((s32 *) (((u8 *) D_00161804) + 0))) > 0) {
            temp_a1 = *((s32 *) (((u8 *) arg0) + 0));
            if ((*((s32 *) (((u8 *) D_00161804) + 4))) != temp_a1) {
                var_a2 = 1;
                loop_6:
                var_a0 += 0xC;
                if (var_a2 < (*((s32 *) (((u8 *) D_00161804) + 0)))) {
                    var_a2 += 1;
                    if ((*var_a0) == temp_a1) {
                    } else {
                        goto loop_6;
                    }
                }
            }
        }
        *((void **) (((u8 *) arg0) + 8)) = (void *) (*((void **) (((u8 *) var_a0) + 4)));
        *((s32 **) (((u8 *) arg0) + 0xD8)) = (s32 *) (*((s32 **) (((u8 *) var_a0) + 8)));
        block_12:
        if (ArchiveRead(4, ((*((s32 *) (((u8 *) arg0) + 0))) - 1) * 0x10, D_00161878[0]) != 0) {
            sp4 = PackEntry(D_00161878[0], 0);
            *((void **) (((u8 *) arg0) + 0x38)) = func_0010F748(&sp4);
            *((void **) (((u8 *) arg0) + 0x70)) = PackEntryCopy(D_00161878[0], 1);
            sp4 = PackEntry(D_00161878[0], 2);
            *((void **) (((u8 *) arg0) + 0x5C)) = func_0010F748(&sp4);
            temp_a3 = *((s32 *) (((u8 *) arg0) + 0));
            *((void **) (((u8 *) arg0) + 0x94)) = PackEntryCopy(D_00161878[0], 3);
            if (temp_a3 == 1) {
                if (D_00161800 == 0) {
                    var_a1 = 5;
                } else {
                    temp_v1 = *((s8 *) (((u8 *) (((*((s16 *) (((u8 *) D_00161B04) + 0x40))) * 0x50) + gItems)) + 0x3E));
                    if (temp_v1 != temp_a3) {
                        if (temp_v1 != 0xE) {
                            var_a1 = 5;
                        } else {
                            var_a1 = 6;
                        }
                    } else {
                        var_a1 = 7;
                    }
                }
                if (ArchiveRead(4, var_a1, D_00161878[0]) != 0) {
                    sp8 = PackEntry(D_00161878[0], 0);
                    *((s32 **) (((u8 *) arg0) + 0xDC)) = func_0010F748(&sp8);
                    var_a0_2 = 0x2800;
                    goto block_31;
                }
            } else
                if (temp_a3 == 7) {
                if (D_00161800 == 0) {
                    block_28:
                    var_a1_2 = 0x66;
                } else {
                    if ((*((s8 *) (((u8 *) (((*((s16 *) (((u8 *) D_00161B04) + 0x2C8))) * 0x50) + gItems)) + 0x3E))) == 0x12) {
                        var_a1_2 = 0x65;
                    } else {
                        goto block_28;
                    }
                }
                if (ArchiveRead(4, var_a1_2, D_00161878[0]) != 0) {
                    sp8 = PackEntry(D_00161878[0], 0);
                    *((s32 **) (((u8 *) arg0) + 0xDC)) = func_0010F748(&sp8);
                    var_a0_2 = 0xC00;
                    block_31:
                    temp_v0 = func_0010F410(var_a0_2);
                    *((void **) (((u8 *) arg0) + 0x30)) = temp_v0;
                    func_0010F7F0(&sp8, temp_v0);
                    goto block_38;
                }
            } else {
                sp8 = PackEntry(D_00161878[0], 4);
                *((s32 **) (((u8 *) arg0) + 0xDC)) = func_0010F748(&sp8);
                *((void **) (((u8 *) arg0) + 0x30)) = func_0010F748(&sp8);
                if ((*((s32 *) (((u8 *) arg0) + 0x2C))) != 0) {
                    if ((*((s32 *) (((u8 *) arg0) + 0))) != 3) {
                        *((s32 **) (((u8 *) arg0) + 0x34)) = func_0010F748(&sp8);
                    } else {
                        sp8 = PackEntry(D_00161878[0], 5);
                        temp_v0_2 = func_0010F748(&sp8);
                        *((s32 **) (((u8 *) arg0) + 0x34)) = temp_v0_2;
                        *temp_v0_2 &= 0xFFFFFFF8;
                    }
                }
                block_38:
                func_0010F878(D_00161878[0], *((s32 **) (((u8 *) arg0) + 0xDC)));
                temp_v0_3 = arg0 + 0xA8;
                var_a3 = temp_v0_3;
                *((void **) (((u8 *) arg0) + 0x20)) = temp_v0_3;
                var_a0_3 = 0;
                if ((*((u32 *) (((u8 *) (*((s32 **) (((u8 *) arg0) + 0xD8)))) + 4))) != 0) {
                    var_s2 = arg0 + 8;
                    var_s0 = arg0 + 0x30;
                    do {
                        temp_v0_4 = var_a0_3 * 0xC;
                        var_a0_3 += 1;
                        temp_v0_5 = temp_v0_4 + (*((s32 *) (((u8 *) (*((s32 **) (((u8 *) arg0) + 0xD8)))) + 0)));
                        *((s64 *) (((u8 *) var_a3) + 0)) = (s64) (*((s64 *) (((u8 *) temp_v0_5) + 0)));
                        *((s32 *) (((u8 *) var_a3) + 8)) = (s32) (*((s32 *) (((u8 *) temp_v0_5) + 8)));
                        var_a3 += 0xC;
                    }
                    while (var_a0_3 < ((u32) (*((u32 *) (((u8 *) (*((s32 **) (((u8 *) arg0) + 0xD8)))) + 4)))));
                } else {
                    var_s2 = arg0 + 8;
                    var_s0 = arg0 + 0x30;
                }
                var_a0_4 = 0;
                var_v0 = *((u32 *) (((u8 *) (*((s32 **) (((u8 *) arg0) + 0xDC)))) + 4));
                if (var_v0 != 0) {
                    var_a2_2 = 0;
                    do {
                        var_a0_4 += 1;
                        temp_v0_6 = var_a2_2 + (*((s32 *) (((u8 *) (*((s32 **) (((u8 *) arg0) + 0xDC)))) + 0)));
                        *((s64 *) (((u8 *) var_a3) + 0)) = (s64) (*((s64 *) (((u8 *) temp_v0_6) + 0)));
                        var_a2_2 += 0xC;
                        *((s32 *) (((u8 *) var_a3) + 8)) = (s32) (*((s32 *) (((u8 *) temp_v0_6) + 8)));
                        temp_v1_2 = *((s32 **) (((u8 *) arg0) + 0xDC));
                        var_a3 += 0xC;
                    }
                    while (var_a0_4 < ((u32) (*((u32 *) (((u8 *) temp_v1_2) + 4)))));
                    var_v0 = *((u32 *) (((u8 *) temp_v1_2) + 4));
                }
                *((s32 *) (((u8 *) arg0) + 0x24)) = (s32) ((*((s32 *) (((u8 *) (*((s32 **) (((u8 *) arg0) + 0xD8)))) + 4))) + var_v0);
                func_0010DB98(*((void **) (((u8 *) arg0) + 0x30)), *((s32 *) (((u8 *) (*((s32 **) (((u8 *) arg0) + 0xD8)))) + 4)));
                func_0010D5D8(var_s2, var_s0, *((s32 *) (((u8 *) arg0) + 0x28)));
                if ((*((s32 *) (((u8 *) arg0) + 0x2C))) != 0) {
                    func_0010DB98(*((s32 **) (((u8 *) arg0) + 0x34)), (s32) (*((u32 *) (((u8 *) (*((s32 **) (((u8 *) arg0) + 0xD8)))) + 4))));
                    if ((*((s32 *) (((u8 *) arg0) + 0))) != 3) {
                        func_0010D5D8(var_s2, arg0 + 0x34, *((s32 *) (((u8 *) arg0) + 0x2C)));
                    }
                }
            }
        }
    }
}

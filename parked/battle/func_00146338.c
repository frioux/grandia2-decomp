/* Parked: score 28674. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 D_00161800;
extern s32 *D_00161878;
extern s32 *ArchiveRead();
extern u8 *D_00161804;
extern char D_001656E0[];
extern u8 *PackEntry();
extern s32 *PackEntryCopy();
extern s32 *func_0010F748();
extern s32 func_0010F878();

void func_00146338(void *arg0) {
    u8 sp[16];
    u8 *sp4;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_v1;
    s32 var_v1_3;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *var_a1_4;
    u8 *var_v1_2;
    u8 *temp_a1_3;
    u8 *temp_a2;
    u8 *temp_v0_4;
    u8 *var_a0_2;
    u8 *var_v0;
    temp_v1 = *((s32 *) (((u8 *) arg0) + 0));
    if (temp_v1 < 0x64) {
        if (temp_v1 >= 0x33) {
            var_v1 = temp_v1 - 0x15;
        } else {
            var_v1 = temp_v1 - 1;
        }
        var_a1 = var_v1 * 5;
        var_a0 = 5;
    } else
        if (temp_v1 < 0x6F) {
        var_a1 = (temp_v1 * 8) - 0x1FC;
        var_a0 = 5;
    } else {
        var_a1 = (temp_v1 - 0x6F) * 2;
        var_a0 = 6;
    }
    if (ArchiveRead(var_a0, var_a1, D_00161878) != 0) {
        *((void **) (((u8 *) arg0) + 0x50)) = PackEntryCopy(D_00161878, 2);
        *((void **) (((u8 *) arg0) + 0x54)) = PackEntryCopy(D_00161878, 5);
        var_v1_2 = PackEntry(D_00161878, ((*D_001656E0) != 0) ? (8) : (6));
        var_a0_2 = arg0 + 0x64;
        temp_v0 = var_v1_2 + 0x60;
        if ((((s32) var_v1_2) | ((s32) var_a0_2)) & 7) {
            do {
                *((s64 *) (((u8 *) var_a0_2) + 0)) = (s64) (*((s64 *) (((u8 *) var_v1_2) + 0)));
                *((s64 *) (((u8 *) var_a0_2) + 8)) = (s64) (*((s64 *) (((u8 *) var_v1_2) + 8)));
                *((s64 *) (((u8 *) var_a0_2) + 0x10)) = (s64) (*((s64 *) (((u8 *) var_v1_2) + 0x10)));
                *((s64 *) (((u8 *) var_a0_2) + 0x18)) = (s64) (*((s64 *) (((u8 *) var_v1_2) + 0x18)));
                var_v1_2 += 0x20;
                var_a0_2 += 0x20;
            }
            while (var_v1_2 != temp_v0);
        } else {
            do {
                *((s64 *) (((u8 *) var_a0_2) + 0)) = (s64) (*((s64 *) (((u8 *) var_v1_2) + 0)));
                *((s64 *) (((u8 *) var_a0_2) + 8)) = (s64) (*((s64 *) (((u8 *) var_v1_2) + 8)));
                *((s64 *) (((u8 *) var_a0_2) + 0x10)) = (s64) (*((s64 *) (((u8 *) var_v1_2) + 0x10)));
                *((s64 *) (((u8 *) var_a0_2) + 0x18)) = (s64) (*((s64 *) (((u8 *) var_v1_2) + 0x18)));
                var_v1_2 += 0x20;
                var_a0_2 += 0x20;
            }
            while (var_v1_2 != temp_v0);
        }
        *((s64 *) (((u8 *) var_a0_2) + 0)) = (s64) (*((s64 *) (((u8 *) var_v1_2) + 0)));
        *((s64 *) (((u8 *) var_a0_2) + 8)) = (s64) (*((s64 *) (((u8 *) var_v1_2) + 8)));
        *((s64 *) (((u8 *) var_a0_2) + 0x10)) = (s64) (*((s64 *) (((u8 *) var_v1_2) + 0x10)));
        temp_v0_2 = PackEntry(D_00161878, ((*D_001656E0) != 0) ? (9) : (7));
        *((s64 *) (((u8 *) arg0) + 0xDC)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0)));
        *((s64 *) (((u8 *) arg0) + 0xE4)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 8)));
        *((s64 *) (((u8 *) arg0) + 0xEC)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x10)));
        *((s64 *) (((u8 *) arg0) + 0xF4)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x18)));
        *((s64 *) (((u8 *) arg0) + 0xFC)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x20)));
        *((s64 *) (((u8 *) arg0) + 0x104)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x28)));
        *((s64 *) (((u8 *) arg0) + 0x10C)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x30)));
        *((s32 *) (((u8 *) arg0) + 0x114)) = M2C_UNALIGNED32(*((s32 *) (((u8 *) temp_v0_2) + 0x38)));
        *((s64 *) (((u8 *) arg0) + 0x118)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x3C)));
        *((s64 *) (((u8 *) arg0) + 0x120)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x44)));
        *((s64 *) (((u8 *) arg0) + 0x128)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x4C)));
        *((s64 *) (((u8 *) arg0) + 0x130)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x54)));
        *((s64 *) (((u8 *) arg0) + 0x138)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x5C)));
        *((s64 *) (((u8 *) arg0) + 0x140)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x64)));
        *((s64 *) (((u8 *) arg0) + 0x148)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x6C)));
        *((s32 *) (((u8 *) arg0) + 0x150)) = M2C_UNALIGNED32(*((s32 *) (((u8 *) temp_v0_2) + 0x74)));
        *((s64 *) (((u8 *) arg0) + 0x154)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x78)));
        *((s64 *) (((u8 *) arg0) + 0x15C)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x80)));
        *((s64 *) (((u8 *) arg0) + 0x164)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x88)));
        *((s64 *) (((u8 *) arg0) + 0x16C)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x90)));
        *((s64 *) (((u8 *) arg0) + 0x174)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x98)));
        *((s64 *) (((u8 *) arg0) + 0x17C)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0xA0)));
        *((s64 *) (((u8 *) arg0) + 0x184)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0xA8)));
        *((s32 *) (((u8 *) arg0) + 0x18C)) = M2C_UNALIGNED32(*((s32 *) (((u8 *) temp_v0_2) + 0xB0)));
        *((s64 *) (((u8 *) arg0) + 0x190)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0xB4)));
        *((s64 *) (((u8 *) arg0) + 0x198)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0xBC)));
        *((s64 *) (((u8 *) arg0) + 0x1A0)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0xC4)));
        *((s64 *) (((u8 *) arg0) + 0x1A8)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0xCC)));
        *((s64 *) (((u8 *) arg0) + 0x1B0)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0xD4)));
        *((s64 *) (((u8 *) arg0) + 0x1B8)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0xDC)));
        *((s64 *) (((u8 *) arg0) + 0x1C0)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0xE4)));
        *((s32 *) (((u8 *) arg0) + 0x1C8)) = M2C_UNALIGNED32(*((s32 *) (((u8 *) temp_v0_2) + 0xEC)));
        *((s64 *) (((u8 *) arg0) + 0x1CC)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0xF0)));
        *((s64 *) (((u8 *) arg0) + 0x1D4)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0xF8)));
        *((s64 *) (((u8 *) arg0) + 0x1DC)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x100)));
        *((s64 *) (((u8 *) arg0) + 0x1E4)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x108)));
        *((s64 *) (((u8 *) arg0) + 0x1EC)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x110)));
        *((s64 *) (((u8 *) arg0) + 0x1F4)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x118)));
        *((s64 *) (((u8 *) arg0) + 0x1FC)) = (s64) (*((s64 *) (((u8 *) temp_v0_2) + 0x120)));
        *((s32 *) (((u8 *) arg0) + 0x204)) = M2C_UNALIGNED32(*((s32 *) (((u8 *) temp_v0_2) + 0x128)));
        if (D_00161800 == 0) {
            temp_a1 = *((s32 *) (((u8 *) arg0) + 0));
            if (temp_a1 < 0x64) {
                var_a1_2 = temp_a1 + 0x153;
                var_a0_3 = 5;
                goto block_39;
            }
            if (temp_a1 < 0x6F) {
                var_a1_2 = temp_a1 + 0x117;
                var_a0_3 = 5;
                goto block_39;
            }
            if (temp_a1 < 0x79) {
                var_a1_2 = temp_a1 + 0x45;
                goto block_38;
            }
            if (temp_a1 < 0x83) {
                var_a1_2 = temp_a1 + 0x3F;
                goto block_38;
            }
            if (temp_a1 < 0x8D) {
                var_a1_2 = temp_a1 + 0x39;
                goto block_38;
            }
            if (temp_a1 < 0x97) {
                var_a1_2 = temp_a1 + 0x32;
                goto block_38;
            }
            if (temp_a1 < 0xA1) {
                var_a1_2 = temp_a1 + 0x2B;
                goto block_38;
            }
            if (temp_a1 < 0xAB) {
                var_a1_2 = temp_a1 + 0x24;
                goto block_38;
            }
            if (temp_a1 < 0xB5) {
                var_a1_2 = temp_a1 + 0x1D;
                goto block_38;
            }
            if (temp_a1 < 0xBF) {
                var_a1_2 = temp_a1;
                var_a1_2 += 0x15;
                goto block_38;
            }
            var_a1_2 = temp_a1 + 0xF;
            if (temp_a1 < 0xC9) {
                block_38:
                var_a0_3 = 6;
                block_39:
                if (ArchiveRead(var_a0_3, var_a1_2, D_00161878) != 0) {
                    goto block_40;
                }
            } else {
                block_40:
                if (PackEntry(D_00161878, 0) == D_00161878) {
                    *((void **) (((u8 *) arg0) + 0x28)) = 0;
                } else {
                    *((void **) (((u8 *) arg0) + 0x28)) = func_0010F748(sp);
                }
                if (PackEntry(D_00161878, 1) == D_00161878) {
                    *((void **) (((u8 *) arg0) + 0x3C)) = 0;
                } else {
                    *((void **) (((u8 *) arg0) + 0x3C)) = func_0010F748(sp);
                }
                if (PackEntry(D_00161878, 2) == D_00161878) {
                    var_v0 = *((void **) (((u8 *) arg0) + 0x28));
                } else {
                    var_v0 = func_0010F748(sp);
                }
                *((void **) (((u8 *) arg0) + 0x2C)) = var_v0;
                if (PackEntry(D_00161878, 3) == D_00161878) {
                    *((void **) (((u8 *) arg0) + 0x40)) = 0;
                } else {
                    *((void **) (((u8 *) arg0) + 0x40)) = func_0010F748(sp);
                }
                temp_a1_2 = *((s32 *) (((u8 *) arg0) + 0));
                if (temp_a1_2 < 0x33) {
                    var_a1_3 = temp_a1_2 + 6;
                    goto block_80;
                }
                if (temp_a1_2 < 0x64) {
                    var_a1_3 = temp_a1_2 - 0xE;
                    goto block_80;
                }
                if (temp_a1_2 < 0x6F) {
                    var_a1_3 = temp_a1_2 - 0x22;
                    goto block_80;
                }
                if (temp_a1_2 < 0x79) {
                    var_a1_3 = temp_a1_2 - 0x27;
                    goto block_80;
                }
                if (temp_a1_2 < 0x83) {
                    var_a1_3 = temp_a1_2 - 0x2D;
                    goto block_80;
                }
                if (temp_a1_2 < 0x8D) {
                    var_a1_3 = temp_a1_2 - 0x33;
                    goto block_80;
                }
                if (temp_a1_2 < 0x97) {
                    var_a1_3 = temp_a1_2 - 0x3A;
                    goto block_80;
                }
                if (temp_a1_2 < 0xA1) {
                    var_a1_3 = temp_a1_2 - 0x41;
                    goto block_80;
                }
                if (temp_a1_2 < 0xAB) {
                    var_a1_3 = temp_a1_2 - 0x48;
                    goto block_80;
                }
                if (temp_a1_2 < 0xB5) {
                    var_a1_3 = temp_a1_2 - 0x4F;
                    goto block_80;
                }
                if (temp_a1_2 < 0xBF) {
                    var_a1_3 = temp_a1_2 - 0x57;
                    goto block_80;
                }
                if (temp_a1_2 < 0xC9) {
                    var_a1_3 = temp_a1_2 - 0x5D;
                    block_80:
                    if (ArchiveRead(9, var_a1_3, D_00161878) != 0) {
                        goto block_81;
                    }
                } else {
                    block_81:
                    temp_v0_3 = PackEntry(D_00161878, 0);
                    sp4 = temp_v0_3;
                    if ((*((u8 *) (((u8 *) temp_v0_3) + 2))) == 0x54) {
                        *((void **) (((u8 *) arg0) + 0xC)) = func_0010F748(&sp4);
                    } else {
                        *((void **) (((u8 *) arg0) + 0xC)) = 0;
                    }
                    temp_a1_3 = *((void **) (((u8 *) arg0) + 0xC));
                    *((void **) (((u8 *) arg0) + 8)) = func_0010F748(&sp4);
                    if (temp_a1_3 != 0) {
                        func_0010F878(D_00161878, temp_a1_3);
                    }
                }
            }
        } else {
            temp_v1_2 = *((s32 *) (((u8 *) D_00161804) + 0x34));
            var_a1_4 = D_00161804 + 0x38;
            if (temp_v1_2 > 0) {
                temp_a0 = *((s32 *) (((u8 *) arg0) + 0));
                if ((*((s32 *) (((u8 *) D_00161804) + 0x38))) != temp_a0) {
                    var_v1_3 = temp_v1_2 - 1;
                    loop_91:
                    var_a1_4 += 0x20;
                    if (var_v1_3 > 0) {
                        var_v1_3 -= 1;
                        if ((*var_a1_4) != temp_a0) {
                            goto loop_91;
                        }
                    }
                }
            }
            temp_a2 = *((void **) (((u8 *) var_a1_4) + 0x10));
            *((void **) (((u8 *) arg0) + 0x28)) = temp_a2;
            *((void **) (((u8 *) arg0) + 0xC)) = (void *) (*((void **) (((u8 *) var_a1_4) + 0xC)));
            *((void **) (((u8 *) arg0) + 0x3C)) = (void *) (*((void **) (((u8 *) var_a1_4) + 0x14)));
            *((void **) (((u8 *) arg0) + 8)) = (void *) (*((void **) (((u8 *) var_a1_4) + 8)));
            temp_v0_4 = *((void **) (((u8 *) var_a1_4) + 0x18));
            if (temp_v0_4 == 0) {
                *((void **) (((u8 *) arg0) + 0x2C)) = temp_a2;
            } else {
                *((void **) (((u8 *) arg0) + 0x2C)) = temp_v0_4;
            }
            *((void **) (((u8 *) arg0) + 0x40)) = (void *) (*((void **) (((u8 *) var_a1_4) + 0x1C)));
        }
    }
}

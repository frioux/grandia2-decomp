/* Parked: score 23243. m2c draft made to compile (levers only), not yet worked on by hand. */
#include "common.h"

extern s32 *D_00161878;
extern s32 *ArchiveRead(s32, s32, void *);
extern s32 D_00162468;
extern char D_00163A88[];
extern u8 *PackEntry(s32 *, s32);
extern s32 *PackEntryCopy(s32 *, s32);
extern s32 *func_0010F410(s32);
extern s32 func_0014BF38(void *, s32);
extern s32 gSpecialBattle;

void TutorialLoad(void) {
    u8 sp[192];
    s32 sp2C;
    s32 sp58;
    s32 sp90;
    s32 spA0;
    s32 spB0;
    s32 spB4;
    s32 *temp_v1;
    s32 *temp_v1_2;
    s32 *var_s0_2;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 var_s1_2;
    s32 var_s2;
    s8 *var_a0;
    s8 *var_s0;
    s8 *var_s1;
    u8 *temp_v0_2;
    u8 *temp_v0_7;
    u8 *var_v1;
    u8 *temp_v0;
    u8 *temp_v0_3;
    s32 *temp_new;
    *((void **) 0x170900) = 0;
    temp_new = (s32 *) (((u8 *) var_s0) + 0);
    if (gSpecialBattle >= 0x65) {
        (*((s32 (**)()) 0x101980))(0);
        temp_v0 = func_0010F410(0xE8);
        *((void **) 0x170900) = temp_v0;
        if (ArchiveRead(2, 0xF, D_00161878) != 0) {
            *((void **) (((u8 *) temp_v0) + 0x18)) = PackEntryCopy(D_00161878, gSpecialBattle - 0x65);
            temp_v0_2 = (*((u8 *(**)()) 0x1017A8))(0x8000);
            *temp_v0_2 = 0;
            (*((s32 (**)()) 0x100A18))(sp, temp_v0_2, 0x8902, 0x200);
            temp_v0_3 = temp_v0 + 0x38;
            *((s32 *) (((u8 *) temp_v0) + 0x78)) = 5;
            *((void **) (((u8 *) temp_v0) + 0x74)) = temp_v0_3;
            (*((s32 (**)()) 0x100A20))(temp_v0_3, sp, 0xF6, 0x40800000);
            (*((s32 (**)()) 0x100A20))(temp_v0 + 0x44, sp, 0xF7, 0x40800000);
            (*((s32 (**)()) 0x100A20))(temp_v0 + 0x50, sp, 0xF8, 0x40800000);
            (*((s32 (**)()) 0x100A18))(&sp2C, PackEntry(D_00161878, 5), 0, 0);
            temp_v0_4 = (*((s32 (**)()) 0x100778))(&sp90, &spB0, sp2C);
            temp_v1 = temp_v0_4 - 8;
            if (temp_v0_4 != 0) {
                *temp_v1 |= 0x8000;
            }
            (*((s32 (**)()) 0x100A20))(temp_v0 + 0x5C, &sp2C, 0, 0x40000000);
            (*((s32 (**)()) 0x100A18))(&sp58, PackEntry(D_00161878, 6), 0, 0);
            temp_v0_5 = (*((s32 (**)()) 0x100778))(&spA0, &spB4, sp2C);
            temp_v1_2 = temp_v0_5 - 8;
            if (temp_v0_5 != 0) {
                *temp_v1_2 |= 0x8000;
            }
            var_s2 = 0;
            (*((s32 (**)()) 0x100A20))(temp_v0 + 0x68, &sp58, 0, 0x40000000);
            (*((s32 (**)()) 0x10077C))(temp_v0 + 0x74);
            (*((s32 (**)()) 0x101798))(temp_v0_2);
            var_s0 = D_00163A88;
            do {
                if ((*temp_new) != 0) {
                    var_v1 = PackEntry(D_00161878, 0xF - ((gSpecialBattle - 0x65) * 2));
                    var_a0 = var_s0 + 0x64;
                    if ((((s32) var_v1) | ((s32) var_a0)) & 7) {
                        var_s2 += 1;
                        var_s1 = var_s0 + 0x208;
                        do {
                            *((s64 *) (((u8 *) var_a0) + 0)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0)));
                            *((s64 *) (((u8 *) var_a0) + 8)) = (s64) (*((s64 *) (((u8 *) var_v1) + 8)));
                            *((s64 *) (((u8 *) var_a0) + 0x10)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0x10)));
                            *((s64 *) (((u8 *) var_a0) + 0x18)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0x18)));
                            var_v1 += 0x20;
                            var_a0 += 0x20;
                        }
                        while (var_v1 != (var_v1 + 0x60));
                    } else {
                        var_s2 += 1;
                        var_s1 = var_s0 + 0x208;
                        do {
                            *((s64 *) (((u8 *) var_a0) + 0)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0)));
                            *((s64 *) (((u8 *) var_a0) + 8)) = (s64) (*((s64 *) (((u8 *) var_v1) + 8)));
                            *((s64 *) (((u8 *) var_a0) + 0x10)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0x10)));
                            *((s64 *) (((u8 *) var_a0) + 0x18)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0x18)));
                            var_v1 += 0x20;
                            var_a0 += 0x20;
                        }
                        while (var_v1 != (var_v1 + 0x60));
                    }
                    *((s64 *) (((u8 *) var_a0) + 0)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0)));
                    *((s64 *) (((u8 *) var_a0) + 8)) = (s64) (*((s64 *) (((u8 *) var_v1) + 8)));
                    *((s64 *) (((u8 *) var_a0) + 0x10)) = (s64) (*((s64 *) (((u8 *) var_v1) + 0x10)));
                    temp_v0_7 = PackEntry(D_00161878, 0x10 - ((gSpecialBattle - 0x65) * 2));
                    *((s64 *) (((u8 *) var_s0) + 0xDC)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0)));
                    *((s64 *) (((u8 *) var_s0) + 0xE4)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 8)));
                    *((s64 *) (((u8 *) var_s0) + 0xEC)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x10)));
                    *((s64 *) (((u8 *) var_s0) + 0xF4)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x18)));
                    *((s64 *) (((u8 *) var_s0) + 0xFC)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x20)));
                    *((s64 *) (((u8 *) var_s0) + 0x104)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x28)));
                    *((s64 *) (((u8 *) var_s0) + 0x10C)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x30)));
                    *((s32 *) (((u8 *) var_s0) + 0x114)) = M2C_UNALIGNED32(*((s32 *) (((u8 *) temp_v0_7) + 0x38)));
                    *((s64 *) (((u8 *) var_s0) + 0x118)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x3C)));
                    *((s64 *) (((u8 *) var_s0) + 0x120)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x44)));
                    *((s64 *) (((u8 *) var_s0) + 0x128)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x4C)));
                    *((s64 *) (((u8 *) var_s0) + 0x130)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x54)));
                    *((s64 *) (((u8 *) var_s0) + 0x138)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x5C)));
                    *((s64 *) (((u8 *) var_s0) + 0x140)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x64)));
                    *((s64 *) (((u8 *) var_s0) + 0x148)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x6C)));
                    *((s32 *) (((u8 *) var_s0) + 0x150)) = M2C_UNALIGNED32(*((s32 *) (((u8 *) temp_v0_7) + 0x74)));
                    *((s64 *) (((u8 *) var_s0) + 0x154)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x78)));
                    *((s64 *) (((u8 *) var_s0) + 0x15C)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x80)));
                    *((s64 *) (((u8 *) var_s0) + 0x164)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x88)));
                    *((s64 *) (((u8 *) var_s0) + 0x16C)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x90)));
                    *((s64 *) (((u8 *) var_s0) + 0x174)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x98)));
                    *((s64 *) (((u8 *) var_s0) + 0x17C)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0xA0)));
                    *((s64 *) (((u8 *) var_s0) + 0x184)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0xA8)));
                    *((s32 *) (((u8 *) var_s0) + 0x18C)) = M2C_UNALIGNED32(*((s32 *) (((u8 *) temp_v0_7) + 0xB0)));
                    *((s64 *) (((u8 *) var_s0) + 0x190)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0xB4)));
                    *((s64 *) (((u8 *) var_s0) + 0x198)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0xBC)));
                    *((s64 *) (((u8 *) var_s0) + 0x1A0)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0xC4)));
                    *((s64 *) (((u8 *) var_s0) + 0x1A8)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0xCC)));
                    *((s64 *) (((u8 *) var_s0) + 0x1B0)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0xD4)));
                    *((s64 *) (((u8 *) var_s0) + 0x1B8)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0xDC)));
                    *((s64 *) (((u8 *) var_s0) + 0x1C0)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0xE4)));
                    *((s32 *) (((u8 *) var_s0) + 0x1C8)) = M2C_UNALIGNED32(*((s32 *) (((u8 *) temp_v0_7) + 0xEC)));
                    *((s64 *) (((u8 *) var_s0) + 0x1CC)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0xF0)));
                    *((s64 *) (((u8 *) var_s0) + 0x1D4)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0xF8)));
                    *((s64 *) (((u8 *) var_s0) + 0x1DC)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x100)));
                    *((s64 *) (((u8 *) var_s0) + 0x1E4)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x108)));
                    *((s64 *) (((u8 *) var_s0) + 0x1EC)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x110)));
                    *((s64 *) (((u8 *) var_s0) + 0x1F4)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x118)));
                    *((s64 *) (((u8 *) var_s0) + 0x1FC)) = (s64) (*((s64 *) (((u8 *) temp_v0_7) + 0x120)));
                    *((s32 *) (((u8 *) var_s0) + 0x204)) = M2C_UNALIGNED32(*((s32 *) (((u8 *) temp_v0_7) + 0x128)));
                } else {
                    var_s2 += 1;
                    var_s1 = var_s0 + 0x208;
                }
                var_s0 = var_s1;
            }
            while (var_s2 < 8);
            var_s1_2 = 7;
            var_s0_2 = &D_00162468;
            do {
                if ((*((s32 *) (((u8 *) var_s0_2) + 0x48))) > 0) {
                    func_0014BF38(var_s0_2, *((s32 *) (((u8 *) var_s0_2) + 0x120)));
                }
                var_s1_2 -= 1;
                var_s0_2 += 0x254;
            }
            while (var_s1_2 >= 0);
            *((s32 *) (((u8 *) temp_v0) + 0x34)) = 0;
            *((s32 *) (((u8 *) temp_v0) + 0)) = 0;
            *((s32 *) (((u8 *) temp_v0) + 0x24)) = 0;
            *((s32 *) (((u8 *) temp_v0) + 0xA8)) = 0;
            *((s32 *) (((u8 *) temp_v0) + 0xD8)) = 0;
        }
    }
}

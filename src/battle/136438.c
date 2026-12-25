#include "common.h"

extern s32 D_16F950;
extern s32 D_16FF50;
extern s32 D_1700A0;
extern s32 D_1701C0;
extern s32 D_1702E0;
extern s32 D_170310;
extern s32 D_170340;
extern s32 D_170370;

void func_00136438(void) {
    s32 *var_v0;
    s32 *var_v0_2;
    s32 *var_v0_3;
    s32 *var_v0_4;
    s32 *var_v0_5;
    s32 *var_v0_6;
    s32 *var_v0_7;
    s32 *var_v0_8;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s32 var_v1_5;
    s32 var_v1_6;
    s32 var_v1_7;
    s32 var_v1_8;
    var_v1 = 0x1F;
    var_v0 = &D_16F950;
    var_v1_3 = 1;
    do {
        *var_v0 = 0;
        var_v1 -= var_v1_3;
        var_v0 += 12;
    }
    while (var_v1 >= 0);
    var_v0_2 = &D_16FF50;
    var_v1_2 = 0xB;
    do {
        *var_v0_2 = -var_v1_3;
        var_v1_2 -= 1;
        var_v0_2 += 7;
    }
    while (var_v1_2 >= 0);
    var_v1_3 = 7;
    var_v0_3 = &D_1700A0;
    do {
        *var_v0_3 = 0;
        var_v1_3 -= 1;
        var_v0_3 += 9;
    }
    while (var_v1_3 >= 0);
    var_v1_4 = 7;
    var_v0_4 = &D_1701C0;
    do {
        *var_v0_4 = 0;
        var_v1_4 -= 1;
        var_v0_4 += 9;
    }
    while (var_v1_4 >= 0);
    var_v1_5 = 0xB;
    var_v0_5 = &D_1702E0;
    do {
        *var_v0_5 = 0;
        var_v1_5 -= 1;
        var_v0_5 += 1;
    }
    while (var_v1_5 >= 0);
    var_v1_6 = 0xB;
    var_v0_6 = &D_170310;
    do {
        *var_v0_6 = 0;
        var_v1_6 -= 1;
        var_v0_6 += 1;
    }
    while (var_v1_6 >= 0);
    var_v1_7 = 0xB;
    var_v0_7 = &D_170340;
    do {
        *var_v0_7 = 0;
        var_v1_7 -= 1;
        var_v0_7 += 1;
    }
    while (var_v1_7 >= 0);
    var_v1_8 = 0xB;
    var_v0_8 = &D_170370;
    do {
        *var_v0_8 = 0;
        var_v1_8 -= 1;
        var_v0_8 += 1;
    }
    while (var_v1_8 >= 0);
}

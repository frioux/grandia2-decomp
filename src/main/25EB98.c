#include "common.h"

extern void scePadInit(s32);
extern void scePadPortOpen(s32, s32, s32 *);
extern void memset(s32 *, s32, s32);
extern s32 D_40D408;
extern s32 pdPeripherals;
extern s32 D_40D6C0;

void pdInitPeripheral(void) {
    s32 *temp_a2;
    s32 *var_s0;
    int new_var; /* from the permuter: the 1 held in a variable is what gets the registers right */
    s32 *var_s1;
    s32 *var_s4;
    s32 temp_a0;
    s32 var_s2;
    var_s2 = 0;
    memset(&pdPeripherals, 0, 0xD0);
    scePadInit(0);
    var_s1 = &pdPeripherals;
    var_s0 = &D_40D408;
    var_s4 = &D_40D6C0;
    do {
        *((s32 **) (((u8 *) var_s1) + 0x30)) = var_s0;
        temp_a0 = var_s2;
        temp_a2 = var_s4;
        new_var = 1;
        *((s8 *) (((u8 *) var_s0) + 0x10)) = new_var;
        *((s8 *) (((u8 *) var_s0) + 0x11)) = 2;
        *((s8 *) (((u8 *) var_s0) + 0x12)) = 0;
        var_s2 += new_var;
        *((s8 *) (((u8 *) var_s0) + 0x13)) = 0;
        var_s4 += 64;
        *((s8 *) (((u8 *) var_s0) + 0x14)) = 0;
        *((s8 *) (((u8 *) var_s0) + 0x34)) = 0;
        *((s32 *) (((u8 *) var_s0) + 0)) = new_var;
        *((s16 *) (((u8 *) var_s0) + 0x74)) = 0;
        *((s16 *) (((u8 *) var_s0) + 0x76)) = 0;
        *((s32 *) (((u8 *) var_s1) + 0)) = new_var;
        var_s0 += 30;
        *((s32 *) (((u8 *) var_s1) + 4)) = 0xFFFFF;
        *((s32 *) (((u8 *) var_s1) + 0x24)) = 0;
        scePadPortOpen(temp_a0, 0, temp_a2);
        var_s1 += 13;
    }
    while (var_s2 < 4);
}

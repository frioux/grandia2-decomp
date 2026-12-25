#include "common.h"

extern void func_002603B8();
extern void func_00260408();
extern void func_00260468(s32);

void func_002604B0(void) {
    func_00260468(0);
    func_00260408();
    func_002603B8();
}

extern u32 *D_00820BA8;
extern u32 *D_00820BA0;
extern s32 D_00820BA4;
extern void func_00260428(void);

void func_002604D8(void) {
    if (!((u32)D_00820BA8 & 0xF)) {
        *D_00820BA8++ = 0;
    }
    func_00260428();
    D_00820BA0 = D_00820BA8 - 1;
    D_00820BA4 = 0;
    D_00820BA8 += 0; /* forces the registers of the two stores above */
}

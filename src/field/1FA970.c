#include "common.h"

// score 20: one call through the table takes v0 where this takes v1

extern s32 D_0023947C;
extern s8 D_00239809;
extern s32 D_00239824;
extern u8 D_00239840[];
extern u8 D_00239DB8[];
extern u8 D_0023A2C8[];
extern u8 D_0023A308[];
extern void func_0018BCE8(void);
extern void func_001B71D8(void);
extern void func_001CBF68(u8 *);
extern void func_001D3E98(void);
extern void EvtAreaDebugDrawAll(s32);
extern void func_001F3C10(void);
extern s32 func_00207778(void);
extern void func_0020DE08(void);
extern void func_00212E10(void);
extern void func_00213360(u8 *);
extern void func_002148C0(void);
extern void func_00218CE8(void);
extern void func_0021B7B8(void);
extern void func_0021EA40(void);
extern void func_0021FCD0(void);
extern void func_002230B0(void);
extern void func_00224FC0(void);
extern void func_00225E80(void);
extern void func_00229518(void);

/* draws the field's frame, when nothing else owns the screen */
void func_001FA970(void) {
    if (D_0023947C == 0 && func_00207778() == 0) {
        func_001B71D8();
        func_00212E10();
        func_00213360(D_00239DB8);
        (*(void (**)(u8 *)) 0x1006C0)(D_0023A2C8);
        (*(void (**)(u8 *, u8 *)) 0x1009D0)(D_0023A308, D_0023A2C8);
        (*(s32 (**)(u8 *)) 0x100734)(D_0023A308);
        func_002148C0();
        func_0021EA40();
        func_00218CE8();
        func_0021B7B8();
        (*(void (**)(s32)) 0x100594)(0);
        func_0021B7B8();
        func_001CBF68(D_00239840);
        func_001D3E98();
        func_001F3C10();
        (*(void (**)(s32)) 0x100968)(D_00239824);
        (*(void (**)(s32)) 0x100594)(0x2400);
        func_0020DE08();
        (*(void (**)(s32)) 0x100594)(0);
        func_00225E80();
        func_0021FCD0();
        func_00229518();
        func_002230B0();
        func_00224FC0();
        if (D_00239809 == 1) {
            EvtAreaDebugDrawAll(1);
        }
        func_0018BCE8();
    }
}

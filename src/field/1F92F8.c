#include "common.h"

extern s32 FieldMapRequest(s32, s32);
extern void ScriptVarsBind(void);
extern void func_0019C648(void);
extern s32 func_0019E888(void);
extern void func_001B7278(void);
extern void func_001B7E90(void);
extern s32 func_001BC4C8(void);
extern s32 func_001BD1D0(void);
extern void func_001F9090(void);
extern void func_001FD000(void);
extern void func_002042E0(void);
extern s32 func_00206850(void);
extern s32 func_00206860(void);
extern void func_002068E8(void);
extern void func_00207618(s32, s32, s32);
extern s32 func_0020C5F0(void);
extern void func_0020C830(void);
extern s32 func_0020E8B8(void);
extern void func_002127D8(void);
extern void func_00218468(void);
extern void func_0021A568(void);
extern void func_00221DF0(void);
extern void func_00233A58(s32);
extern u16 *D_00236E40;
extern u32 D_002393F8;
extern s32 D_0023A3A4;
extern s32 D_0023A3C8[];

/* state 0 of the field: starting up, a step a frame, then the first map */
void func_001F92F8(void) {
    switch (D_002393F8) {
    case 0:
        func_0019C648();
        func_001F9090();
        D_002393F8++;
        break;
    case 1:
        if (func_001BC4C8() != 1) {
            break;
        }
        D_002393F8++;
    case 2:
        func_0019E888();
        D_002393F8++;
        break;
    case 3:
        func_002068E8();
        ScriptVarsBind();
        func_001BD1D0();
        D_002393F8++;
        break;
    case 4:
        if (func_0020C5F0() != 1) {
            break;
        }
        D_002393F8++;
    case 5:
        if (func_0020E8B8() != 1) {
            break;
        }
        D_002393F8++;
    case 6:
        func_00233A58(0x7000);
        func_002127D8();
        func_00218468();
        func_002042E0();
        func_0021A568();
        func_00221DF0();
        func_0020C830();
        func_001B7E90();
        func_001B7278();
        func_001FD000();
        func_00207618(0x1A, 7, 3);
        D_002393F8++;
        break;
    case 7:
        (*(s32 (**)(s32 *)) 0x1017D4)(D_0023A3C8);
        if (D_0023A3A4 & 0x10) {
            FieldMapRequest(0xD000, 1);
        } else if (D_0023A3A4 & 1) {
            FieldMapRequest(*D_00236E40, -1);
        } else {
            s32 map = func_00206850();

            FieldMapRequest(map, func_00206860());
        }
        D_002393F8++;
        break;
    }
}

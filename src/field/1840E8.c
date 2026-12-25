#include "common.h"

extern s32 D_00236B34;
extern void func_001841D0(void);
extern void func_00184320(void);
extern void MsgClose(void);
extern void func_00184998(void);
extern void func_00184C40(s32);

s32 func_001840E8(void) {
    (*(s32 (**)(s32, char *))0x100810)(0x20002, STR_0023DB00);
    switch (D_00236B34) {
    case 0:
        func_001841D0();
        break;
    case 1:
        func_00184320();
        break;
    case 2:
        MsgClose();
        D_00236B34 = 0;
        break;
    case 3:
        func_00184998();
        break;
    case 4:
        func_00184C40(0);
        break;
    case 5:
        func_00184C40(1);
        break;
    case 6:
        func_00184C40(2);
        break;
    case 7:
        func_00184C40(3);
        break;
    }
    return D_00236B34 + 1;
}

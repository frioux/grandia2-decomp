#include "common.h"

extern u32 D_0016184C;
extern u32 D_00108040;
extern s32 D_00164B2C;
extern char D_00167B98[], D_00167BA8[], D_00167BB0[], D_00167BB8[];
extern void func_0010E350(s32, s32);

void func_00129168(void) {
    if (D_0016184C & 0xC0) {
        D_00108040 ^= 0x80000;
    }
    (*(void (**)(s32, char *))0x100810)(0x10007, D_00167B98);
    func_0010E350(2, D_00164B2C + 9);
    (*(void (**)(s32, char *))0x100810)(0x40009, D_00167BA8);
    (*(s32 (**)(s32, char *))0x100810)(0x90009, (D_00108040 & 0x80000) ? D_00167BB0 : D_00167BB8);
}

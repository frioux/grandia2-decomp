#include "common.h"

extern s32 D_0017FA00;
extern s32 D_0017FC24;
extern volatile s32 D_0017FC2C;

void func_0017E078(void);
void func_00178740(void);
void func_00178A30(void);
s32 func_00178CF0(void);

s32 func_00178668(void) {
    s32 done;
    s32 new_var;
    func_0017E078();
    (*((void (**)(s32)) 0x100958))(0);
    func_00178740();
    D_0017FA00 = 0;
    do {
        new_var = func_00178CF0();
        D_0017FC2C = 0;
        asm("");
        done = new_var;
        if ((D_0017FC2C == 0) && (D_0017FC2C == 0)) {
            while (D_0017FC2C == 0) {
            }
        }
        (*((void (**)(void)) 0x103E04))();
        (*((void (**)(void)) 0x100AB0))();
    }
    while (done == 0);
    func_00178A30();
    return D_0017FC24;
}

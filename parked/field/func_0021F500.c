/* score 145 - near miss, registers or instruction order differ */
#include "common.h"

extern s32 D_00249508;
extern u32 D_0024950C;

u32 func_0021F500(s32 *arg0) {
    u32 end = (u32) arg0;
    s32 *new_var2;
    int new_var3;
    int new_var4;
    u32 new_var;
    new_var4 = 0x25C;
    new_var = end;
    end += new_var4;
    D_0024950C = new_var;
    new_var2 = arg0;
    new_var3 = 0;
    *new_var2 = 0;
    if (end & 0x1F) {
        new_var = ~0x1F;
        end = (end & new_var) + 0x20;
    }
    new_var3 = end;
    D_00249508 = new_var3;
    return new_var3;
    end += new_var3;
}

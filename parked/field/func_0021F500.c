/* score 255 - near miss, registers or instruction order differ */
#include "common.h"

extern s32 D_00249508;
extern u32 D_0024950C;

u32 func_0021F500(s32 *arg0) {
    u32 end = (u32) arg0;
    s32 *new_var2;
    u32 new_var;
    new_var = end;
    end += 0x25C;
    D_0024950C = new_var;
    new_var2 = arg0;
    *new_var2 = 0;
    if (end & 0x1F) {
        new_var = ~0x1F;
        end = (end & new_var) + 0x20;
    }
    D_00249508 = 0;
    return end;
    end += 0;
}

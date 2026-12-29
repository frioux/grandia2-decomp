#include "common.h"

extern void MdlPoolSelect(void *);
extern s32 MdlPoolGetModel(s32);
extern s8 D_00239F20;

s32 func_0020CBA8(s32 arg0) {
    MdlPoolSelect((arg0 * 0x48) + (&D_00239F20));
    return MdlPoolGetModel(0);
}
